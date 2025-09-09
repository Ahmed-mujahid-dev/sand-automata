#!/bin/sh

# gcc $1 -o run -lraylib -lgdi32 -lwinmm -mwindows

gcc $1 -o run -lraylib -lgdi32 -lwinmm && ./run ; rm ./run.exe