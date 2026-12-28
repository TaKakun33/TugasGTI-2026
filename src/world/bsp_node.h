#pragma once

#include "world/room_bounds.h"

// represents one rectangular partition in the bsp tree
class BspNode {
private:
    // partition bounds in map cells
    int origin_x;
    int origin_z;
    int width;
    int height;

    // child partitions created when this node splits
    BspNode *left_child;
    BspNode *right_child;

    // carved room data stored only on leaf nodes
    RoomBounds room_bounds;
    bool has_room;

public:
    // constructor and destructor
    BspNode(int origin_x, int origin_z, int width, int height);
    ~BspNode();

    // prevent shallow copying of owned child pointers
    BspNode(const BspNode &) = delete;
    BspNode &operator=(const BspNode &) = delete;

    // getters
    int getOriginX() const;
    int getOriginZ() const;
    int getWidth() const;
    int getHeight() const;
    BspNode *getLeftChild() const;
    BspNode *getRightChild() const;
    bool hasRoom() const;
    RoomBounds getRoomBounds() const;

    // setters
    void setChildren(BspNode *left_node, BspNode *right_node);
    void setRoomBounds(const RoomBounds &bounds);
};
