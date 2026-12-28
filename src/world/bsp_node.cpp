#include "world/bsp_node.h"

// constructor and destructor

// BspNode::BspNode(int origin_x, int origin_z, int width, int height)
// └── initializes a bsp region with no children and no carved room yet
BspNode::BspNode(int origin_x, int origin_z, int width, int height)
    : origin_x(origin_x),
      origin_z(origin_z),
      width(width),
      height(height),
      left_child(nullptr),
      right_child(nullptr),
      room_bounds{0, 0, 0, 0},
      has_room(false) {
}

// BspNode::~BspNode()
// └── recursively frees both child partitions to prevent memory leaks
BspNode::~BspNode() {
    // delete left subtree if it exists
    delete left_child;
    // delete right subtree if it exists
    delete right_child;
}

// getters

// int BspNode::getOriginX() const
// └── returns the starting x cell of this partition
int BspNode::getOriginX() const {
    return origin_x;
}

// int BspNode::getOriginZ() const
// └── returns the starting z cell of this partition
int BspNode::getOriginZ() const {
    return origin_z;
}

// int BspNode::getWidth() const
// └── returns the cell width of this partition
int BspNode::getWidth() const {
    return width;
}

// int BspNode::getHeight() const
// └── returns the cell height of this partition
int BspNode::getHeight() const {
    return height;
}

// BspNode *BspNode::getLeftChild() const
// └── returns the left child node pointer or nullptr if this is a leaf
BspNode *BspNode::getLeftChild() const {
    return left_child;
}

// BspNode *BspNode::getRightChild() const
// └── returns the right child node pointer or nullptr if this is a leaf
BspNode *BspNode::getRightChild() const {
    return right_child;
}

// bool BspNode::hasRoom() const
// └── returns true if a room has been carved inside this node
bool BspNode::hasRoom() const {
    return has_room;
}

// RoomBounds BspNode::getRoomBounds() const
// └── returns the stored room rectangle for this node
RoomBounds BspNode::getRoomBounds() const {
    return room_bounds;
}

// setters

// void BspNode::setChildren(BspNode *left_node, BspNode *right_node)
// └── attaches both child partitions to this node
void BspNode::setChildren(BspNode *left_node, BspNode *right_node) {
    // save the left child pointer
    left_child = left_node;
    // save the right child pointer
    right_child = right_node;
}

// void BspNode::setRoomBounds(const RoomBounds &bounds)
// └── saves the carved room rectangle and marks this node as having one
void BspNode::setRoomBounds(const RoomBounds &bounds) {
    // store the carved room bounds
    room_bounds = bounds;
    // flag that this node holds a valid room
    has_room = true;
}
