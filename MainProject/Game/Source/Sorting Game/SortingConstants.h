#pragma once

//Things that are all part of the sorting game

enum class SortColour : char
{
	Red   = 0x01,
	Blue  = 0x02,
	Green = 0x04,
};

constexpr float SENSOR_SIZE = 2.0f;

constexpr float MOTOR_SPEED = 2.0f;

constexpr int NUM_FALL_OBJECTS = 20;

constexpr float FALLING_SPHERE_RADIUS = 0.4f;
