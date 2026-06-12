#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define ROWS 60
#define COLS 60

char canvas[ROWS][COLS];

/* Initialize canvas */
void initializeCanvas()
{
    for(int r = 0; r < ROWS; r++)
    {
        for(int c = 0; c < COLS; c++)
        {
            canvas[r][c] = '_';
        }
    }
}

/* Display canvas */
void displayCanvas()
{
    printf("\n");
    for(int r = 0; r < ROWS; r++)
    {
        for(int c = 0; c < COLS; c++)
        {
            putchar(canvas[r][c] == '_' ? ' ' : '*');
        }
        putchar('\n');
    }
}

/* Plot a point */
void plot(int row, int col)
{
    if(row >= 0 && row < ROWS && col >= 0 && col < COLS)
    {
        canvas[row][col] = '*';
    }
}

/* Draw Line (Bresenham Algorithm) */
void drawLine(int x1, int y1, int x2, int y2)
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int err = dx - dy;

    while(1)
    {
        plot(x1, y1);

        if(x1 == x2 && y1 == y2) break;

        int e2 = 2 * err;
        if(e2 > -dy) { err -= dy; x1 += sx; }
        if(e2 < dx)  { err += dx; y1 += sy; }
    }
}

/* Draw Rectangle */
void drawRectangle()
{
    int r1, c1, r2, c2;
    printf("Enter Top Row Left Column: ");
    scanf("%d%d", &r1, &c1);
    printf("Enter Bottom Row Right Column: ");
    scanf("%d%d", &r2, &c2);

    for(int c = c1; c <= c2; c++) { plot(r1, c); plot(r2, c); }
    for(int r = r1; r <= r2; r++) { plot(r, c1); plot(r, c2); }
}

/* Draw Triangle */
void drawTriangle()
{
    int x1, y1, x2, y2, x3, y3;
    printf("Enter Vertex 1 (row col): ");
    scanf("%d%d", &x1, &y1);
    printf("Enter Vertex 2 (row col): ");
    scanf("%d%d", &x2, &y2);
    printf("Enter Vertex 3 (row col): ");
    scanf("%d%d", &x3, &y3);

    drawLine(x1, y1, x2, y2);
    drawLine(x2, y2, x3, y3);
    drawLine(x3, y3, x1, y1);
}

/* Draw Circle */
void drawCircle()
{
    int xc, yc, r;
    printf("Enter Center Row Center Column Radius: ");
    scanf("%d%d%d", &xc, &yc, &r);

    for(int x = 0; x < ROWS; x++)
    {
        for(int y = 0; y < COLS; y++)
        {
            int d = (x - xc) * (x - xc) + (y - yc) * (y - yc);
            if(abs(d - r * r) <= r) plot(x, y);
        }
    }
}

/* Draw Line Menu */
void drawLineMenu()
{
    int x1, y1, x2, y2;
    printf("Enter x1 y1: ");
    scanf("%d%d", &x1, &y1);
    printf("Enter x2 y2: ");
    scanf("%d%d", &x2, &y2);
    drawLine(x1, y1, x2, y2);
}

/* Delete Object Area */
void deleteArea()
{
    int r1, c1, r2, c2;
    printf("Enter Top Row Left Column: ");
    scanf("%d%d", &r1, &c1);
    printf("Enter Bottom Row Right Column: ");
    scanf("%d%d", &r2, &c2);

    for(int r = r1; r <= r2; r++)
    {
        for(int c = c1; c <= c2; c++)
        {
            if(r >= 0 && r < ROWS && c >= 0 && c < COLS)
                canvas[r][c] = '_';
        }
    }
}

/* Main Program */
int main()
{
    int choice;
    initializeCanvas();

    while(1)
    {
        printf("\n===== MENU DRIVEN 2D GRAPHICS EDITOR =====\n");
        printf("1. Draw Line\n2. Draw Rectangle\n3. Draw Triangle\n");
        printf("4. Draw Circle\n5. Delete Area\n6. Display Picture\n");
        printf("7. Clear Picture\n8. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: drawLineMenu(); break;
            case 2: drawRectangle(); break;
            case 3: drawTriangle(); break;
            case 4: drawCircle(); break;
            case 5: deleteArea(); break;
            case 6: displayCanvas(); break;
            case 7: initializeCanvas(); printf("Canvas Cleared!\n"); break;
            case 8: printf("Program Ended.\n"); return 0;
            default: printf("Invalid Choice!\n");
        }
    }
}
