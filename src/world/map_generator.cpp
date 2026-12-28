#include "world/map_generator.h"

// generation entry point

// void MapGenerator::generate(int grid[map_height][map_width]) const
// └── fills the grid with walls, carves bsp rooms, connects them, and seals borders
void MapGenerator::generate(int grid[map_height][map_width]) const {
    // fill every tile with solid wall first
    for (int cell_z = 0; cell_z < map_height; cell_z++) {
        for (int cell_x = 0; cell_x < map_width; cell_x++) {
            // 1 means wall
            grid[cell_z][cell_x] = 1;
        }
    }

    // create the root partition inside the 1-cell outer border
    BspNode *root_node = new BspNode(1, 1, map_width - 2, map_height - 2);
    // recursively split the root into smaller regions
    splitNode(root_node, bsp_split_depth);
    // carve one room inside each leaf partition
    carveRooms(root_node, grid);
    // connect sibling rooms with l-shaped corridors
    connectRooms(root_node, grid);
    // free the entire bsp tree now that the grid is carved
    delete root_node;

    // seal the edges before connectivity checks
    sealOuterBorders(grid);
    // guarantee every open tile can be reached from spawn
    ensureConnectivity(grid);
    // seal the edges again just in case a corridor touched them
    sealOuterBorders(grid);
}

// private helpers

// void MapGenerator::splitNode(BspNode *node, int remaining_depth) const
// └── recursively splits a bsp region horizontally or vertically
void MapGenerator::splitNode(BspNode *node, int remaining_depth) const {
    // stop when depth runs out or node is missing
    if (!node || remaining_depth <= 0) {
        return;
    }

    // check if each axis is large enough to hold two minimum regions
    bool can_split_horizontal = node->getHeight() >= minimum_region_size * 2;
    bool can_split_vertical = node->getWidth() >= minimum_region_size * 2;
    // stop if neither axis can split further
    if (!can_split_horizontal && !can_split_vertical) {
        return;
    }

    // pick split direction randomly when both axes work
    bool split_horizontal = can_split_horizontal && can_split_vertical
        ? (std::rand() % 2 == 0)
        : can_split_horizontal;

    BspNode *left_node = nullptr;
    BspNode *right_node = nullptr;

    if (split_horizontal) {
        // choose a split row keeping both halves above minimum size
        int max_offset = node->getHeight() - minimum_region_size * 2 + 1;
        int split_height = minimum_region_size + std::rand() % max_offset;
        left_node = new BspNode(node->getOriginX(), node->getOriginZ(), node->getWidth(), split_height);
        right_node = new BspNode(node->getOriginX(), node->getOriginZ() + split_height, node->getWidth(), node->getHeight() - split_height);
    } else {
        // choose a split column keeping both halves above minimum size
        int max_offset = node->getWidth() - minimum_region_size * 2 + 1;
        int split_width = minimum_region_size + std::rand() % max_offset;
        left_node = new BspNode(node->getOriginX(), node->getOriginZ(), split_width, node->getHeight());
        right_node = new BspNode(node->getOriginX() + split_width, node->getOriginZ(), node->getWidth() - split_width, node->getHeight());
    }

    // attach children and recurse down both branches
    node->setChildren(left_node, right_node);
    splitNode(left_node, remaining_depth - 1);
    splitNode(right_node, remaining_depth - 1);
}

// void MapGenerator::carveRooms(BspNode *node, int grid[map_height][map_width]) const
// └── carves a random rectangular room inside every leaf node
void MapGenerator::carveRooms(BspNode *node, int grid[map_height][map_width]) const {
    if (!node) {
        return;
    }

    // recurse into children if this node is not a leaf
    if (node->getLeftChild() || node->getRightChild()) {
        carveRooms(node->getLeftChild(), grid);
        carveRooms(node->getRightChild(), grid);
        return;
    }

    // leave a 1-cell wall padding on each side of the partition
    int max_width = node->getWidth() - 2;
    int max_height = node->getHeight() - 2;
    if (max_width < minimum_room_size || max_height < minimum_room_size) {
        return;
    }

    // pick room dimensions inside the allowed range
    int room_width = minimum_room_size + std::rand() % (max_width - minimum_room_size + 1);
    int room_height = minimum_room_size + std::rand() % (max_height - minimum_room_size + 1);

    // pick room top-left corner inside the padded partition
    int offset_x_range = node->getWidth() - room_width - 1;
    int offset_z_range = node->getHeight() - room_height - 1;
    int room_x = node->getOriginX() + 1 + (offset_x_range > 0 ? std::rand() % offset_x_range : 0);
    int room_z = node->getOriginZ() + 1 + (offset_z_range > 0 ? std::rand() % offset_z_range : 0);

    // clamp room strictly inside the playable interior
    room_x = std::max(1, std::min(room_x, map_width - room_width - 1));
    room_z = std::max(1, std::min(room_z, map_height - room_height - 1));
    room_width = std::min(room_width, map_width - room_x - 1);
    room_height = std::min(room_height, map_height - room_z - 1);

    // carve open floor cells (0 means empty floor)
    for (int cell_z = room_z; cell_z < room_z + room_height; cell_z++) {
        for (int cell_x = room_x; cell_x < room_x + room_width; cell_x++) {
            grid[cell_z][cell_x] = 0;
        }
    }

    // save room bounds on the leaf node for corridor connection
    node->setRoomBounds({room_x, room_z, room_width, room_height});
}

// bool MapGenerator::findRoom(const BspNode *node, RoomBounds &out_room) const
// └── safely finds a valid room inside a subtree, returning false if none exists
bool MapGenerator::findRoom(const BspNode *node, RoomBounds &out_room) const {
    // guard against null nodes so leaf lookup never crashes
    if (!node) {
        return false;
    }

    // return immediately when this node owns a room
    if (node->hasRoom()) {
        out_room = node->getRoomBounds();
        return true;
    }

    // look inside both child subtrees
    RoomBounds left_room{0, 0, 0, 0};
    RoomBounds right_room{0, 0, 0, 0};
    bool found_left = findRoom(node->getLeftChild(), left_room);
    bool found_right = findRoom(node->getRightChild(), right_room);

    // pick randomly when both subtrees contain valid rooms
    if (found_left && found_right) {
        out_room = (std::rand() % 2 == 0) ? left_room : right_room;
        return true;
    }
    if (found_left) {
        out_room = left_room;
        return true;
    }
    if (found_right) {
        out_room = right_room;
        return true;
    }

    // no carved room exists in this branch
    return false;
}

// void MapGenerator::carveCorridor(int grid[map_height][map_width], int start_x, int start_z, int end_x, int end_z) const
// └── carves a 2-cell wide l-shaped corridor between two cell points
void MapGenerator::carveCorridor(int grid[map_height][map_width], int start_x, int start_z, int end_x, int end_z) const {
    if (std::rand() % 2 == 0) {
        // carve horizontally first along start_z
        int min_x = std::min(start_x, end_x);
        int max_x = std::max(start_x, end_x);
        for (int cell_x = min_x; cell_x <= max_x; cell_x++) {
            grid[start_z][cell_x] = 0;
            if (start_z + 1 < map_height - 1) {
                grid[start_z + 1][cell_x] = 0;
            }
        }

        // then carve vertically along end_x
        int min_z = std::min(start_z, end_z);
        int max_z = std::max(start_z, end_z);
        for (int cell_z = min_z; cell_z <= max_z; cell_z++) {
            grid[cell_z][end_x] = 0;
            if (end_x + 1 < map_width - 1) {
                grid[cell_z][end_x + 1] = 0;
            }
        }
    } else {
        // carve vertically first along start_x
        int min_z = std::min(start_z, end_z);
        int max_z = std::max(start_z, end_z);
        for (int cell_z = min_z; cell_z <= max_z; cell_z++) {
            grid[cell_z][start_x] = 0;
            if (start_x + 1 < map_width - 1) {
                grid[cell_z][start_x + 1] = 0;
            }
        }

        // then carve horizontally along end_z
        int min_x = std::min(start_x, end_x);
        int max_x = std::max(start_x, end_x);
        for (int cell_x = min_x; cell_x <= max_x; cell_x++) {
            grid[end_z][cell_x] = 0;
            if (end_z + 1 < map_height - 1) {
                grid[end_z + 1][cell_x] = 0;
            }
        }
    }
}

// void MapGenerator::connectRooms(const BspNode *node, int grid[map_height][map_width]) const
// └── recursively connects rooms from left and right subtrees
void MapGenerator::connectRooms(const BspNode *node, int grid[map_height][map_width]) const {
    if (!node || !node->getLeftChild() || !node->getRightChild()) {
        return;
    }

    // connect deeper sibling rooms first
    connectRooms(node->getLeftChild(), grid);
    connectRooms(node->getRightChild(), grid);

    // only carve a corridor if both children actually have a room
    RoomBounds left_room{0, 0, 0, 0};
    RoomBounds right_room{0, 0, 0, 0};
    if (findRoom(node->getLeftChild(), left_room) && findRoom(node->getRightChild(), right_room)) {
        carveCorridor(grid, left_room.centerX(), left_room.centerZ(), right_room.centerX(), right_room.centerZ());
    }
}

// void MapGenerator::floodFill(const int grid[map_height][map_width], int start_x, int start_z, bool visited[map_height][map_width]) const
// └── marks all open floor tiles reachable from the starting cell using bfs
void MapGenerator::floodFill(const int grid[map_height][map_width], int start_x, int start_z, bool visited[map_height][map_width]) const {
    // flat queues for iterative breadth-first traversal
    std::vector<int> queue_x;
    std::vector<int> queue_z;
    queue_x.reserve(map_width * map_height);
    queue_z.reserve(map_width * map_height);

    // enqueue the starting cell
    queue_x.push_back(start_x);
    queue_z.push_back(start_z);
    visited[start_z][start_x] = true;

    // four cardinal neighbor offsets
    const int step_x[4] = {1, -1, 0, 0};
    const int step_z[4] = {0, 0, 1, -1};

    size_t head_index = 0;
    while (head_index < queue_x.size()) {
        int current_x = queue_x[head_index];
        int current_z = queue_z[head_index];
        head_index++;

        for (int direction = 0; direction < 4; direction++) {
            int next_x = current_x + step_x[direction];
            int next_z = current_z + step_z[direction];

            // skip out-of-bounds, solid walls, or already visited tiles
            if (next_x < 0 || next_x >= map_width || next_z < 0 || next_z >= map_height) {
                continue;
            }
            if (grid[next_z][next_x] != 0 || visited[next_z][next_x]) {
                continue;
            }

            visited[next_z][next_x] = true;
            queue_x.push_back(next_x);
            queue_z.push_back(next_z);
        }
    }
}

// void MapGenerator::ensureConnectivity(int grid[map_height][map_width]) const
// └── opens spawn area and tunnels any isolated floor pockets back to it
void MapGenerator::ensureConnectivity(int grid[map_height][map_width]) const {
    // clear a small 2x2 spawn room near the top-left corner
    grid[1][1] = 0;
    grid[1][2] = 0;
    grid[2][1] = 0;
    grid[2][2] = 0;

    for (int pass = 0; pass < map_width * map_height; pass++) {
        bool visited[map_height][map_width] = {};
        floodFill(grid, 1, 1, visited);

        // search for any unvisited open floor tile
        int isolated_x = -1;
        int isolated_z = -1;
        for (int cell_z = 1; cell_z < map_height - 1 && isolated_x < 0; cell_z++) {
            for (int cell_x = 1; cell_x < map_width - 1 && isolated_x < 0; cell_x++) {
                if (grid[cell_z][cell_x] == 0 && !visited[cell_z][cell_x]) {
                    isolated_x = cell_x;
                    isolated_z = cell_z;
                }
            }
        }

        // stop once every floor tile is reachable
        if (isolated_x < 0) {
            break;
        }

        // find the closest reachable floor tile to tunnel toward
        int closest_x = 1;
        int closest_z = 1;
        int closest_distance_squared = map_width * map_width + map_height * map_height;
        for (int cell_z = 1; cell_z < map_height - 1; cell_z++) {
            for (int cell_x = 1; cell_x < map_width - 1; cell_x++) {
                if (!visited[cell_z][cell_x]) {
                    continue;
                }
                int delta_x = cell_x - isolated_x;
                int delta_z = cell_z - isolated_z;
                int distance_squared = delta_x * delta_x + delta_z * delta_z;
                if (distance_squared < closest_distance_squared) {
                    closest_distance_squared = distance_squared;
                    closest_x = cell_x;
                    closest_z = cell_z;
                }
            }
        }

        // carve an l-shaped tunnel connecting the isolated pocket
        int min_x = std::min(isolated_x, closest_x);
        int max_x = std::max(isolated_x, closest_x);
        for (int cell_x = min_x; cell_x <= max_x; cell_x++) {
            grid[isolated_z][cell_x] = 0;
        }
        int min_z = std::min(isolated_z, closest_z);
        int max_z = std::max(isolated_z, closest_z);
        for (int cell_z = min_z; cell_z <= max_z; cell_z++) {
            grid[cell_z][closest_x] = 0;
        }
    }
}

// void MapGenerator::sealOuterBorders(int grid[map_height][map_width]) const
// └── keeps the outer ring of the map solid so nothing can leave bounds
void MapGenerator::sealOuterBorders(int grid[map_height][map_width]) const {
    for (int cell_x = 0; cell_x < map_width; cell_x++) {
        grid[0][cell_x] = 1;
        grid[map_height - 1][cell_x] = 1;
    }
    for (int cell_z = 0; cell_z < map_height; cell_z++) {
        grid[cell_z][0] = 1;
        grid[cell_z][map_width - 1] = 1;
    }
}
