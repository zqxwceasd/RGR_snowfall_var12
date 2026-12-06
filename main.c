
#include <GL/freeglut.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define SNOW_COUNT 150

// Одна снежинка
typedef struct
{
    float x;
    float y;
    float speed;
    float size;
} Snowflake;

// Массив снежинок
Snowflake snow[SNOW_COUNT];

// Высота снега в каждой точке экрана
float snowHeight[WIDTH + 1];

//настры ветра
int windEnabled = 1;
float windPower = 5.0f;

// Создание случайной снежинки
void createSnowflake(int i)
{
    snow[i].x = rand() % WIDTH;
    snow[i].y = HEIGHT + rand() % HEIGHT;
    snow[i].speed = 4.0f + (rand() % 50) / 10.0f;
    snow[i].size = 2.0f + rand() % 4;
}

// Начальная настройка снега
void initSnow()
{
    int i;

    for (i = 0; i <= WIDTH; i++)
    {
        snowHeight[i] = 65;
    }

    for (i = 0; i < SNOW_COUNT; i++)
    {
        createSnowflake(i);
        snow[i].y = 65 + rand() % (HEIGHT - 65);
    }
}

// Добавление снега в точке столкновения
void addSnow(int x)
{
    int i;

    // Снег накапливается в центре
    snowHeight[x] += 1.0f;

    // Снег немного распределяется по соседним точкам
    for (i = 1; i <= 2; i++)
    {
        if (x - i >= 0)
        {
            snowHeight[x - i] += 0.4f / i;
        }

        if (x + i <= WIDTH)
        {
            snowHeight[x + i] += 0.4f / i;
        }
    }
}

// Отрисовка неба
void drawSky()
{
    glBegin(GL_QUADS);

    glColor3f(0.03f, 0.07f, 0.16f);
    glVertex2f(0, HEIGHT);
    glVertex2f(WIDTH, HEIGHT);

    glColor3f(0.10f, 0.18f, 0.30f);
    glVertex2f(WIDTH, 0);
    glVertex2f(0, 0);

    glEnd();
}

// Отрисовка снежной поверхности
void drawGround()
{
    int i;

    glColor3f(0.85f, 0.91f, 0.98f);

    glBegin(GL_QUAD_STRIP);

    for (i = 0; i <= WIDTH; i++)
    {
        glVertex2f(i, 0);
        glVertex2f(i, snowHeight[i]);
    }

    glEnd();
}

// Отрисовка снежинок
void drawSnow()
{
    int i;

    glColor3f(1.0f, 1.0f, 1.0f);

    for (i = 0; i < SNOW_COUNT; i++)
    {
        glPointSize(snow[i].size);

        glBegin(GL_POINTS);
        glVertex2f(snow[i].x, snow[i].y);
        glEnd();
    }
}
void drawWindStatus()
{
    const char* text;
    if (windEnabled)
        text = "WIND: ON";
    else
        text = "WIND: OFF";
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(20, HEIGHT - 30);
    while (*text)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *text);
        text++;
    }
}

// Отрисовка сцены
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawSky();
    drawGround();
    drawSnow();
    drawWindStatus();
    if (windEnabled)
    {
        glColor3f(0.3f, 0.8f, 1.0f);
    }
    else
    {
        glColor3f(1.0f, 0.4f, 0.3f);
    }
    glutSwapBuffers();
}

// Обновление снежинок
void update(int value)
{
    int i;
    int x;

    for (i = 0; i < SNOW_COUNT; i++)
    {
        snow[i].y -= snow[i].speed;

        //ветер сносит снежинки вправо
        if (windEnabled)
        {
            snow[i].x += windPower;
        }
        //ретурн снежинок за пределами экрана
        if (snow[i].x >= WIDTH)
        {
            snow[i].x = 0;
        }
        x = (int)snow[i].x;

        // Проверка столкновения с поверхностью
        if (snow[i].y <= snowHeight[x] + snow[i].size / 2)
        {
            addSnow(x);
            createSnowflake(i);
        }
    }

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}

// Настройка графики
void initGraphics()
{
    glClearColor(0, 0, 0, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glOrtho(0, WIDTH, 0, HEIGHT, -1, 1);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glEnable(GL_POINT_SMOOTH);
}
//обработка нажатия клавиш
void keyboard(unsigned char key, int x, int y)
{
    if (key == 'w' || key == 'W')
    {
        windEnabled = !windEnabled;
    }
}
// Главная функция
int main(int argc, char** argv)
{
    srand((unsigned int)time(NULL));

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Snowfall RGR");

    initGraphics();
    initSnow();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
