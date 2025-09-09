#include <raylib.h>
#include <raymath.h>
#include <math.h>

#define GRID_SIZE 50

enum Cell_type {
    AIR,
    SAND,
    WATER,
    OIL,
    WALL
};

#define AIR_WEIGHT 0
#define SAND_WEIGHT 1
#define WATER_WEIGHT 0.5
#define OIL_WEIGHT 0.4
#define WALL_WEIGHT 1000

Color get_cell_color(enum Cell_type cell) {
    switch (cell) {
        case SAND: return GOLD;
        case WATER: return BLUE;
        case OIL: return GRAY;
        case WALL: return RED;
        default: return WHITE;
    }
}

float get_cell_weight(enum Cell_type cell) {
    switch (cell) {
        case AIR: return AIR_WEIGHT;
        case SAND: return SAND_WEIGHT;
        case WATER: return WATER_WEIGHT;
        case OIL: return OIL_WEIGHT;
        case WALL: return WALL_WEIGHT;
        default: return 0;
    }
}

bool is_fluid(enum Cell_type cell) {
    switch (cell) {
        case WATER: return true;
        case OIL: return true;
        default: return false;
    }
}

void handle_mouse_click(enum Cell_type grid[GRID_SIZE][GRID_SIZE], float cell_size, enum Cell_type *cell_type) {
    if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
        *cell_type = ((*cell_type + 1) % 5);
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) || IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
        Vector2 mousePos = GetMousePosition();
        float offsetX = (GetScreenWidth() - (GRID_SIZE * cell_size)) / 2;
        float offsetY = (GetScreenHeight() - (GRID_SIZE * cell_size)) / 2;

        int clickedRow = (mousePos.y - offsetY) / cell_size;
        int clickedCol = (mousePos.x - offsetX) / cell_size;

        if (clickedRow >= 0 && clickedRow < GRID_SIZE && clickedCol >= 0 && clickedCol < GRID_SIZE) {
            if (grid[clickedRow][clickedCol] == AIR && *cell_type != AIR) {
                grid[clickedRow][clickedCol] = *cell_type;
            }
            else if (*cell_type == AIR || *cell_type == WALL) {
                grid[clickedRow][clickedCol] = *cell_type;
            }
        }
    }

    if (IsKeyPressed(KEY_R)) {
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                grid[i][j] = AIR;
            }
        }
    }
}

void swap_cell(enum Cell_type *first, enum Cell_type *second) {
    enum Cell_type tmp = *second;
    *second = *first;
    *first = tmp;
}

void resolve_grid(enum Cell_type grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = GRID_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == GRID_SIZE - 1) continue;
            if (grid[i][j] == WALL) continue;

            if (get_cell_weight(grid[i][j]) > get_cell_weight(grid[i+1][j])) {
                swap_cell(&grid[i][j], &grid[i+1][j]);
            }
            else if (get_cell_weight(grid[i][j]) > get_cell_weight(grid[i+1][j+1]) && j != GRID_SIZE-1) { // right
                swap_cell(&grid[i][j], &grid[i+1][j+1]);
            }
            else if (get_cell_weight(grid[i][j]) > get_cell_weight(grid[i+1][j-1]) && j != 0) { // left
                swap_cell(&grid[i][j], &grid[i+1][j-1]);
            }

            // fluid
            if (is_fluid(grid[i][j])) {
                if (get_cell_weight(grid[i][j]) > get_cell_weight(grid[i][j+1]) && j != GRID_SIZE-1) {
                    swap_cell(&grid[i][j], &grid[i][j+1]);
                }
                if (get_cell_weight(grid[i][j]) > get_cell_weight(grid[i][j-1]) && j != 0) {
                    swap_cell(&grid[i][j], &grid[i][j-1]);
                }
            }
        }
    }
}


void update_grid_deltatime(enum Cell_type grid[GRID_SIZE][GRID_SIZE], float *timeSinceLastUpdate, float deltaTime, float updateInterval) {
    *timeSinceLastUpdate += deltaTime;

    if (*timeSinceLastUpdate >= updateInterval) {
        resolve_grid(grid);
        *timeSinceLastUpdate = 0.0f; // Reset the timer
    }
}

void display_grid(enum Cell_type grid[GRID_SIZE][GRID_SIZE], float cell_size) {
    float offsetX = (GetScreenWidth() - (GRID_SIZE * cell_size)) / 2;
    float offsetY = (GetScreenHeight() - (GRID_SIZE * cell_size)) / 2;
    float gap = 0;

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            DrawRectangleV(
                (Vector2){offsetX + j * cell_size, offsetY + i * cell_size}, 
                (Vector2){cell_size - gap, cell_size - gap},
                get_cell_color(grid[i][j])
            );
        }
    }
}

int main(void) {
    const int screenWidth = 1600 * 0.75;
    const int screenHeight = 900 * 0.75;

    InitWindow(screenWidth, screenHeight, "Sand Simulation");
    SetTargetFPS(60);

    enum Cell_type grid[GRID_SIZE][GRID_SIZE] = {0};

    float timeSinceLastUpdate = 0.0f;
    const float updateInterval = 0.1f;
    enum Cell_type cell_type = SAND;

    while (!WindowShouldClose()) {
        float cell_size = GetScreenHeight() / GRID_SIZE;
        handle_mouse_click(grid, cell_size, &cell_type);
        // update_grid_deltatime(grid, &timeSinceLastUpdate, GetFrameTime(), updateInterval);
        resolve_grid(grid);

        BeginDrawing();
            ClearBackground(DARKGRAY);
            DrawText(TextFormat("FPS: %i", GetFPS()), 10, 20, 20, RAYWHITE);
            DrawText(TextFormat("cell type: %i", cell_type), 10, 40, 20, get_cell_color(cell_type));

            display_grid(grid, cell_size);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
