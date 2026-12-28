#pragma once

// stores the grid rectangle of a carved room
struct RoomBounds {
    // top-left cell coordinate on the x axis
    int origin_x;
    // top-left cell coordinate on the z axis
    int origin_z;
    // number of cells wide
    int width;
    // number of cells deep
    int height;

    // int centerX() const
    // └── returns the horizontal midpoint cell of the room
    int centerX() const {
        // add half the width to the left edge
        return origin_x + width / 2;
    }

    // int centerZ() const
    // └── returns the depth midpoint cell of the room
    int centerZ() const {
        // add half the height to the top edge
        return origin_z + height / 2;
    }
};
