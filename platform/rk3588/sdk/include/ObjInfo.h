#ifndef OBJ_INFO_H
#define OBJ_INFO_H

#include <string>

/**
 * Bounding box for object detection.
 */
struct Rect
{
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;
};

/**
 * Object detection result structure.
 */
struct ObjInfo
{
    std::string label;       // Object class name (e.g., "person", "car")
    float score = 0.0f;      // Confidence score (0.0 - 1.0)
    Rect rect;               // Bounding box
    int track_id = -1;       // Tracking ID for multi-frame tracking
};

#endif // OBJ_INFO_H

