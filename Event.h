#pragma once

typedef enum {
    EVENT_TEMP,
    EVENT_BUTTON,
    EVENT_MOTION
} EventType;

typedef struct {
    int timestamp;
    int sensorId;
    EventType type;
    int value;
} Event;