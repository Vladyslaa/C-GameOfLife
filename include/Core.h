#pragma once

#include <stdint.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <Windows.h>

uint8_t* map;
uint8_t* map_new;

const int mapDirections[8][2];

size_t size_x;
size_t size_y;

typedef struct {
	int  pos_x;
	int  pos_y;
	int  size_x;
	int  size_y;

	LPCSTR name;
	UINT id;

	UINT img;
	int  img_width;
	int  img_height;
} button_context;

void update();
void init(const size_t width, const size_t height);

void generate_random();
void clear();

void place_cell(const size_t x, const size_t y);
void remove_cell(const size_t x, const size_t y);