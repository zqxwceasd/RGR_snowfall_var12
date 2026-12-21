
#include <GL/freeglut.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 800
#define HEIGHT 600
#define SNOW_COUNT 300

//одна снежинка
typedef struct
{
    float x;
    float y;
    float speed;
    float size;
} Snowflake;

//массив снежинок
Snowflake snow[SNOW_COUNT];

//высота снега в каждой точке экрана
float snowHeight[WIDTH + 1];

//настры ветра
int windEnabled = 1;
float windPower = 5.0f;

//настры трактора
float tractorX = -600.0f;
float tractorSpeed = 2.5f;
//трактор стоит
bool tractorMoving = false;

int smoothCounter = 0;//счетчик сглаживания кадров
int smoothFrequency = 5; //сглаживание каждые 5 кадров
float smoothPower = 0.25; //умеренная сила сглаживания

//создание случайной снежинки
void createSnowflake(int i)
{
    snow[i].x = rand() % WIDTH;
    snow[i].y = HEIGHT + rand() % HEIGHT;
    snow[i].speed = 4.0f + (rand() % 50) / 10.0f;
    snow[i].size = 2.0f + rand() % 4;
}

//начальная настройка снега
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

//добавление снега в точке столкновения
void addSnow(int x)
{
    int i;

    //снег накапливается в центре
    snowHeight[x] += 1.0f;

    //снег немного распределяется по соседним точкам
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

//отрисовка неба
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

//отрисовка снежной поверхности
void drawGround()
{
    int i;

    glColor3f(0.85f, 0.91f, 1.00f);

    glBegin(GL_QUAD_STRIP);

    for (i = 0; i <= WIDTH; i++)
    {
        glVertex2f(i, 0);
        glVertex2f(i, snowHeight[i]);
    }

    glEnd();
}

//отрисовка снежинок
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

//рисование круглого колеса
void drawCircle(float x, float y, float radius)
{
    int i;
    float angle;

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);

    for (i = 0; i <= 360; i += 10)
    {
        angle = i * 3.14159f / 180.0f;

        glVertex2f(
            x + cosf(angle) * radius,
            y + sinf(angle) * radius
        );
    }

    glEnd();
}

//рисование красного трактора
void drawTractor()
{
    //перемещают весь трактор целиком
    glPushMatrix();
    glTranslatef(tractorX, 0.0f, 0.0f);
    //колёса
    glColor3f(0.08f, 0.08f, 0.08f);
    drawCircle(335, 82, 20);
    drawCircle(425, 82, 25);

    //ступицы
    glColor3f(0.65f, 0.65f, 0.65f);
    drawCircle(335, 82, 8);
    drawCircle(425, 82, 10);

    //красный корпус
    glColor3f(0.85f, 0.05f, 0.05f);

    glBegin(GL_POLYGON);
    glVertex2f(310, 90);
    glVertex2f(455, 90);
    glVertex2f(455, 130);
    glVertex2f(320, 130);
    glEnd();

    //кабина
    glColor3f(0.75f, 0.02f, 0.02f);

    glBegin(GL_POLYGON);
    glVertex2f(365, 130);
    glVertex2f(435, 130);
    glVertex2f(425, 185);
    glVertex2f(375, 185);
    glEnd();

    // Стекло
    glColor3f(0.35f, 0.75f, 0.95f);

    glBegin(GL_POLYGON);
    glVertex2f(375, 140);
    glVertex2f(425, 140);
    glVertex2f(419, 175);
    glVertex2f(380, 175);
    glEnd();

    //передний отвал
    glColor3f(0.55f, 0.58f, 0.62f);

    glBegin(GL_POLYGON);
    glVertex2f(455, 85);
    glVertex2f(485, 75);
    glVertex2f(485, 140);
    glVertex2f(455, 125);
    glEnd();

    //восст сохр матрицы трактора
    glPopMatrix();
}

//статус ветра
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
//чистка снега под трактором
void clearSnowWithTractor()
{
    if (!tractorMoving)
        return;
    int x;
    int left = (int)(tractorX + 310);
    int right = (int)(tractorX + 455);
    int bladeX = (int)(tractorX + 485);

    float removedSnow = 0.0f;
    //чистка снега
    for (x = left; x <= right; x++)
    {
        //внутри окна
        if (x >= 0 && x <= WIDTH)
        {
            //уменьшение высоты снега
            if (snowHeight[x] > 65)
            {
                snowHeight[x] -= 0.15f;
                removedSnow += 0.15f;

                
                if (snowHeight[x] < 65)
                {
                    //ограничение по высоте
                    snowHeight[x] = 65;
                }
            }
        }
    }
    //сгреб снега к отвалу вправо
    for (x = 0; x < 5; x++)
    {
        if (bladeX + x >= 0 && bladeX + x <= WIDTH)
        {
            snowHeight[bladeX + x] += removedSnow / 5.0f;
        }
    }
}

//сглаживание снеж поляны
void smoothSnow()
{
    int x;
    float newHeight[WIDTH + 1];

    for (x = 1; x < WIDTH; x++)
    {
        //сред высота соседей точек
        float average = (snowHeight[x - 1] + snowHeight[x + 1]) / 2.0f;
        //измена высоты текущ точки
        newHeight[x] = snowHeight[x] + (average - snowHeight[x]) * smoothPower;
    }

    //сохр новые точки
    newHeight[0] = snowHeight[0];
    newHeight[WIDTH] = snowHeight[WIDTH];

    //перенос новых значений
    for (x = 0; x <= WIDTH; x++)
    {
        snowHeight[x] = newHeight[x];
    }
}

//отрисовка сцены
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawSky();
    drawGround();
    drawTractor();
    drawSnow();
    drawWindStatus();
    
    glutSwapBuffers();
}

//обнова снежинок
void update(int value)
{
    int i;
    int x;
    
    //перемещение трактора
    if (tractorMoving)
    {
        tractorX += tractorSpeed;
        if (tractorX > WIDTH)
        {
            tractorMoving = false;
        }
    }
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

        //проверка столкновения с поверхностью
        if (snow[i].y <= snowHeight[x] + snow[i].size / 2)
        {
            addSnow(x);
            createSnowflake(i);
        }
    }

    clearSnowWithTractor();

    smoothCounter++; //плюсы в счетчик сглаживания кадров

    if (smoothCounter >= smoothFrequency) //када больше пяти
    {
        smoothSnow();
        smoothCounter = 0;
    }

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}

//настры графики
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
    if (key == 't' || key == 'T')
    {
        if (!tractorMoving)
        {
            tractorX = -600.0f;
            tractorMoving = true;
        }
    }
}


//глав функция
int main(int argc, char** argv)
{
    srand((unsigned int)time(NULL)); //иниц ген случ чисел

    glutInit(&argc, argv); //иниц глута для граф окна
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB); //отрис в буфере, потом окно
    glutInitWindowSize(WIDTH, HEIGHT); 
    glutCreateWindow("Snowfall RGR"); 
    //настры сист коорд и нач поверх
    initGraphics();
    initSnow();
    
    glutDisplayFunc(display); //глут выз фулл сцену
    glutKeyboardFunc(keyboard); 
    glutTimerFunc(16, update, 0); //задержка

    glutMainLoop(); //вся анима

    return 0;
}
