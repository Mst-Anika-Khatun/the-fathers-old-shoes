#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <cmath>
#include <cstdlib>
#include <cstdio>

#define PI 3.14159265

float timeNow = 0;
bool paused = false;
int lastTime = 0;

struct Point
{
    float x, y;
};

float limit(float v)
{
    if(v < 0) return 0;
    if(v > 1) return 1;
    return v;
}

// Draw rectangle
void rectangle(float x, float y, float w, float h)
{
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x+w, y);
    glVertex2f(x+w, y+h);
    glVertex2f(x, y+h);
    glEnd();
}

// Draw triangle
void triangle(float x1, float y1,
              float x2, float y2,
              float x3, float y3)
{
    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glEnd();
}

// Draw ellipse
void ellipse(float x, float y, float rx, float ry)
{
    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(x, y);

    for(int i = 0; i <= 360; i += 5)
    {
        float a = i*PI/180;

        glVertex2f(x+rx*cos(a),
                   y+ry*sin(a));
    }

    glEnd();
}

// Draw circle
void circle(float x, float y, float r)
{
    ellipse(x, y, r, r);
}

// Draw line
void line(float x1, float y1,
          float x2, float y2)
{
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
}

// Display text
void text(float x, float y, const char* str)
{
    glRasterPos2f(x, y);

    while(*str)
    {
        glutBitmapCharacter(
            GLUT_BITMAP_HELVETICA_18, *str
        );

        str++;
    }
}

// Bezier curve
Point bezier(Point p0, Point p1,
             Point p2, Point p3, float t)
{
    Point p;

    float u = 1-t;

    p.x = u*u*u*p0.x
        + 3*u*u*t*p1.x
        + 3*u*t*t*p2.x
        + t*t*t*p3.x;

    p.y = u*u*u*p0.y
        + 3*u*u*t*p1.y
        + 3*u*t*t*p2.y
        + t*t*t*p3.y;

    return p;
}

// Hermite curve
Point hermite(Point p0, Point p1,
              Point r0, Point r1, float t)
{
    Point p;

    float h1 = 2*t*t*t-3*t*t+1;
    float h2 = -2*t*t*t+3*t*t;
    float h3 = t*t*t-2*t*t+t;
    float h4 = t*t*t-t*t;

    p.x = h1*p0.x+h2*p1.x
        + h3*r0.x+h4*r1.x;

    p.y = h1*p0.y+h2*p1.y
        + h3*r0.y+h4*r1.y;

    return p;
}

// Draw old or new shoe
void shoe(float x, float y,
          float s, float damage)
{
    glPushMatrix();

    glTranslatef(x, y, 0);
    glScalef(s, s, 1);

    // Shoe body
    glColor3f(
        0.40+0.15*damage,
        0.20+0.15*damage,
        0.10+0.12*damage
    );

    ellipse(0, 15, 40, 17);

    rectangle(-35, 15, 42, 25);

    // Sole
    glColor3f(0.15, 0.12, 0.10);

    rectangle(-40, 0, 80, 7);

    // Shoe laces
    glColor3f(0.85, 0.75, 0.60);

    for(int i = 0; i < 3; i++)
    {
        line(-15+i*7, 32,
             -8+i*7, 20);
    }

    // Cracks in old shoe
    if(damage > 0.2)
    {
        glColor3f(0.18, 0.12, 0.10);

        glLineWidth(2);

        line(15, 27, 23, 16);
        line(23, 16, 30, 22);

        glLineWidth(1);
    }

    // Torn area
    if(damage > 0.6)
    {
        glColor3f(0.82, 0.65, 0.45);

        ellipse(30, 14, 8, 5);
    }

    glPopMatrix();
}

// Draw father
void father(float x, float y,
            float s, float age,
            float damage, bool walking)
{
    glPushMatrix();

    glTranslatef(x, y, 0);
    glScalef(s, s, 1);

    float step = 0;

    if(walking)
        step = 18*sin(timeNow*5);

    // Hair becomes gray with age
    glColor3f(
        0.12+age*0.65,
        0.10+age*0.65,
        0.08+age*0.65
    );

    circle(0, 120, 34);

    // Face
    glColor3f(0.85, 0.63, 0.43);

    circle(0, 115, 28);

    // Eyes
    glColor3f(0.1, 0.1, 0.1);

    circle(-10, 120, 3);
    circle(10, 120, 3);

    // Smile
    glBegin(GL_LINE_STRIP);

    for(int i = 180; i <= 360; i += 5)
    {
        float a = i*PI/180;

        glVertex2f(
            10*cos(a),
            105+5*sin(a)
        );
    }

    glEnd();

    // Shirt
    glColor3f(0.30, 0.48, 0.58);

    rectangle(-35, 0, 70, 85);

    // Shirt buttons
    glColor3f(0.85, 0.85, 0.80);

    for(int i = 0; i < 4; i++)
        circle(0, 15+i*18, 2);

    // Arms
    glColor3f(0.85, 0.63, 0.43);

    glLineWidth(10);

    line(-35, 65, -55+step, 10);
    line(35, 65, 55-step, 10);

    // Trousers
    glColor3f(0.20, 0.22, 0.28);

    glLineWidth(18);

    line(-17, 0, -17+step, -65);
    line(17, 0, 17-step, -65);

    glLineWidth(1);

    // Old shoes
    shoe(-17+step, -75, 0.45, damage);
    shoe(17-step, -75, 0.45, damage);

    glPopMatrix();
}

// Draw daughter
void daughter(float x, float y,
              float s, bool graduate)
{
    glPushMatrix();

    glTranslatef(x, y, 0);
    glScalef(s, s, 1);

    // Hair
    glColor3f(0.15, 0.10, 0.08);

    ellipse(0, 90, 33, 42);

    // Face
    glColor3f(0.95, 0.75, 0.55);

    circle(0, 95, 25);

    // Eyes
    glColor3f(0.1, 0.1, 0.1);

    circle(-8, 98, 3);
    circle(8, 98, 3);

    // Smile
    glBegin(GL_LINE_STRIP);

    for(int i = 180; i <= 360; i += 5)
    {
        float a = i*PI/180;

        glVertex2f(
            8*cos(a),
            86+5*sin(a)
        );
    }

    glEnd();

    // Dress
    if(graduate)
        glColor3f(0.10, 0.12, 0.18);
    else
        glColor3f(0.65, 0.35, 0.75);

    triangle(-38, -10,
             0, 70,
             38, -10);

    // Arms
    glColor3f(0.95, 0.75, 0.55);

    glLineWidth(7);

    line(-20, 45, -45, 10);
    line(20, 45, 45, 10);

    // Legs
    line(-15, -10, -15, -50);
    line(15, -10, 15, -50);

    glLineWidth(1);

    glColor3f(0.20, 0.15, 0.25);

    ellipse(-15, -50, 12, 5);
    ellipse(15, -50, 12, 5);

    // Graduation cap
    if(graduate)
    {
        glColor3f(0.08, 0.08, 0.12);

        rectangle(-30, 118, 60, 15);

        glBegin(GL_QUADS);

        glVertex2f(-55, 135);
        glVertex2f(0, 150);
        glVertex2f(55, 135);
        glVertex2f(0, 120);

        glEnd();

        glColor3f(1, 0.75, 0.15);

        line(40, 135, 40, 110);

        circle(40, 108, 4);
    }

    glPopMatrix();
}

// Gradient sky
void sky(float evening)
{
    glBegin(GL_QUADS);

    glColor3f(1, 0.85-evening*0.2, 0.60);

    glVertex2f(0, 0);
    glVertex2f(1000, 0);

    glColor3f(
        0.25+evening*0.5,
        0.60-evening*0.25,
        0.90-evening*0.4
    );

    glVertex2f(1000, 700);
    glVertex2f(0, 700);

    glEnd();
}

// Draw sun
void sun(float x, float y)
{
    glColor3f(1, 0.80, 0.20);

    circle(x, y, 45);
}

// Draw cloud
void cloud(float x, float y, float s)
{
    glPushMatrix();

    glTranslatef(x, y, 0);
    glScalef(s, s, 1);

    glColor3f(0.95, 0.97, 1);

    circle(-35, 0, 30);
    circle(0, 15, 40);
    circle(40, 0, 30);

    rectangle(-35, -20, 75, 25);

    glPopMatrix();
}

// Tree with shearing
void tree(float x, float y,
          float s, float wind)
{
    glPushMatrix();

    glTranslatef(x, y, 0);
    glScalef(s, s, 1);

    float sh = wind*sin(timeNow*3);

    GLfloat shear[] =
    {
        1,  0, 0, 0,
        sh, 1, 0, 0,
        0,  0, 1, 0,
        0,  0, 0, 1
    };

    glMultMatrixf(shear);

    glColor3f(0.45, 0.25, 0.12);

    rectangle(-12, 0, 24, 130);

    glColor3f(0.20, 0.60, 0.25);

    circle(-30, 130, 45);
    circle(30, 130, 45);
    circle(0, 175, 55);

    glPopMatrix();
}

// Draw outdoor environment
void outdoor(float evening)
{
    sky(evening);

    sun(830, 550-evening*150);

    cloud(
        fmod(timeNow*5, 1200)-100,
        550, 1
    );

    cloud(550, 570, 0.8);

    // Mountains
    glColor3f(0.40, 0.58, 0.62);

    triangle(0, 150, 200, 420, 430, 150);

    triangle(300, 150, 600, 470, 900, 150);

    // Ground
    glColor3f(0.30, 0.65, 0.30);

    rectangle(0, 0, 1000, 180);

    // Road
    glColor3f(0.65, 0.48, 0.32);

    rectangle(0, 80, 1000, 70);

    tree(80, 150, 0.8, 0.03);
    tree(930, 150, 0.9, 0.03);
}

// Draw house
void house(float x, float y)
{
    glColor3f(0.85, 0.72, 0.50);

    rectangle(x, y, 250, 190);

    glColor3f(0.60, 0.25, 0.18);

    triangle(x-25, y+190,
             x+125, y+300,
             x+275, y+190);

    // Door
    glColor3f(0.40, 0.23, 0.12);

    rectangle(x+95, y, 60, 110);

    // Windows
    glColor3f(0.40, 0.70, 0.90);

    rectangle(x+20, y+100, 50, 50);
    rectangle(x+180, y+100, 50, 50);
}

// Draw room
void room()
{
    glColor3f(0.92, 0.83, 0.67);

    rectangle(0, 0, 1000, 700);

    glColor3f(0.60, 0.40, 0.25);

    rectangle(0, 0, 1000, 150);

    // Window
    glColor3f(0.35, 0.20, 0.12);

    rectangle(700, 370, 220, 220);

    glColor3f(0.40, 0.65, 0.85);

    rectangle(710, 380, 200, 200);

    glColor3f(1, 0.85, 0.40);

    circle(850, 530, 30);

    glColor3f(0.35, 0.20, 0.12);

    rectangle(805, 380, 10, 200);
    rectangle(710, 475, 200, 10);
}

// Draw book
void book(float x, float y, float s)
{
    glPushMatrix();

    glTranslatef(x, y, 0);
    glScalef(s, s, 1);

    glColor3f(0.20, 0.40, 0.70);

    rectangle(-65, -40, 130, 80);

    glColor3f(1, 0.98, 0.90);

    rectangle(-60, -35, 57, 70);
    rectangle(3, -35, 57, 70);

    glColor3f(0.50, 0.50, 0.50);

    for(int i = -25; i < 30; i += 12)
    {
        line(-50, i, -10, i);
        line(10, i, 50, i);
    }

    glPopMatrix();
}

// Draw study table
void table(float x, float y)
{
    glColor3f(0.45, 0.25, 0.12);

    rectangle(x, y, 300, 25);

    rectangle(x+20, y-100, 20, 100);
    rectangle(x+260, y-100, 20, 100);
}

// Draw rain
void rain()
{
    glColor3f(0.60, 0.70, 0.85);

    for(int i = 0; i < 120; i++)
    {
        float x = (i*97)%1000;

        float y = 700-
            fmod(timeNow*280+i*73, 700);

        line(x, y, x-12, y-30);
    }
}

// Draw brick
void brick(float x, float y)
{
    glColor3f(0.70, 0.30, 0.18);

    rectangle(x, y, 75, 35);

    glColor3f(0.90, 0.55, 0.35);

    line(x, y+35, x+75, y+35);
}

// Draw calendar
void calendar(int year)
{
    glColor3f(1, 1, 1);

    rectangle(380, 430, 240, 180);

    glColor3f(0.75, 0.20, 0.20);

    rectangle(380, 565, 240, 45);

    char str[30];

    sprintf(str, "YEAR %d", year);

    glColor3f(1, 1, 1);

    text(455, 580, str);

    glColor3f(0.30, 0.30, 0.35);

    for(int i = 0; i < 5; i++)
    {
        for(int j = 0; j < 7; j++)
        {
            rectangle(
                395+j*30,
                445+i*22,
                12, 12
            );
        }
    }
}

// Draw certificate
void certificate(float x, float y, float s)
{
    glPushMatrix();

    glTranslatef(x, y, 0);
    glScalef(s, s, 1);

    glColor3f(1, 0.98, 0.85);

    rectangle(-70, -45, 140, 90);

    glColor3f(0.65, 0.45, 0.15);

    glLineWidth(3);

    glBegin(GL_LINE_LOOP);

    glVertex2f(-65, -40);
    glVertex2f(65, -40);
    glVertex2f(65, 40);
    glVertex2f(-65, 40);

    glEnd();

    glLineWidth(1);

    text(-48, 15, "DEGREE");

    line(-45, 0, 45, 0);
    line(-45, -10, 45, -10);

    glColor3f(0.80, 0.20, 0.20);

    circle(40, -25, 10);

    glPopMatrix();
}

// Scene 1: Before the Sunrise
void scene1()
{
    float t = timeNow;

    if(t < 12)
    {
        room();

        // Bed
        glColor3f(0.45, 0.25, 0.15);

        rectangle(120, 170, 350, 80);

        glColor3f(0.70, 0.80, 0.90);

        rectangle(120, 250, 350, 45);

        // Sleeping daughter
        glPushMatrix();

        glTranslatef(280, 285, 0);
        glRotatef(90, 0, 0, 1);

        daughter(0, 0, 0.65, false);

        glPopMatrix();

        father(650, 230, 1.1,
               0, 0.35, false);

        // Old shoes close-up
        shoe(470, 115, 1.2, 0.35);
        shoe(580, 115, 1.2, 0.35);
    }
    else
    {
        outdoor(0.3);

        house(100, 150);

        father(
            350+(t-12)*30,
            220, 1, 0, 0.35, true
        );
    }
}

// Scene 2: The Silent Struggle
void scene2()
{
    float t = timeNow-30;

    outdoor(0);

    // Construction site
    glColor3f(0.55, 0.55, 0.55);

    rectangle(600, 150, 320, 350);

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 4; j++)
        {
            brick(
                610+j*77,
                160+i*37
            );
        }
    }

    // Father carrying bricks
    float x = 200+
              220*(1+sin(t*0.35));

    father(x, 230, 1.1,
           0.1, 0.35+t*0.015, true);

    brick(x-38, 405);
    brick(x-38, 440);

    // Hot sun changes to rain
    if(t > 15)
    {
        glEnable(GL_BLEND);

        glBlendFunc(
            GL_SRC_ALPHA,
            GL_ONE_MINUS_SRC_ALPHA
        );

        glColor4f(0.20, 0.25, 0.35, 0.35);

        rectangle(0, 0, 1000, 700);

        glDisable(GL_BLEND);

        rain();
    }
}

// Scene 3: Her Dreams, His Sacrifice
void scene3()
{
    float t = timeNow-60;

    room();

    father(250, 240, 1.1,
           0.2, 0.8, false);

    daughter(720, 220, 0.9, false);

    // Father gives books to daughter
    Point p0 = {310, 290};
    Point p1 = {430, 400};
    Point p2 = {550, 400};
    Point p3 = {680, 270};

    Point p = bezier(
        p0, p1, p2, p3,
        limit(t/12)
    );

    book(p.x, p.y, 0.9);

    if(t > 15)
    {
        table(420, 180);

        book(570, 230, 1);

        glColor3f(0.30, 0.20, 0.15);

        text(320, 530,
             "Your education is my dream.");
    }

    shoe(250, 110, 1.1, 0.85);
}

// Scene 4: Years of Hard Work
void scene4()
{
    float t = timeNow-90;

    room();

    int year = 2010+(int)(t/2);

    calendar(year);

    // Father gradually becomes older
    float age = limit(t/30);

    father(200, 240, 1.1,
           age, 1, false);

    // Daughter grows up
    daughter(
        750, 230,
        0.7+0.6*age, false
    );

    table(370, 190);

    book(450, 240, 0.8);

    // Laptop
    glColor3f(0.20, 0.22, 0.25);

    rectangle(530, 220, 130, 90);

    glColor3f(0.40, 0.70, 0.85);

    rectangle(540, 230, 110, 70);

    glColor3f(0.15, 0.15, 0.18);

    rectangle(515, 210, 160, 12);

    glColor3f(0.25, 0.20, 0.15);

    text(350, 370,
         "Years pass. The dream remains.");
}

// Scene 5: A Dream Comes True
void scene5()
{
    float t = timeNow-120;

    outdoor(0.4);

    // University building
    glColor3f(0.85, 0.75, 0.60);

    rectangle(300, 170, 400, 300);

    glColor3f(0.55, 0.20, 0.20);

    triangle(270, 470,
             500, 590,
             730, 470);

    glColor3f(0.30, 0.55, 0.75);

    for(int i = 0; i < 5; i++)
    {
        rectangle(
            320+i*75,
            350, 50, 65
        );
    }

    glColor3f(0.20, 0.20, 0.25);

    text(440, 440, "UNIVERSITY");

    father(250, 230, 1.1,
           1, 1, false);

    // Daughter approaches father
    float x = 780-400*limit(t/18);

    daughter(x, 230, 1.3, true);

    certificate(x+55, 280, 0.65);

    // Celebration particles
    if(t > 18)
    {
        glPointSize(5);

        glBegin(GL_POINTS);

        for(int i = 0; i < 70; i++)
        {
            glColor3f(
                0.5+0.5*sin(i),
                0.5+0.5*cos(i),
                0.7
            );

            glVertex2f(
                (i*137)%1000,
                650-fmod(t*40+i*37, 500)
            );
        }

        glEnd();

        glPointSize(1);
    }
}

// Scene 6: The New Shoes
void scene6()
{
    float t = timeNow-150;

    room();

    father(250, 240, 1.1,
           1, 1, false);

    daughter(750, 240, 1.3, false);

    // Daughter gives new shoes
    Point p0 = {680, 290};
    Point p1 = {330, 260};

    Point r0 = {-200, 150};
    Point r1 = {-150, -100};

    Point p = hermite(
        p0, p1, r0, r1,
        limit(t/12)
    );

    if(t < 15)
    {
        shoe(p.x, p.y, 0.8, 0);

        // Reflection for second shoe
        glPushMatrix();

        glTranslatef(p.x+70, p.y, 0);

        glScalef(-1, 1, 1);

        shoe(0, 0, 0.8, 0);

        glPopMatrix();
    }
    else
    {
        // Father wears new shoes
        father(250, 240, 1.1,
               1, 0, false);

        // Display case for old shoes
        glColor3f(0.40, 0.25, 0.15);

        rectangle(350, 150, 300, 25);

        glColor3f(0.80, 0.90, 0.95);

        rectangle(365, 175, 270, 150);

        shoe(440, 220, 1.1, 1);
        shoe(560, 220, 1.1, 1);

        glColor3f(0.30, 0.20, 0.15);

        text(410, 290, "MY HERO'S SHOES");

        text(320, 530,
             "These shoes carried my dreams.");
    }
}

// Main display
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    if(timeNow < 30)
        scene1();

    else if(timeNow < 60)
        scene2();

    else if(timeNow < 90)
        scene3();

    else if(timeNow < 120)
        scene4();

    else if(timeNow < 150)
        scene5();

    else
        scene6();

    // Top title bar
    glColor3f(0.10, 0.10, 0.15);

    rectangle(0, 650, 1000, 50);

    glColor3f(1, 0.85, 0.40);

    if(timeNow < 30)
        text(20, 670,
             "Chapter 1: Before the Sunrise");

    else if(timeNow < 60)
        text(20, 670,
             "Chapter 2: The Silent Struggle");

    else if(timeNow < 90)
        text(20, 670,
             "Chapter 3: Her Dreams, His Sacrifice");

    else if(timeNow < 120)
        text(20, 670,
             "Chapter 4: Years of Hard Work");

    else if(timeNow < 150)
        text(20, 670,
             "Chapter 5: A Dream Comes True");

    else
        text(20, 670,
             "Chapter 6: The New Shoes");

    // Timer
    char timerText[50];

    int t = (int)timeNow;

    sprintf(timerText,
            "%02d:%02d / 03:00",
            t/60, t%60);

    glColor3f(1, 1, 1);

    text(830, 670, timerText);

    // Subtitle bar
    glColor3f(0.10, 0.10, 0.15);

    rectangle(0, 0, 1000, 55);

    glColor3f(1, 1, 1);

    if(timeNow < 30)
        text(20, 25,
             "Every morning, he walked for her future.");

    else if(timeNow < 60)
        text(20, 25,
             "His tired feet never stopped walking.");

    else if(timeNow < 90)
        text(20, 25,
             "He chose her books over his new shoes.");

    else if(timeNow < 120)
        text(20, 25,
             "She grew older. So did he.");

    else if(timeNow < 150)
        text(20, 25,
             "Her success was his greatest reward.");

    else
        text(20, 25,
             "Now it is her turn to care for him.");

    // Progress bar
    glColor3f(0.30, 0.30, 0.30);

    rectangle(0, 55, 1000, 5);

    glColor3f(1, 0.75, 0.20);

    rectangle(
        0, 55,
        1000*timeNow/180, 5
    );

    // Opening title
    if(timeNow < 5)
    {
        glColor3f(0.10, 0.10, 0.15);

        rectangle(120, 200, 760, 320);

        shoe(450, 425, 0.9, 1);
        shoe(550, 425, 0.9, 1);

        glColor3f(1, 0.85, 0.40);

        text(350, 370,
             "THE FATHER'S OLD SHOES");

        glColor3f(1, 1, 1);

        text(420, 320,
             "Silent Sacrifices");

        text(380, 270,
             "Computer Graphics Project");

        text(420, 230, "C++ and OpenGL");
    }

    // Ending screen
    if(timeNow >= 175)
    {
        glColor3f(0.10, 0.10, 0.15);

        rectangle(100, 190, 800, 330);

        shoe(450, 440, 0.8, 1);
        shoe(550, 440, 0.8, 0);

        glColor3f(1, 0.85, 0.40);

        text(350, 390,
             "THE FATHER'S OLD SHOES");

        glColor3f(1, 1, 1);

        text(380, 340,
             "His shoes wore out,");

        text(300, 300,
             "so her dreams could walk further.");

        text(420, 250, "Thank You!");

        text(450, 215, "THE END");
    }

    glutSwapBuffers();
}

// Animation timer
void timer(int value)
{
    int now = glutGet(GLUT_ELAPSED_TIME);

    float dt = (now-lastTime)/1000.0f;

    lastTime = now;

    if(!paused && timeNow < 180)
    {
        timeNow += dt;

        if(timeNow > 180)
            timeNow = 180;
    }

    glutPostRedisplay();

    glutTimerFunc(16, timer, 0);
}

// Keyboard control
void keyboard(unsigned char key, int x, int y)
{
    if(key == ' ')
        paused = !paused;

    if(key == 'r' || key == 'R')
    {
        timeNow = 0;
        paused = false;

        lastTime = glutGet(GLUT_ELAPSED_TIME);
    }

    if(key == 'n' || key == 'N')
    {
        timeNow = ((int)timeNow/30+1)*30;

        if(timeNow > 180)
            timeNow = 180;
    }

    if(key == 'b' || key == 'B')
    {
        timeNow = ((int)timeNow/30-1)*30;

        if(timeNow < 0)
            timeNow = 0;
    }

    if(key == 27)
        exit(0);

    glutPostRedisplay();
}

// Initialization
void init()
{
    glClearColor(0, 0, 0, 1);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluOrtho2D(0, 1000, 0, 700);

    glMatrixMode(GL_MODELVIEW);
}

// Main function
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB
    );

    glutInitWindowSize(1000, 700);

    glutInitWindowPosition(100, 50);

    glutCreateWindow(
        "The Father's Old Shoes"
    );

    init();

    glutDisplayFunc(display);

    glutKeyboardFunc(keyboard);

    lastTime = glutGet(GLUT_ELAPSED_TIME);

    glutTimerFunc(16, timer, 0);

    glutMainLoop();

    return 0;
}
