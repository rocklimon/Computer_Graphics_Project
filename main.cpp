#include<cstdio>
#include <GL/gl.h>
#include <GL/glut.h>
#define PI    3.141516
#include<math.h>

GLint time = 1; //1 = Day, 2 = Evening, 3 = Nigth
GLboolean light = false;
GLfloat position = 20.0f;
GLfloat positionc = 0.0f;
GLfloat busposition = 0.0f;
GLfloat carposition = 0.0f;
GLfloat carposition2 = 5.0f;
GLfloat position_car1x=0;
GLfloat carSmokeposition = 0.0f;
GLfloat position_train1x=0;

GLfloat speedm = 0.50f;
GLfloat speedr = 0.05f;
GLfloat speedc = 0.05f;
GLfloat busspeed = 0.3f;
GLfloat carspeed = 0.4f;
GLfloat carSmokeSpeed = 0.008f;

GLfloat positions = 0.0f;
GLfloat speeds = 0.04f;
GLfloat positionb = 0.0f;

GLfloat slrortate = 0.0f, slfactor = 3.0f; //Sky Light on BD5

///Obj_1
void drawRailwayLine() {
    // Draw the railway ground (Gravel base)
    glColor3f(0.4f, 0.4f, 0.4f);  // Dark grey for ballast (stones under rails)
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.8f);
    glVertex2f(0.0f, 1.5f);
    glVertex2f(24.0f, 1.5f);
    glVertex2f(24.0f, 0.8f);
    glEnd();

    // Draw the two parallel steel rails (Shiny Metal)
    glColor3f(0.6f, 0.6f, 0.6f);  // Light grey for metallic effect
    glBegin(GL_QUADS);
    // Left rail
    glVertex2f(0.0f, 1.3f);
    glVertex2f(0.0f, 1.4f);
    glVertex2f(24.0f, 1.4f);
    glVertex2f(24.0f, 1.3f);
    glEnd();

    glBegin(GL_QUADS);
    // Right rail
    glVertex2f(0.0f, 0.9f);
    glVertex2f(0.0f, 1.0f);
    glVertex2f(24.0f, 1.0f);
    glVertex2f(24.0f, 0.9f);
    glEnd();

    // Draw evenly spaced wooden ties (Dark brown for realism)
    glColor3f(0.4f, 0.2f, 0.1f);
    for (float x = 0.0f; x < 24.0f; x += 1.0f) {  // More spacing for realism
        glBegin(GL_QUADS);
        glVertex2f(x, 0.8f);
        glVertex2f(x, 1.5f);
        glVertex2f(x + 0.2f, 1.5f);
        glVertex2f(x + 0.2f, 0.8f);
        glEnd();
    }

    // Darken edges of wooden ties for 3D effect
    glColor3f(0.3f, 0.15f, 0.05f);
    for (float x = 0.0f; x < 24.0f; x += 1.0f) {
        glBegin(GL_LINES);
        glVertex2f(x, 0.8f);
        glVertex2f(x, 1.5f);
        glEnd();
    }

    // Add a slight shine effect on the rails
    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_LINES);
    glVertex2f(0.0f, 1.4f);
    glVertex2f(24.0f, 1.4f);
    glVertex2f(0.0f, 1.0f);
    glVertex2f(24.0f, 1.0f);
    glEnd();
}
///Obj_2
void drawTrain()
{
    /**....................................... Train ..........................................**/
    /**....................................... Trainr ..........................................**/
     glPushMatrix();  // Save current transformation state

    // Apply translation to position the train on the screen
    glTranslatef(0.5f, -2.5f, 0.0f);  // Translate the train in X and Y directions

    // Apply scaling to resize the train
    glScalef(29.5f, 29.0f, 1.0f);  // Scale train (larger width, normal height)
        glPushMatrix();
        glTranslatef(position_train1x, 0.0f, 0.0f);
    ///Wheel of the train(Right Side);
       GLfloat x=0.12f;GLfloat  y=0.14f;GLfloat  radius =.022f;
       int triangleAmount = 100; ///# of lines used to draw circle
        GLfloat twicePi =2.0f * PI;
        glColor3f(0.0, 0.0, 0.0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); /// center of circle
        for(float i = 1.0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
        glEnd();
        ///Wheel of the train(Left Side);
       x=-0.01f;  y=0.14f;  radius =.022f;
        triangleAmount = 100; ///# of lines used to draw circle
         twicePi =2.0f * PI;
        glColor3f(0.0, 0.0, 0.0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); /// center of circle
        for(float i = 1.0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
        glEnd();
    /**....................................... Train 1 Cabin ..........................................**/
    glBegin(GL_POLYGON);
    glColor3f(0.227f, 0.4f, 0.259f);
    glVertex2f(-0.05f, 0.14f);
    glVertex2f(-0.05f, 0.25f);
    glVertex2f(-0.02f, 0.28f);
    glVertex2f(0.19f, 0.28f);
    glVertex2f(0.19f, 0.17f);
    glVertex2f(0.16f, 0.14f);
    glEnd();
     ///Cabin(Front);
    glBegin(GL_QUADS);
    glColor3f(0.114f, 0.251f, 0.141f);
    glVertex2f(0.16f, 0.14f);
    glVertex2f(0.16f, 0.25f);
    glVertex2f(0.19f, 0.28f);
    glVertex2f(0.19f, 0.17f);
    glEnd();
    ///Left Window(Cabin);
     glBegin(GL_QUADS);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(-0.02f, 0.18f);
    glVertex2f(-0.02f, 0.22f);
    glVertex2f(0.02f, 0.22f);
    glVertex2f(0.02f, 0.18f);
    glEnd();

        ///Left Window(Passenger_Body);
    glBegin(GL_QUADS);
    glColor3f(0.471f, 0.227f, 0.58f);
    glVertex2f(-0.02f, 0.18f);
    glVertex2f(-0.02f, 0.19f);
    glVertex2f(-0.01f, 0.19f);
    glVertex2f(0.0f, 0.18f);
    glEnd();

   ///Left Window(Passenger_Head);
    x=-0.01f;  y=0.20f;  radius =.01f;
        triangleAmount = 100; ///# of lines used to draw circle

         twicePi =2.0f * PI;

        glColor3f(0.902f, 0.714f, 0.475f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); /// center of circle
        for(float i = 1.0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
        glEnd();

    ///Right Window(Cabin);
     glBegin(GL_QUADS);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(0.08f, 0.18f);
    glVertex2f(0.08f, 0.22f);
    glVertex2f(0.12f, 0.22f);
    glVertex2f(0.12f, 0.18f);
    glEnd();

        ///Right Window(Passenger_Body)
    glBegin(GL_POLYGON);
    glColor3f(0.471f, 0.227f, 0.58f);
    glVertex2f(0.10f, 0.18f);
    glVertex2f(0.12f, 0.18f);
    glVertex2f(0.12f, 0.19f);
    glVertex2f(0.11f, 0.19f);
    glVertex2f(0.10f, 0.18f);
    glEnd();

    ///Right Window(Passenger_Passenger_Head)
     x=0.11f;  y=0.20f;  radius =.01f;
        triangleAmount = 100; ///# of lines used to draw circle

         twicePi =2.0f * PI;

        glColor3f(0.902f, 0.714f, 0.475f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); /// center of circle
        for(float i = 1.0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
        glEnd();


    glPushMatrix();
    glTranslated(-0.24f,0.0f,0.0f);
      x=0.12f;  y=0.14f;  radius =.022f;
        triangleAmount = 100; ///# of lines used to draw circle
         twicePi =2.0f * PI;
        glColor3f(0.0, 0.0, 0.0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); /// center of circle
        for(float i = 1.0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
        glEnd();
        ///Wheel of the train(Left Side);
       x=-0.01f;  y=0.14f;  radius =.022f;
        triangleAmount = 100; ///# of lines used to draw circle
         twicePi =2.0f * PI;
        glColor3f(0.0, 0.0, 0.0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); /// center of circle
        for(float i = 1.0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
        glEnd();
     glBegin(GL_POLYGON);
    glColor3f(0.227f, 0.4f, 0.259f);
    glVertex2f(-0.05f, 0.14f);
    glVertex2f(-0.05f, 0.25f);
    glVertex2f(-0.02f, 0.28f);
    glVertex2f(0.19f, 0.28f);
    glVertex2f(0.19f, 0.17f);
    glVertex2f(0.16f, 0.14f);
    glEnd();

     glBegin(GL_QUADS);
    glColor3f(0.114f, 0.251f, 0.141f);
    glVertex2f(0.16f, 0.14f);
    glVertex2f(0.16f, 0.25f);
    glVertex2f(0.19f, 0.28f);
    glVertex2f(0.19f, 0.17f);
    glEnd();
    ///Left Window(Cabin);
     glBegin(GL_QUADS);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(-0.02f, 0.18f);
    glVertex2f(-0.02f, 0.22f);
    glVertex2f(0.02f, 0.22f);
    glVertex2f(0.02f, 0.18f);
    glEnd();

        ///Left Window(Passenger_Body);
    glBegin(GL_QUADS);
    glColor3f(0.471f, 0.227f, 0.58f);
    glVertex2f(-0.02f, 0.18f);
    glVertex2f(-0.02f, 0.19f);
    glVertex2f(-0.01f, 0.19f);
    glVertex2f(0.0f, 0.18f);
    glEnd();

   ///Left Window(Passenger_Head);
    x=-0.01f;  y=0.20f;  radius =.01f;
        triangleAmount = 100; ///# of lines used to draw circle

         twicePi =2.0f * PI;

        glColor3f(0.902f, 0.714f, 0.475f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); /// center of circle
        for(float i = 1.0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
        glEnd();

    ///Right Window(Cabin);
     glBegin(GL_QUADS);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(0.08f, 0.18f);
    glVertex2f(0.08f, 0.22f);
    glVertex2f(0.12f, 0.22f);
    glVertex2f(0.12f, 0.18f);
    glEnd();

        ///Right Window(Passenger_Body)
    glBegin(GL_POLYGON);
    glColor3f(0.471f, 0.227f, 0.58f);
    glVertex2f(0.10f, 0.18f);
    glVertex2f(0.12f, 0.18f);
    glVertex2f(0.12f, 0.19f);
    glVertex2f(0.11f, 0.19f);
    glVertex2f(0.10f, 0.18f);
    glEnd();

    ///Right Window(Passenger_Passenger_Head)
     x=0.11f;  y=0.20f;  radius =.01f;
        triangleAmount = 100; ///# of lines used to draw circle

         twicePi =2.0f * PI;

        glColor3f(0.902f, 0.714f, 0.475f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); /// center of circle
        for(float i = 1.0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
        glEnd();


    glTranslated(-0.24f,0.0f,0.0f);
      x=0.12f;  y=0.14f;  radius =.022f;
        triangleAmount = 100; ///# of lines used to draw circle
         twicePi =2.0f * PI;
        glColor3f(0.0, 0.0, 0.0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); /// center of circle
        for(float i = 1.0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
        glEnd();
        ///Wheel of the train(Left Side);
       x=-0.01f;  y=0.14f;  radius =.022f;
        triangleAmount = 100; ///# of lines used to draw circle
         twicePi =2.0f * PI;
        glColor3f(0.0, 0.0, 0.0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); /// center of circle
        for(float i = 1.0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
        glEnd();
     glBegin(GL_POLYGON);
    glColor3f(0.227f, 0.4f, 0.259f);
    glVertex2f(-0.05f, 0.14f);
    glVertex2f(-0.05f, 0.25f);
    glVertex2f(-0.02f, 0.28f);
    glVertex2f(0.19f, 0.28f);
    glVertex2f(0.19f, 0.17f);
    glVertex2f(0.16f, 0.14f);
    glEnd();

     glBegin(GL_QUADS);
    glColor3f(0.114f, 0.251f, 0.141f);
    glVertex2f(0.16f, 0.14f);
    glVertex2f(0.16f, 0.25f);
    glVertex2f(0.19f, 0.28f);
    glVertex2f(0.19f, 0.17f);
    glEnd();
    ///Left Window(Cabin);
     glBegin(GL_QUADS);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(-0.02f, 0.18f);
    glVertex2f(-0.02f, 0.22f);
    glVertex2f(0.02f, 0.22f);
    glVertex2f(0.02f, 0.18f);
    glEnd();

        ///Left Window(Passenger_Body);
    glBegin(GL_QUADS);
    glColor3f(0.471f, 0.227f, 0.58f);
    glVertex2f(-0.02f, 0.18f);
    glVertex2f(-0.02f, 0.19f);
    glVertex2f(-0.01f, 0.19f);
    glVertex2f(0.0f, 0.18f);
    glEnd();

   ///Left Window(Passenger_Head);
    x=-0.01f;  y=0.20f;  radius =.01f;
        triangleAmount = 100; ///# of lines used to draw circle

         twicePi =2.0f * PI;

        glColor3f(0.902f, 0.714f, 0.475f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); /// center of circle
        for(float i = 1.0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
        glEnd();

    ///Right Window(Cabin);
     glBegin(GL_QUADS);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(0.08f, 0.18f);
    glVertex2f(0.08f, 0.22f);
    glVertex2f(0.12f, 0.22f);
    glVertex2f(0.12f, 0.18f);
    glEnd();

        ///Right Window(Passenger_Body)
    glBegin(GL_POLYGON);
    glColor3f(0.471f, 0.227f, 0.58f);
    glVertex2f(0.10f, 0.18f);
    glVertex2f(0.12f, 0.18f);
    glVertex2f(0.12f, 0.19f);
    glVertex2f(0.11f, 0.19f);
    glVertex2f(0.10f, 0.18f);
    glEnd();

    ///Right Window(Passenger_Passenger_Head)
     x=0.11f;  y=0.20f;  radius =.01f;
        triangleAmount = 100; ///# of lines used to draw circle

         twicePi =2.0f * PI;

        glColor3f(0.902f, 0.714f, 0.475f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); /// center of circle
        for(float i = 1.0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
        glEnd();

        glPopMatrix();
    /**....................................... Trainr Engine ..........................................**/

        ///First wheel of left side;
        x=0.22f;  y=0.14f;  radius =.022f;
        triangleAmount = 100; ///# of lines used to draw circle
         twicePi =2.0f * PI;
        glColor3f(0.0, 0.0, 0.0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); /// center of circle
        for(float i = 1.0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
        glEnd();

        ///Seocond wheel of Left side;
         x=0.27f;  y=0.14f;  radius =.022f;
        triangleAmount = 100; ///# of lines used to draw circle
        twicePi =2.0f * PI;
        glColor3f(0.0, 0.0, 0.0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); /// center of circle
        for(float i = 1.0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
        glEnd();

        ///First wheel of Right side;
         x=0.45f;  y=0.14f;  radius =.022f;
        triangleAmount = 100; ///# of lines used to draw circle
         twicePi =2.0f * PI;
        glColor3f(0.0, 0.0, 0.0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); /// center of circle
        for(float i = 1.0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
        glEnd();
        ///Second wheel of Right side;
         x=0.415f;  y=0.14f;  radius =.022f;
        triangleAmount = 100; ///# of lines used to draw circle
         twicePi =2.0f * PI;
        glColor3f(0.0, 0.0, 0.0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); /// center of circle
        for(float i = 1.0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
        glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.839f, 0.467f, 0.114f);
    glVertex2f(0.19f, 0.14f);
    glVertex2f(0.19f, 0.25f);
    glVertex2f(0.22f, 0.28f);
    glVertex2f(0.27f, 0.28f);
    glVertex2f(0.27f, 0.27f);
    glVertex2f(0.50f, 0.27f);
    glVertex2f(0.50f, 0.17f);
    glVertex2f(0.48f, 0.15f);
    glVertex2f(0.25f, 0.15f);
    glVertex2f(0.24f, 0.14f);
    glVertex2f(0.17f, 0.14f);
    glEnd();

     ///Back of the engine(Front);
    glBegin(GL_QUADS);
    glColor3f(0.839f, 0.294f, 0.114f);
    glVertex2f(0.24f, 0.14f);
    glVertex2f(0.24f, 0.25f);
    glVertex2f(0.25f, 0.25f);
    glVertex2f(0.25f, 0.15f);
    glEnd();

     ///Back of the engine(Front_Upper);
    glBegin(GL_QUADS);
    glColor3f(0.839f, 0.294f, 0.114f);
    glVertex2f(0.24f, 0.25f);
    glVertex2f(0.27f, 0.28f);
    glVertex2f(0.27f, 0.27f);
    glVertex2f(0.25f, 0.25f);
    glEnd();

    ///Front of the engine(Front);
    glBegin(GL_POLYGON);
    glColor3f(0.839f, 0.294f, 0.114f);
    glVertex2f(0.48f, 0.15f);
    glVertex2f(0.48f, 0.25f);
    glVertex2f(0.50f, 0.27f);
    glVertex2f(0.50f, 0.17f);
    glEnd();

    ///Front of the engine(Back_Step);
    glBegin(GL_QUADS);
    glColor3f(0.82f, 0.816f, 0.451f);
    glVertex2f(0.19f, 0.20f);
    glVertex2f(0.19f, 0.23f);
    glVertex2f(0.24f, 0.23f);
    glVertex2f(0.24f, 0.20f);
    glEnd();

    ///Front of the engine(Stape);
    glBegin(GL_QUADS);
    glColor3f(0.722f, 0.714f, 0.322f);
    glVertex2f(0.24f, 0.20f);
    glVertex2f(0.24f, 0.23f);
    glVertex2f(0.25f, 0.24f);
    glVertex2f(0.25f, 0.21f);
    glEnd();

    ///Front of the engine(Stape);
    glBegin(GL_QUADS);
    glColor3f(0.82f, 0.816f, 0.451f);
    glVertex2f(0.25f, 0.21f);
    glVertex2f(0.25f, 0.24f);
    glVertex2f(0.48f, 0.24f);
    glVertex2f(0.48f, 0.21f);
    glEnd();

     ///Front of the engine(Stape_Front);
    glBegin(GL_QUADS);
    glColor3f(0.722f, 0.714f, 0.322f);
    glVertex2f(0.48f, 0.21f);
    glVertex2f(0.48f, 0.24f);
    glVertex2f(0.50f, 0.25f);
    glVertex2f(0.50f, 0.23f);
    glEnd();

    ///Front of the engine(Side Black Side);
    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(0.24f, 0.14f);
    glVertex2f(0.25f, 0.15f);
    glVertex2f(0.48f, 0.15f);
    glVertex2f(0.47f, 0.14f);
    glEnd();

    ///Front of the engine(Side Black Side(Upper));
    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(0.38f, 0.19f);
    glVertex2f(0.38f, 0.24f);
    glVertex2f(0.46f, 0.24f);
    glVertex2f(0.46f, 0.19f);
    glEnd();

     ///Back of the Engine(Window)......................................................
    glBegin(GL_QUADS);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(0.195f, 0.18f);
    glVertex2f(0.195f, 0.22f);
    glVertex2f(0.235f, 0.22f);
    glVertex2f(0.235f, 0.18f);
    glEnd();

     ///1st Engine Driver(Window)......................................................
    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(0.195f, 0.18f);
    glVertex2f(0.195f, 0.19f);
    glVertex2f(0.205f, 0.19f);
    glVertex2f(0.215f, 0.18f);
    glVertex2f(0.195f, 0.18f);
    glEnd();

    ///1st Engine(Driver_Head);
    x=0.205f;  y=0.20f;  radius =.01f;
        triangleAmount = 100; ///# of lines used to draw circle

         twicePi =2.0f * PI;

        glColor3f(0.902f, 0.714f, 0.475f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y); /// center of circle
        for(float i = 1.0; i <= triangleAmount;i++) {
            glVertex2f( x + (radius * cos(i *  twicePi / triangleAmount)),
                        y + (radius * sin(i * twicePi / triangleAmount)) );
        }
        glEnd();


     ///Front of the engine(Side Black Side(White line));
     glLineWidth(2);
    glBegin(GL_LINES);
    glColor3f(0.561f, 0.553f, 0.384f);
    glVertex2f(0.38f, 0.19f);
    glVertex2f(0.38f, 0.24f);
    glEnd();

    glPushMatrix();
    glTranslated(0.01f,0.0f,0.0f);
    glBegin(GL_LINES);
    glColor3f(0.561f, 0.553f, 0.384f);
    glVertex2f(0.38f, 0.19f);
    glVertex2f(0.38f, 0.24f);
    glEnd();

    glTranslated(0.01f,0.0f,0.0f);
    glBegin(GL_LINES);
    glColor3f(0.561f, 0.553f, 0.384f);
    glVertex2f(0.38f, 0.19f);
    glVertex2f(0.38f, 0.24f);
    glEnd();

    glTranslated(0.01f,0.0f,0.0f);
    glBegin(GL_LINES);
    glColor3f(0.561f, 0.553f, 0.384f);
    glVertex2f(0.38f, 0.19f);
    glVertex2f(0.38f, 0.24f);
    glEnd();

    glTranslated(0.01f,0.0f,0.0f);
    glBegin(GL_LINES);
    glColor3f(0.561f, 0.553f, 0.384f);
    glVertex2f(0.38f, 0.19f);
    glVertex2f(0.38f, 0.24f);
    glEnd();

    glTranslated(0.01f,0.0f,0.0f);
    glBegin(GL_LINES);
    glColor3f(0.561f, 0.553f, 0.384f);
    glVertex2f(0.38f, 0.19f);
    glVertex2f(0.38f, 0.24f);
    glEnd();

    glTranslated(0.01f,0.0f,0.0f);
    glBegin(GL_LINES);
    glColor3f(0.561f, 0.553f, 0.384f);
    glVertex2f(0.38f, 0.19f);
    glVertex2f(0.38f, 0.24f);
    glEnd();

    glTranslated(0.01f,0.0f,0.0f);
    glBegin(GL_LINES);
    glColor3f(0.561f, 0.553f, 0.384f);
    glVertex2f(0.38f, 0.19f);
    glVertex2f(0.38f, 0.24f);
    glEnd();

    glTranslated(0.01f,0.0f,0.0f);
    glBegin(GL_LINES);
    glColor3f(0.561f, 0.553f, 0.384f);
    glVertex2f(0.38f, 0.19f);
    glVertex2f(0.38f, 0.24f);
    glEnd();


    glPopMatrix();
    glPopMatrix();
    glPopMatrix();
    ///End Of the trainr..................................................................
}



///Obj_3
void sky()
{
    glBegin(GL_POLYGON);     ///SKY PART1
    glColor3ub(133,186,228);
    glVertex2f(0.00f,19.00f);
    glVertex2f(0.00f,20.00f);
    glVertex2f(24.00f,20.0f);
    glVertex2f(24.00f,19.0f);
    glEnd();

    glBegin(GL_POLYGON);     ///SKY PART2
    glColor3ub(166,204,236);;
    glVertex2f(0.00f,18.0f);
    glVertex2f(0.00f,19.0f);
    glVertex2f(24.00f,19.0f);
    glVertex2f(24.00f,18.0f);
    glEnd();

    glBegin(GL_POLYGON);     ///SKY PART3
    glColor3ub(190,218,241);
    glVertex2f(0.00f,17.0f);
    glVertex2f(0.00f,18.0f);
    glVertex2f(24.00f,18.0f);
    glVertex2f(24.00f,17.0f);
    glEnd();

    glBegin(GL_POLYGON);     ///SKY PART4
    glColor3ub(208,228,244);
    glVertex2f(0.00f,16.0f);
    glVertex2f(0.00f,17.0f);
    glVertex2f(24.0f,17.0f);
    glVertex2f(24.0f,16.0f);
    glEnd();
}

void nightSky(){
    glBegin(GL_POLYGON);     ///NIGHT SKY PART1
    glColor3ub(117,70,174);
    glVertex2f(0.00f,19.00f);
    glVertex2f(0.00f,20.00f);
    glVertex2f(24.00f,20.0f);
    glVertex2f(24.00f,19.0f);
    glEnd();

    glBegin(GL_POLYGON);     ///NIGHT SKY PART2
    glColor3ub(134,89, 189);;
    glVertex2f(0.00f,18.0f);
    glVertex2f(0.00f,19.0f);
    glVertex2f(24.00f,19.0f);
    glVertex2f(24.00f,18.0f);
    glEnd();

    glBegin(GL_POLYGON);     ///NIGHT SKY PART3
    glColor3ub(160,126,203);
    glVertex2f(0.00f,17.0f);
    glVertex2f(0.00f,18.0f);
    glVertex2f(24.00f,18.0f);
    glVertex2f(24.00f,17.0f);
    glEnd();

    glBegin(GL_POLYGON);     ///NIGHT SKY PART4
    glColor3ub(173,142,210);
    glVertex2f(0.00f,16.0f);
    glVertex2f(0.00f,17.0f);
    glVertex2f(24.0f,17.0f);
    glVertex2f(24.0f,16.0f);
    glEnd();
}
//Obj_4
void footpath()
{
    int r = 44;
    int g = 44;
    int b = 44;

    glPushMatrix();
    glTranslatef(8.80f, 15.56f, 0.0f);

    glScalef(8.8f, 8.8f, 1.0f);

    glBegin(GL_POLYGON); ///footpath
    glColor3ub(131, 131, 131);
    glVertex2f(2.10f, -0.45f);
    glVertex2f(-1.0f, -0.45f);
    glVertex2f(-1.0f, -0.5f);
    glVertex2f(2.10f, -0.5f);
    glEnd();

    glBegin(GL_POLYGON); ///footpath
    glColor3ub(r, g, b);
    glVertex2f(-1.0f, -0.52f);
    glVertex2f(-0.9f, -0.52f);
    glVertex2f(-0.9f, -0.5f);
    glVertex2f(-1.0f, -0.5f);
    glEnd();

    glBegin(GL_POLYGON); ///footpath
    glColor3ub(r, g, b);
    glVertex2f(-0.8f, -0.52f);
    glVertex2f(-0.7f, -0.52f);
    glVertex2f(-0.7f, -0.5f);
    glVertex2f(-0.8f, -0.5f);
    glEnd();

    glBegin(GL_POLYGON); ///footpath
    glColor3ub(r, g, b);
    glVertex2f(-0.6f, -0.52f);
    glVertex2f(-0.5f, -0.52f);
    glVertex2f(-0.5f, -0.5f);
    glVertex2f(-0.6f, -0.5f);
    glEnd();

    glBegin(GL_POLYGON); ///footpath
    glColor3ub(r, g, b);
    glVertex2f(-0.4f, -0.52f);
    glVertex2f(-0.3f, -0.52f);
    glVertex2f(-0.3f, -0.5f);
    glVertex2f(-0.4f, -0.5f);
    glEnd();

    glBegin(GL_POLYGON); ///footpath
    glColor3ub(r, g, b);
    glVertex2f(-0.2f, -0.52f);
    glVertex2f(-0.1f, -0.52f);
    glVertex2f(-0.1f, -0.5f);
    glVertex2f(-0.2f, -0.5f);
    glEnd();

    glBegin(GL_POLYGON); ///footpath
    glColor3ub(r, g, b);
    glVertex2f(0.0f, -0.52f);
    glVertex2f(0.1f, -0.52f);
    glVertex2f(0.1f, -0.5f);
    glVertex2f(0.0f, -0.5f);
    glEnd();

    glBegin(GL_POLYGON); ///footpath
    glColor3ub(r, g, b);
    glVertex2f(0.2f, -0.52f);
    glVertex2f(0.3f, -0.52f);
    glVertex2f(0.3f, -0.5f);
    glVertex2f(0.2f, -0.5f);
    glEnd();

    glBegin(GL_POLYGON); ///footpath
    glColor3ub(r, g, b);
    glVertex2f(0.4f, -0.52f);
    glVertex2f(0.5f, -0.52f);
    glVertex2f(0.5f, -0.5f);
    glVertex2f(0.4f, -0.5f);
    glEnd();

    glBegin(GL_POLYGON); ///footpath
    glColor3ub(r, g, b);
    glVertex2f(0.6f, -0.52f);
    glVertex2f(0.7f, -0.52f);
    glVertex2f(0.7f, -0.5f);
    glVertex2f(0.6f, -0.5f);
    glEnd();

    glBegin(GL_POLYGON); ///footpath
    glColor3ub(r, g, b);
    glVertex2f(0.8f, -0.52f);
    glVertex2f(0.9f, -0.52f);
    glVertex2f(0.9f, -0.5f);
    glVertex2f(0.8f, -0.5f);
    glEnd();

    glBegin(GL_POLYGON); ///footpath
    glColor3ub(r, g, b);
    glVertex2f(1.0f, -0.52f);
    glVertex2f(1.1f, -0.52f);
    glVertex2f(1.1f, -0.5f);
    glVertex2f(1.0f, -0.5f);
    glEnd();

    glBegin(GL_POLYGON); ///footpath
    glColor3ub(r, g, b);
    glVertex2f(1.2f, -0.52f);
    glVertex2f(1.3f, -0.52f);
    glVertex2f(1.3f, -0.5f);
    glVertex2f(1.2f, -0.5f);
    glEnd();

    glBegin(GL_POLYGON); ///footpath
    glColor3ub(r, g, b);
    glVertex2f(1.4f, -0.52f);
    glVertex2f(1.5f, -0.52f);
    glVertex2f(1.5f, -0.5f);
    glVertex2f(1.4f, -0.5f);
    glEnd();

    glBegin(GL_POLYGON); ///footpath
    glColor3ub(r, g, b);
    glVertex2f(1.6f, -0.52f);
    glVertex2f(1.7f, -0.52f);
    glVertex2f(1.7f, -0.5f);
    glVertex2f(1.6f, -0.5f);
    glEnd();

    glBegin(GL_POLYGON); ///footpath
    glColor3ub(r, g, b);
    glVertex2f(1.8f, -0.52f);
    glVertex2f(1.9f, -0.52f);
    glVertex2f(1.9f, -0.5f);
    glVertex2f(1.8f, -0.5f);
    glEnd();

    glBegin(GL_POLYGON); ///footpath
    glColor3ub(r, g, b);
    glVertex2f(2.0f, -0.52f);
    glVertex2f(2.1f, -0.52f);
    glVertex2f(2.1f, -0.5f);
    glVertex2f(2.0f, -0.5f);
    glEnd();

    glPopMatrix();
}


///obj_5
void road()
{
    glBegin(GL_POLYGON); //road
    glColor3ub(86, 44, 44);

    glVertex2f(0.0f, 9.0f);
    glVertex2f(0.0f, 11.0f);
    glVertex2f(24.0f, 11.0f);
    glVertex2f(24.0f, 9.0f);
    glEnd();



    glLineWidth(2.5); //road track
    glBegin(GL_LINES);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(0.0f, 10.0f);
    glVertex2f(24.0f, 10.0f);
    glEnd();

    footpath();
}
///obj_6
void StationSeatingArea()
{
     //--------------------------------------------- Bus Stop START
    glBegin(GL_QUADS);                    // back glass
    glColor4ub(100, 149, 237, 100);
    glVertex2f(0.15f, -0.45f);
    glVertex2f(0.15f, -0.30f);
    glVertex2f(-0.05f, -0.30f);
    glVertex2f(-0.05f, -0.45f);
    glEnd();

    glLineWidth(5);                       // back borders - vertical 2
    glBegin(GL_LINES);
	glColor3ub(105,105,105);
	glVertex2f(0.15f, -0.5f);
	glVertex2f(0.15f, -0.30f);
	glEnd();

    glBegin(GL_LINES);
	glColor3ub(105,105,105);
	glVertex2f(-0.05f, -0.5f);
	glVertex2f(-0.05f, -0.30f);
	glEnd();

    glBegin(GL_LINES);                // horizontal 2
	glColor3ub(105,105,105);
	glVertex2f(-0.05f, -0.45f);
	glVertex2f(0.15f, -0.45f);
	glEnd();

    glBegin(GL_LINES);
	glColor3ub(105,105,105);
	glVertex2f(-0.05f, -0.30f);
	glVertex2f(0.15f, -0.30f);
	glEnd();

    glBegin(GL_LINES);                    // middle 2
	glColor3ub(105,105,105);
	glVertex2f(0.015f, -0.45f);
	glVertex2f(0.015f, -0.30f);
	glEnd();

    glBegin(GL_LINES);
	glColor3ub(105,105,105);
	glVertex2f(0.085f, -0.45f);
	glVertex2f(0.085f, -0.30f);
	glEnd();

    glBegin(GL_POLYGON);                  //top cover
    glColor3ub(119, 136, 153);
	glVertex2f(0.153f, -0.30f);
    glVertex2f(0.17f, -0.25);
    glVertex2f(-0.07f, -0.25f);
	glVertex2f(-0.053f, -0.30f);
    glEnd();

    glLineWidth(3);
    glBegin(GL_LINES);                    //bench main
	glColor3ub(255,127,80);
	glVertex2f(-0.01f, -0.47f);
	glVertex2f(0.11f, -0.47f);
	glEnd();

    glBegin(GL_LINES);                    //bench back vertical 2 grill
    glColor3ub(255,127,80);
	glVertex2f(0.015f, -0.5f);
	glVertex2f(0.015f, -0.42f);
	glEnd();

    glBegin(GL_LINES);
	glColor3ub(255,127,80);
	glVertex2f(0.085f, -0.5f);
	glVertex2f(0.085f, -0.42f);
	glEnd();

    glLineWidth(2);                         //bench back horizontal grills
    glBegin(GL_LINES);
	glColor3ub(255,127,80);
	glVertex2f(0.0f, -0.42f);
	glVertex2f(0.10f, -0.42f);
	glEnd();

    glBegin(GL_LINES);
	glColor3ub(255,127,80);
	glVertex2f(0.0f, -0.43f);
	glVertex2f(0.10f, -0.43f);
	glEnd();

    glBegin(GL_LINES);
	glColor3ub(255,127,80);
	glVertex2f(0.0f, -0.44f);
	glVertex2f(0.10f, -0.44f);
	glEnd();

    glBegin(GL_LINES);
	glColor3ub(255,127,80);
	glVertex2f(0.0f, -0.45f);
	glVertex2f(0.10f, -0.45f);
	glEnd();

    glLineWidth(3);                  // bench legs
	glBegin(GL_LINES);
    glColor3ub(255,127,80);
	glVertex2f(0.0f, -0.5f);
	glVertex2f(0.0f, -0.47f);
	glEnd();

    glBegin(GL_LINES);
	glColor3ub(255,127,80);
	glVertex2f(0.1f, -0.5f);
	glVertex2f(0.1f, -0.47f);
	glEnd();

    glBegin(GL_LINES);                //Bus stop sign
	glColor3ub(119, 136, 153);
	glVertex2f(-0.075f, -0.5f);
	glVertex2f(-0.075f, -0.4f);
	glEnd();

    glBegin(GL_QUADS);
    glColor3ub(255,0,0);
    glVertex2f(-0.06f, -0.4f);
    glVertex2f(-0.06f, -0.35f);
    glVertex2f(-0.09f, -0.35f);
    glVertex2f(-0.09f, -0.4f);
    glEnd();
}
///obj_7
void drawStationName() {
    // Draw the board (background rectangle for the platform name)
    glColor3f(0.2f, 0.2f, 0.2f); // Dark Gray color for the board
    glBegin(GL_QUADS);
    glVertex2f(7.93f, 12.0f); // Bottom-left corner (adjusted to make room for the border)
    glVertex2f(10.3f, 12.0f); // Bottom-right corner (adjusted for wider board)
    glVertex2f(10.3f, 12.80f); // Top-right corner
    glVertex2f(7.93f, 12.80f); // Top-left corner
    glEnd();

    // Add the left side border (vertical)
    glColor3f(0.6f, 0.2f, 0.2f); // Brick red color for the left border
    glBegin(GL_QUADS);
    glVertex2f(7.7f, 12.0f); // Bottom-left
    glVertex2f(7.93f, 12.0f); // Bottom-right of the border
    glVertex2f(7.93f, 12.80f); // Top-right of the border
    glVertex2f(7.7f, 12.80f); // Top-left of the border
    glEnd();

    // Add the right side border (vertical)
    glColor3f(0.6f, 0.2f, 0.2f); // Brick red color for the right border
    glBegin(GL_QUADS);
    glVertex2f(10.3f, 12.0f); // Bottom-left of the border
    glVertex2f(10.5f, 12.0f); // Bottom-right of the border
    glVertex2f(10.5f, 12.80f); // Top-right of the border
    glVertex2f(10.3f, 12.80f); // Top-left of the border
    glEnd();

    // Set the color for the station name (White)
    glColor3f(1.0f, 1.0f, 1.0f); // White color for the text

    // Position the text inside the board
    glRasterPos2f(8.0f, 12.2f); // Adjusted Y-position to be inside the board, keeping it centered

    // Draw the station name one character at a time
    const char* stationName = "Dhaka Railway Station";
    for (int i = 0; stationName[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, stationName[i]);
    }
}

///obj_8
void drawPlatform() {
    // Base of the platform (Concrete Light Gray)
    glColor3f(0.7f, 0.7f, 0.7f);
    glBegin(GL_QUADS);
    glVertex2f(2.0f, 2.0f);
    glVertex2f(2.0f, 4.0f);
    glVertex2f(16.0f, 4.0f);
    glVertex2f(16.0f, 2.0f);
    glEnd();

    // Elevated part of platform (Darker Gray)
    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_QUADS);
    glVertex2f(2.0f, 4.0f);
    glVertex2f(3.0f, 6.0f);
    glVertex2f(17.0f, 6.0f);
    glVertex2f(16.0f, 4.0f);
    glEnd();

    // Upper Main Platform (Beige Concrete)
    glColor3f(0.8f, 0.7f, 0.5f);
    glBegin(GL_QUADS);
    glVertex2f(3.0f, 6.0f);
    glVertex2f(3.0f, 12.0f);
    glVertex2f(17.0f, 12.0f);
    glVertex2f(17.0f, 6.0f);
    glEnd();

    // Side Border (Brick Red)
    glColor3f(0.6f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(16.0f, 2.0f);
    glVertex2f(16.0f, 4.0f);
    glVertex2f(17.0f, 6.0f);
    glVertex2f(17.0f, 4.0f);
    glEnd();

    // Additional Side Border (Brick Red)
    glBegin(GL_QUADS);
    glVertex2f(2.0f, 10.0f);
    glVertex2f(3.0f, 12.0f);
    glVertex2f(17.0f, 12.0f);
    glVertex2f(16.0f, 10.0f);
    glEnd();

    // Safety Line (Thin Yellow Strip on Platform Edge)
    glColor3f(1.0f, 1.0f, 0.0f);  // Bright yellow
    glLineWidth(3.0);  // Slightly thicker for visibility
    glBegin(GL_LINES);
    glVertex2f(3.0f, 6.1f);  // Adjusted Y-position to be slightly above platform
    glVertex2f(17.0f, 6.1f);
    glEnd();

    // Adding the branch for the bus stop on the left side of the platform
    glPushMatrix();
    glTranslatef(5.0f, 10.0f, 0.0f); // Positioning the left bus stop branch
    glScalef(8.0f, 8.0f, 1.0f);  // Scale the bus stop (x, y, z) - increase the factor to make it bigger
    StationSeatingArea(); // Call StationSeatingArea() function for the left side
    glPopMatrix();

    // Adding the branch for the bus stop on the right side of the platform
    glPushMatrix();
    glTranslatef(14.0f, 10.0f, 0.0f); // Positioning the right bus stop branch
    glScalef(8.0f, 8.0f, 1.0f);  // Scale the bus stop (x, y, z) - increase the factor to make it bigger
    StationSeatingArea(); // Call StationSeatingArea() function for the right side
    glPopMatrix();

    // Adding a realistic railway gate in the middle of the platform (Railway Station Gate)
    glPushMatrix();
    // Gate Frame (Steel Gray)
    glColor3f(0.3f, 0.3f, 0.3f); // Steel gray for the frame
    glBegin(GL_QUADS);
    glVertex2f(8.0f, 6.0f);  // Bottom-left
    glVertex2f(8.0f, 10.0f);   // Bottom-right
    glVertex2f(12.0f, 10.0f);    // Top-right
    glVertex2f(12.0f, 6.0f);   // Top-left
    glEnd();

    // Vertical Bars (Metal Bars of Gate)
    glColor3f(0.2f, 0.2f, 0.2f); // Darker steel gray for the bars
    float barSpacing = 0.2f; // Distance between the bars
    float barWidth = 0.1f; // Width of each bar
    for (float x = 8.0f; x < 12.0f; x += barWidth + barSpacing) { // Corrected spacing
        glBegin(GL_QUADS);
        glVertex2f(x, 6.0f); // Bottom-left
        glVertex2f(x + barWidth, 6.0f); // Bottom-right
        glVertex2f(x + barWidth, 10.0f);  // Top-right
        glVertex2f(x, 10.0f);   // Top-left
        glEnd();
    }

    glPopMatrix();

    // Draw the station name
    drawStationName();
}



///obj_9
void sun()
{
    glPushMatrix();
    glTranslatef(0.0f, -positions, 0.0f);  // Keep Y-position change for animation
    int i;

    // Set both x and y for the sun's position (shift to original moon place)
    GLfloat p1m1 = 6.0f;  // Set the same x-coordinate as the original moon position
    GLfloat q1m1 = 16.0f; // Adjusted y-coordinate
    GLfloat r1m1 = 2.5f;  // Adjusted horizontal radius
    GLfloat r2m1 = 2.5f;  // Adjusted vertical radius
    int tringle2m1 = 40;
    GLfloat tp2m1 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor4ub(251, 247, 208, 50);  // Low opacity
    glVertex2f(p1m1, q1m1);
    for (i = 0; i <= tringle2m1; i++)
    {
        glVertex2f(
            p1m1 + (r1m1 * cos(i * tp2m1 / tringle2m1)),
            q1m1 + (r2m1 * sin(i * tp2m1 / tringle2m1))
        );
    }
    glEnd();

    /// Intense circle-3
    GLfloat p1m2 = 6.0f;  // Same x-coordinate for intense circle
    GLfloat q1m2 = 16.0f;
    GLfloat r1m2 = 2.0f;
    GLfloat r2m2 = 2.0f;
    int tringle2m2 = 40;
    GLfloat tp2m2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(255, 201, 55);  // Intense yellow
    glVertex2f(p1m2, q1m2);
    for (i = 0; i <= tringle2m2; i++)
    {
        glVertex2f(
            p1m2 + (r1m2 * cos(i * tp2m2 / tringle2m2)),
            q1m2 + (r2m2 * sin(i * tp2m2 / tringle2m2))
        );
    }
    glEnd();

    glPopMatrix();
}
///obj_10
void moon()
{
    glPushMatrix();
    glTranslatef(0.0f, -positions / 4, 0.0f);  // Keep Y-position change for animation
    int i;

    // Set both x and y for the moon's position (shift to original moon place)
    GLfloat p1m1 = 6.0f;  // Same x-coordinate as original moon position
    GLfloat q1m1 = 16.0f; // Same y-coordinate
    GLfloat r1m1 = 2.5f;  // Same horizontal radius as sun
    GLfloat r2m1 = 2.5f;  // Same vertical radius as sun
    int tringle2m1 = 40;
    GLfloat tp2m1 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor4ub(251, 247, 208, 100);  // Low opacity
    glVertex2f(p1m1, q1m1);
    for (i = 0; i <= tringle2m1; i++)
    {
        glVertex2f(
            p1m1 + (r1m1 * cos(i * tp2m1 / tringle2m1)),
            q1m1 + (r2m1 * sin(i * tp2m1 / tringle2m1))
        );
    }
    glEnd();

    /// Intense circle-3
    GLfloat p1m2 = 6.0f;  // Same x-coordinate for moon
    GLfloat q1m2 = 16.0f; // Same y-coordinate
    GLfloat r1m2 = 2.0f;
    GLfloat r2m2 = 2.0f;
    int tringle2m2 = 40;
    GLfloat tp2m2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(249, 242, 183);  // Soft moon color
    glVertex2f(p1m2, q1m2);
    for (i = 0; i <= tringle2m2; i++)
    {
        glVertex2f(
            p1m2 + (r1m2 * cos(i * tp2m2 / tringle2m2)),
            q1m2 + (r2m2 * sin(i * tp2m2 / tringle2m2))
        );
    }
    glEnd();

    glPopMatrix();
}

///obj_11
void cloud()
{
    // Circle define
    int i;

    // Cloud 1 Left (Adjusted for orthographic projection 0, 24, 0, 20)
    GLfloat p1 = 10.0f;  // Adjusted x-coordinate
    GLfloat q1 = 17.0f;  // Increased y-coordinate to move cloud higher
    GLfloat r1 = 1.5f;   // Adjusted radius
    int tringle2 = 40;

    GLfloat p2 = 9.0f;   // Adjusted x-coordinate
    GLfloat q2 = 17.0f;  // Increased y-coordinate to move cloud higher
    GLfloat r2 = 2.0f;   // Adjusted radius
    int tringle3 = 40;

    GLfloat p3 = 8.0f;   // Adjusted x-coordinate
    GLfloat q3 = 17.0f;  // Increased y-coordinate to move cloud higher
    GLfloat r3 = 1.5f;   // Adjusted radius
    int tringle4 = 40;

    // CLOUD
    glPushMatrix();
    glTranslatef(positionc, 0.0f, 0.0f);

    // First Circle
    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(232, 232, 232);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++) {
        glVertex2f(
            p1 + (r1 * cos(i * 2.0f * PI / tringle2)),
            q1 + (r1 * sin(i * 2.0f * PI / tringle2))
        );
    }
    glEnd();

    // Second Circle
    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(232, 232, 232);
    glVertex2f(p2, q2);
    for (i = 0; i <= tringle3; i++) {
        glVertex2f(
            p2 + (r2 * cos(i * 2.0f * PI / tringle3)),
            q2 + (r2 * sin(i * 2.0f * PI / tringle3))
        );
    }
    glEnd();

    // Third Circle
    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(232, 232, 232);
    glVertex2f(p3, q3);
    for (i = 0; i <= tringle4; i++) {
        glVertex2f(
            p3 + (r3 * cos(i * 2.0f * PI / tringle4)),
            q3 + (r3 * sin(i * 2.0f * PI / tringle4))
        );
    }
    glEnd();

    glPopMatrix();
}



///obj_12

void bus()
{
    glPushMatrix();
    glTranslatef(busposition, 0.0f, 0.0f);
    glTranslatef(0, 15.50f, 0.0f);
    glScalef(8.8f,8.8f,1.0f);

    glBegin(GL_POLYGON); ///bus
    glColor3ub(255, 255, 0);
    glVertex2f(0.366667f, -0.567037f);
    glVertex2f(0.613583f, -0.567037f);
    glVertex2f(0.616667f, -0.565185f);
    glVertex2f(0.616667f, -0.415185f);
    glVertex2f(0.613583f, -0.40963f);
    glVertex2f(0.3875f, -0.40963f);
    glVertex2f(0.375f, -0.415185f);
    glVertex2f(0.366667f, -0.426296f);
    glVertex2f(0.366667f, -0.426296f);
    glVertex2f(0.3625f, -0.561481f);
    glEnd();


    glBegin(GL_POLYGON); ///bus windshield
    glColor3ub(75, 75, 75);
    glVertex2f(0.3625f, -0.448518f);
    glVertex2f(0.365583f, -0.448518f);
    glVertex2f(0.365583f, -0.531852f);
    glVertex2f(0.3625f, -0.531852f);
    glEnd();

    if(light)
    {
    glBegin(GL_POLYGON); ///bus light
    glColor4ub(255, 255, 255, 100);
    glVertex2f(0.365583f, -0.55f);
    glVertex2f(0.365583f, -0.531852f);
    glVertex2f(-0.1f, -0.55f);
    glVertex2f(0.2f, -0.6f);
    glEnd();
    }

    glBegin(GL_POLYGON); ///bus door
    glColor3ub(255, 0, 0);
    glVertex2f(0.366667f, -0.452222f);
    glVertex2f(0.390625f, -0.452222f);
    glVertex2f(0.390625f, -0.565185f);
    glVertex2f(0.366667f, -0.565185f);

    glEnd();

    glBegin(GL_POLYGON); ///bus door window
    glColor3ub(75, 75, 75);

    glVertex2f(0.36875f, -0.457778f);
    glVertex2f(0.388542f, -0.457778f);
    glVertex2f(0.388542f, -0.504074f);
    glVertex2f(0.36875f, -0.53f);
    glEnd();

    glLineWidth(2.5); ///bus door handle
    glBegin(GL_LINES);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(0.38125f, -0.548148f);
    glVertex2f(0.3875f, -0.548148f);
    glEnd();

    glBegin(GL_POLYGON); ///bus window
    glColor3ub(75, 75, 75);

    glVertex2f(0.392708f, -0.420741f);
    glVertex2f(0.6125f, -0.420741f);
    glVertex2f(0.6125f, -0.455926f);
    glVertex2f(0.598958f, -0.48f);
    glVertex2f(0.392708f, -0.48f);
    glEnd();

    glLineWidth(2.5); ///bus window separator
    glBegin(GL_LINES);
    glColor3ub(255, 255, 0);

    glVertex2f(0.436458f, -0.420741f);
    glVertex2f(0.436458f, -0.48f);
    glEnd();

    glLineWidth(2.5); ///bus window separator
    glBegin(GL_LINES);
    glColor3ub(255, 255, 0);

    glVertex2f(0.48125f, -0.420741f);
    glVertex2f(0.48125f, -0.48f);
    glEnd();

    glLineWidth(2.5); ///bus window separator
    glBegin(GL_LINES);
    glColor3ub(255, 255, 0);

    glVertex2f(0.525f, -0.420741f);
    glVertex2f(0.525f, -0.48f);
    glEnd();

    glLineWidth(2.5); ///bus window separator
    glBegin(GL_LINES);
    glColor3ub(255, 255, 0);

    glVertex2f(0.56875f, -0.420741f);
    glVertex2f(0.56875f, -0.48f);
    glEnd();


    glLineWidth(0.5); ///bus paint stripe

    glBegin(GL_LINES);
    glColor3ub(255, 0, 0);

    glVertex2f(0.391667f, -0.493504f);
    glVertex2f(0.396875f, -0.502763f);
    glEnd();

    glLineWidth(0.5); ///bus paint stripe

    glBegin(GL_LINES);
    glColor3ub(255, 0, 0);

    glVertex2f(0.391667f, -0.498704f);
    glVertex2f(0.396875f, -0.507963f);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(255, 0, 0);

    glVertex2f(0.396875f, -0.502763f);
    glVertex2f(0.615625f, -0.502763f);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(255, 0, 0);

    glVertex2f(0.396875f, -0.507963f);
    glVertex2f(0.615625f, -0.507963f);
    glEnd();

    glBegin(GL_POLYGON); ///bus carrier
    glColor3ub(62, 30, 121);

    glVertex2f(0.438542f, -0.515926f);
    glVertex2f(0.482292f, -0.515926f);
    glVertex2f(0.482292f, -0.565185f);
    glVertex2f(0.438542f, -0.565185f);
    glEnd();


    glLineWidth(2.5);
    glBegin(GL_LINES);/// bus carrier handle

    glColor3ub(255, 255, 255);

    glVertex2f(0.458333f, -0.557778f);
    glVertex2f(0.4625f, -0.557778f);
    glEnd();

    glBegin(GL_POLYGON); ///bus carrier door
    glColor3ub(62, 30, 121);

    glVertex2f(0.501042f, -0.483704f);
    glVertex2f(0.521875f, -0.483704f);
    glVertex2f(0.521875f, -0.565185f);
    glVertex2f(0.501042f, -0.565185f);

    glEnd();

    glLineWidth(2.5);
    glBegin(GL_LINES);/// bus carrier door handle

    glColor3ub(255, 255, 255);

    glVertex2f(0.513542f, -0.526296f);
    glVertex2f(0.517708f, -0.526296f);
    glEnd();


    glBegin(GL_POLYGON); ///bus air ventilation
    glColor3ub(0, 255, 0);
    glVertex2f(0.5875f, -0.513333f);
    glVertex2f(0.608333f, -0.513333f);
    glVertex2f(0.608333f, -0.541111f);
    glVertex2f(0.5875f, -0.541111f);
    glEnd();

    glLineWidth(0.5);
    glBegin(GL_LINES);/// bus air ventilation rows
    glColor3ub(0, 0, 0);
    glVertex2f(0.5875f, -0.517037f);
    glVertex2f(0.608333f, -0.517037f);
    glEnd();

    glBegin(GL_LINES);/// bus air ventilation rows
    glColor3ub(0, 0, 0);
    glVertex2f(0.5875f, -0.523037f);
    glVertex2f(0.608333f, -0.523037f);
    glEnd();

    glBegin(GL_LINES);/// bus air ventilation rows
    glColor3ub(0, 0, 0);
    glVertex2f(0.5875f, -0.528037f);
    glVertex2f(0.608333f, -0.528037f);
    glEnd();

    glBegin(GL_LINES);/// bus air ventilation rows
    glColor3ub(0, 0, 0);

    glVertex2f(0.5875f, -0.533037f);
    glVertex2f(0.608333f, -0.533037f);
    glEnd();

    glBegin(GL_LINES);/// bus air ventilation rows
    glColor3ub(0, 0, 0);

    glVertex2f(0.5875f, -0.539037f);
    glVertex2f(0.608333f, -0.539037f);
    glEnd();

    glLineWidth(4.5);
    glBegin(GL_LINES);/// bus rooftop
    glColor3ub(0, 0, 0);

    glVertex2f(0.426042f, -0.40963f);
    glVertex2f(0.476042f, -0.40963f);
    glEnd();

    glBegin(GL_LINES);/// bus rooftop
    glColor3ub(0, 0, 0);

    glVertex2f(0.540625f, -0.40963f);
    glVertex2f(0.592708f, -0.40963f);
    glEnd();

    glLineWidth(4.5);
    glBegin(GL_LINES);/// bus view mirror holder
    glColor3ub(0, 0, 0);

    glVertex2f(0.363542f, -0.433704f);
    glVertex2f(0.355208f, -0.433704f);
    glEnd();
    glBegin(GL_LINES);/// bus view mirror holder
    glColor3ub(0, 0, 0);

    glVertex2f(0.355208f, -0.433704f);
    glVertex2f(0.355208f, -0.452963f);
    glEnd();

    glLineWidth(7.0);
    glBegin(GL_LINES);/// bus view mirror
    glColor3ub(255, 0, 0);

    glVertex2f(0.355208f, -0.452963f);
    glVertex2f(0.355208f, -0.48f);
    glEnd();
    ///bus wheel
    int b;

    GLfloat buswheelXLp = 0.4125f; GLfloat buswheelXLq = -0.563333f;
    GLfloat  buswheelXLr = 0.015542f;
    int buswheelXLtri = 40;

    GLfloat  buswheelXLtp = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(0, 0, 0);

    glVertex2f(buswheelXLp, buswheelXLq);
    for (b = 0;b <= buswheelXLtri; b++)
    {
        glVertex2f(buswheelXLp + (buswheelXLr * cos(b * buswheelXLtp / buswheelXLtri)),
            buswheelXLq + (buswheelXLr * sin(b * buswheelXLtp / buswheelXLtri)));
    }
    glEnd();

    buswheelXLp = 0.4125f;  buswheelXLq = -0.563333f;   buswheelXLr = 0.007992f;
    buswheelXLtri = 40;

    buswheelXLtp = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(255, 255, 255);

    glVertex2f(buswheelXLp, buswheelXLq);
    for (b = 0;b <= buswheelXLtri; b++)
    {
        glVertex2f(buswheelXLp + (buswheelXLr * cos(b * buswheelXLtp / buswheelXLtri)),
            buswheelXLq + (buswheelXLr * sin(b * buswheelXLtp / buswheelXLtri)));
    }
    glEnd();

    buswheelXLp = 0.5625f;  buswheelXLq = -0.563333f;
    buswheelXLr = 0.015542f;
    buswheelXLtri = 40;

    buswheelXLtp = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(0, 0, 0);

    glVertex2f(buswheelXLp, buswheelXLq);
    for (b = 0;b <= buswheelXLtri; b++)
    {
        glVertex2f(buswheelXLp + (buswheelXLr * cos(b * buswheelXLtp / buswheelXLtri)),
            buswheelXLq + (buswheelXLr * sin(b * buswheelXLtp / buswheelXLtri)));
    }
    glEnd();

    buswheelXLp = 0.5625f;  buswheelXLq = -0.563333f;   buswheelXLr = 0.007992f;
    buswheelXLtri = 40;

    buswheelXLtp = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(255, 255, 255);

    glVertex2f(buswheelXLp, buswheelXLq);
    for (b = 0;b <= buswheelXLtri; b++)
    {
        glVertex2f(buswheelXLp + (buswheelXLr * cos(b * buswheelXLtp / buswheelXLtri)),
            buswheelXLq + (buswheelXLr * sin(b * buswheelXLtp / buswheelXLtri)));
    }
    glEnd();
    glPopMatrix();
}
///obj_13
void car()
{
    glPushMatrix();
    glTranslatef(carposition, 0.0f, 0.0f);
    glTranslatef(0, 15.0f, 0.0f);
    glScalef(8.8f,8.8f,1.0f);
    glBegin(GL_POLYGON); ///car body
    glColor3ub(52, 109, 203);

    glVertex2f(-0.0479167f, -0.642963f);
    glVertex2f(0.180208f, -0.642963f);
    glVertex2f(0.190625f, -0.628148f);
    glVertex2f(0.190625f, -0.611481f);
    glVertex2f(0.185417f, -0.60963f);
    glVertex2f(0.18125f, -0.55037f);
    glVertex2f(0.107292f, -0.537407f);
    glVertex2f(0.0729167f, -0.483704f);
    glVertex2f(0.0666667f, -0.478148f);
    glVertex2f(0.0270833f, -0.472593f);
    glVertex2f(-0.0229167f, -0.48f);
    glVertex2f(-0.059375f, -0.528148f);
    glVertex2f(-0.0854167f, -0.535556f);
    glVertex2f(-0.0895833f, -0.544815f);
    glVertex2f(-0.0854167f, -0.622593f);
    glVertex2f(-0.075f, -0.637407f);

    glEnd();
    glLineWidth(1.0);
    glBegin(GL_LINES);/// car body stripes

    glColor3ub(45, 45, 45);

    glVertex2f(-0.0875f, -0.541111f);
    glVertex2f(0.104167f, -0.55037f);

    glEnd();
    glBegin(GL_LINES);/// car body stripes

    glColor3ub(45, 45, 45);

    glVertex2f(0.104167f, -0.55037f);
    glVertex2f(0.180208f, -0.568889f);

    glEnd();
    glLineWidth(1.5);
    glBegin(GL_LINES);/// car body stripes

    glColor3ub(0, 0, 0);

    glVertex2f(0.103125f, -0.542963f);
    glVertex2f(0.179167f, -0.561481f);

    glEnd();

    glLineWidth(1.0);
    glBegin(GL_LINES);/// car body stripes

    glColor3ub(45, 45, 45);

    glVertex2f(-0.0885417f, -0.557778f);
    glVertex2f(0.171875f, -0.568889f);

    glEnd();


    glBegin(GL_POLYGON); ///car window z
    glColor3ub(0, 0, 0);

    glVertex2f(-0.00625f, -0.487407f);
    glVertex2f(0.0583333f, -0.487407f);
    glVertex2f(0.0666667f, -0.496667f);
    glVertex2f(0.0875f, -0.541111f);
    glVertex2f(-0.021875f, -0.535556f);
    glVertex2f(-0.009375f, -0.492963f);

    glEnd();

    glBegin(GL_POLYGON); ///car window x
    glColor3ub(0, 0, 0);

    glVertex2f(0.0730167f, -0.483704f);
    glVertex2f(0.071875f, -0.492963f);
    glVertex2f(0.0958333f, -0.541111f);
    glVertex2f(0.10725f, -0.537407f);

    glEnd();

    glBegin(GL_POLYGON); ///car window -x
    glColor3ub(0, 0, 0);

    glVertex2f(-0.021875f, -0.481852f);
    glVertex2f(-0.0218333f, -0.492963f);
    glVertex2f(-0.041625f, -0.526296f);
    glVertex2f(-0.05625f, -0.522593f);

    glEnd();

    glLineWidth(2.5);
    glBegin(GL_LINES);/// car back door upper

    glColor3ub(0, 0, 0);

    glVertex2f(-0.019875f, -0.529259f);
    glVertex2f(-0.019875f, -0.554074f);
    glEnd();
    glBegin(GL_LINES);/// car back door lower

    glColor3ub(0, 0, 0);

    glVertex2f(-0.019875f, -0.554074f);
    glVertex2f(-0.0125f, -0.563333f);
    glEnd();

    glBegin(GL_LINES);/// car back door lower

    glColor3ub(0, 0, 0);

    glVertex2f(-0.0125f, -0.563333f);
    glVertex2f(-0.00104167f, -0.611481f);
    glEnd();

    glBegin(GL_LINES);/// car back door lower

    glColor3ub(0, 0, 0);

    glVertex2f(-0.00104167f, -0.611481f);
    glVertex2f(0.0f, -0.62f);
    glEnd();
    glBegin(GL_LINES);/// car back door lower

    glColor3ub(0, 0, 0);

    glVertex2f(0.0f, -0.62f);
    glVertex2f(0.090625f, -0.62f);
    glEnd();

    glBegin(GL_LINES);/// car back door lower

    glColor3ub(0, 0, 0);

    glVertex2f(0.090625f, -0.62f);
    glVertex2f(0.0989583f, -0.598519f);
    glEnd();

    glBegin(GL_LINES);/// car front door

    glColor3ub(0, 0, 0);

    glVertex2f(0.0989583f, -0.598519f);
    glVertex2f(0.0989583f, -0.578148f);


    glEnd();

    glBegin(GL_LINES);/// car front door

    glColor3ub(0, 0, 0);

    glVertex2f(0.0989583f, -0.578148f);
    glVertex2f(0.0875f, -0.541111f);

    glEnd();

    glBegin(GL_LINES);/// car door divider

    glColor3ub(0, 0, 0);

    glVertex2f(0.0333333f, -0.537963f);
    glVertex2f(0.0301667f, -0.572593f);

    glEnd();

    glBegin(GL_LINES);/// car door divider

    glColor3ub(0, 0, 0);

    glVertex2f(0.0301667f, -0.572593f);
    glVertex2f(0.0353333f, -0.620963f);

    glEnd();

    glLineWidth(4.5);
    glBegin(GL_LINES);/// car window divider

    glColor3ub(52, 109, 203);

    glVertex2f(0.0332083f, -0.487407f);
    glVertex2f(0.0332083f, -0.540963f);

    glEnd();
    glLineWidth(2.5);
    glBegin(GL_LINES);/// car window divider

    glColor3ub(0, 0, 0);

    glVertex2f(-0.021875f, -0.537007f);
    glVertex2f(0.0864583f, -0.543163f);

    glEnd();



    glBegin(GL_POLYGON); ///car side mirror
    glColor3ub(255, 0, 0);

    glVertex2f(0.0708333f, -0.544815f);
    glVertex2f(0.0864583f, -0.542963f);
    glVertex2f(0.0802083f, -0.528148f);
    glVertex2f(0.0708333f, -0.531852f);


    glEnd();

    glBegin(GL_POLYGON); ///car front ventilator
    glColor3ub(0, 0, 0);

    glVertex2f(0.179167f, -0.561481f);
    glVertex2f(0.186333f, -0.554074f);
    glVertex2f(0.191542f, -0.611481f);
    glVertex2f(0.185417f, -0.611481f);

    glEnd();

    glBegin(GL_POLYGON); ///car headlight hole
    glColor3ub(0, 0, 0);
    glVertex2f(0.164667f, -0.570741f);
    glVertex2f(0.177167f, -0.570741f);
    glVertex2f(0.177167f, -0.598519f);
    glVertex2f(0.167792f, -0.598519f);
    glEnd();

    glBegin(GL_POLYGON); ///car headlight
    glColor3ub(255, 255, 255);
    glVertex2f(0.173958f, -0.570741f);
    glVertex2f(0.179167f, -0.570741f);
    glVertex2f(0.179167f, -0.598519f);
    glVertex2f(0.173958f, -0.598519f);
    glEnd();

    if(light)
    {
        glBegin(GL_POLYGON); ///car light
        glColor4ub(255, 255, 255, 100);
        glVertex3f(0.173958f, -0.570741f, 0.5f);
        glVertex3f(0.5f, -0.6f, 0.5f);
        glVertex3f(0.25f, -0.63f, 0.5f);
        glVertex3f(0.173958f, -0.598519f, 0.5f);
        glEnd();
    }

    glBegin(GL_POLYGON); ///car stoplight
    glColor3ub(255, 0, 0);
    glVertex2f(-0.0906417f, -0.55963f);
    glVertex2f(-0.0823083f, -0.55963f);
    glVertex2f(-0.0771f, -0.591111f);
    glVertex2f(-0.0885583f, -0.591111f);
    glEnd();

    glLineWidth(2.5);
    glBegin(GL_LINES); ///car exhaust
    glColor3ub(0, 0, 0);
    glVertex2f(0.191542f, -0.625593f);
    glVertex2f(-0.087375f, -0.625593f);
    glEnd();

    glLineWidth(1.5);
    glBegin(GL_LINES); ///strip below car exhaust
    glColor3ub(0, 0, 0);
    glVertex2f(-0.0697917f, -0.633704f);
    glVertex2f(-0.0510417f, -0.633704f);
    glEnd();

    glLineWidth(1.5);
    glBegin(GL_LINES); ///strip below car exhaust
    glColor3ub(0, 0, 0);
    glVertex2f(0.166833f, -0.633704f);
    glVertex2f(0.182458f, -0.633704f);
    glEnd();

    ///car wheel
    int c;
    int carwheelXLtri = 40;
    GLfloat carwheelXLp = -0.0230417f;
    GLfloat carwheelXLq = -0.641148f;
    GLfloat carwheelXLr = 0.0283583f;
    GLfloat carwheelXLtp = 1.0f * PI;

    glBegin(GL_TRIANGLE_FAN);///left wheel cover
    glColor3ub(31, 83, 88);


    glVertex2f(carwheelXLp, carwheelXLq);
    for (c = 0;c <= carwheelXLtri; c++)
    {
        glVertex2f(carwheelXLp + (carwheelXLr * cos(c * carwheelXLtp / carwheelXLtri)),
            carwheelXLq + (carwheelXLr * sin(c * carwheelXLtp / carwheelXLtri)));
    }
    glEnd();

    carwheelXLr = 0.02275f;


    carwheelXLtp = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);///left wheel tier
    glColor3ub(0, 0, 0);

    glVertex2f(carwheelXLp, carwheelXLq);
    for (c = 0;c <= carwheelXLtri; c++)
    {
        glVertex2f(carwheelXLp + (carwheelXLr * cos(c * carwheelXLtp / carwheelXLtri)),
            carwheelXLq + (carwheelXLr * sin(c * carwheelXLtp / carwheelXLtri)));
    }
    glEnd();

    carwheelXLr = 0.01235416f;
    glBegin(GL_TRIANGLE_FAN);///left wheel
    glColor3ub(255, 255, 255);

    glVertex2f(carwheelXLp, carwheelXLq);
    for (c = 0;c <= carwheelXLtri; c++)
    {
        glVertex2f(carwheelXLp + (carwheelXLr * cos(c * carwheelXLtp / carwheelXLtri)),
            carwheelXLq + (carwheelXLr * sin(c * carwheelXLtp / carwheelXLtri)));
    }
    glEnd();

    carwheelXLr = 0.00625f;


        ///car right wheel

    carwheelXLp = -0.0230417f + 0.1635003f;
    carwheelXLq = -0.641148f;
    carwheelXLr = 0.0283583f;
    carwheelXLtp = 1.0f * PI;

    glBegin(GL_TRIANGLE_FAN);///right wheel cover
    glColor3ub(31, 83, 88);


    glVertex2f(carwheelXLp, carwheelXLq);
    for (c = 0;c <= carwheelXLtri; c++)
    {
        glVertex2f(carwheelXLp + (carwheelXLr * cos(c * carwheelXLtp / carwheelXLtri)),
            carwheelXLq + (carwheelXLr * sin(c * carwheelXLtp / carwheelXLtri)));
    }
    glEnd();

    carwheelXLr = 0.02275f;


    carwheelXLtp = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);///right wheel tier
    glColor3ub(0, 0, 0);

    glVertex2f(carwheelXLp, carwheelXLq);
    for (c = 0;c <= carwheelXLtri; c++)
    {
        glVertex2f(carwheelXLp + (carwheelXLr * cos(c * carwheelXLtp / carwheelXLtri)),
            carwheelXLq + (carwheelXLr * sin(c * carwheelXLtp / carwheelXLtri)));
    }
    glEnd();

    carwheelXLr = 0.01235416f;
    glBegin(GL_TRIANGLE_FAN);///right wheel
    glColor3ub(255, 255, 255);

    glVertex2f(carwheelXLp, carwheelXLq);
    for (c = 0;c <= carwheelXLtri; c++)
    {
        glVertex2f(carwheelXLp + (carwheelXLr * cos(c * carwheelXLtp / carwheelXLtri)),
            carwheelXLq + (carwheelXLr * sin(c * carwheelXLtp / carwheelXLtri)));
    }
    glEnd();

    int smokeXLtri = 40;
    GLfloat smokeXLp =-0.094875f;
    GLfloat smokeXLq = -0.627778f;
    GLfloat smokeXLr = 0.0143583f;
    GLfloat smokeXLtp = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);///car smoke
        glColor4ub(200, 200, 200, 200);



    glVertex2f(smokeXLp, smokeXLq);
    for (c = 0;c <= smokeXLtri; c++)
    {
        glVertex2f(smokeXLp + (smokeXLr * cos(c * smokeXLtp / smokeXLtri)),
            smokeXLq + (smokeXLr * sin(c * smokeXLtp / smokeXLtri)));
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);///car smoke2
       glColor4ub(200, 200, 200, 150);
     smokeXLp =-0.119875f;
    smokeXLq = -0.627778f;
    smokeXLr = 0.0223583f;
    smokeXLtp = 2.0f * PI;

    glVertex2f(smokeXLp, smokeXLq);
    for (c = 0;c <= smokeXLtri; c++)
    {
        glVertex2f(smokeXLp + (smokeXLr * cos(c * smokeXLtp / smokeXLtri)),
            smokeXLq + (smokeXLr * sin(c * smokeXLtp / smokeXLtri)));
    }
    glEnd();

    glPushMatrix();
    glTranslatef(carSmokeposition, 0.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);///car smoke2
       glColor4ub(200, 200, 200, 100);
     smokeXLp =-0.139875f;
    smokeXLq = -0.627778f;
    smokeXLr = 0.0223583f;
    smokeXLtp = 2.0f * PI;


    glVertex2f(smokeXLp, smokeXLq);
    for (c = 0;c <= smokeXLtri; c++)
    {
        glVertex2f(smokeXLp + (smokeXLr * cos(c * smokeXLtp / smokeXLtri)),
            smokeXLq + (smokeXLr * sin(c * smokeXLtp / smokeXLtri)));
    }
    glEnd();
    glPopMatrix();


    carwheelXLr = 0.00625f;
    glPopMatrix();
}
///onj_14
void MetroTrain()
{
    GLfloat p1, q1, r1, tp2 =2.0f * PI; int tringle2;
    int i;
    glPushMatrix();

    glTranslatef(position, 15.0f, 0.0f);
    //glTranslatef(0, 15.0f, 0.0f);
    glScalef(8.8f,8.8f,1.0f);
    p1 = -0.88f;  q1 = 0.149f;  r1 = 0.101f; ////Left SIDE door goal blue ta
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(0, 255, 127);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();


    p1 = 0.495f; q1 = 0.149f; r1 = 0.101f; ////RIGHT SIDE door goal blue ta
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(0, 255, 127);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();



    glBegin(GL_QUADS);
    glColor3ub(0, 0, 0); // left side first bogir er sathe 2nd bogir picher black connection
    glVertex2f(-0.85f, 0.06f);
    glVertex2f(-0.85f, 0.24f);
    glVertex2f(-0.6f, 0.24f);
    glVertex2f(-0.6f, 0.06f);
    glEnd();
    glBegin(GL_QUADS);
    glColor3ub(0, 255, 127); // left sider er 1st train bogi jekhane theke calabe
    glVertex2f(-0.87f, 0.05f);
    glVertex2f(-0.87f, 0.25f);
    glVertex2f(-0.7f, 0.25f);
    glVertex2f(-0.7f, 0.05f);
    glEnd();


    glBegin(GL_QUADS);
    glColor3ub(255, 255, 0); // left sider er 1st train bogi r janala
    if(!light){glColor3ub(255,239,213);}
    glVertex2f(-0.78f, 0.13f);
    glVertex2f(-0.78f, 0.22f);
    glVertex2f(-0.72f, 0.22f);
    glVertex2f(-0.72f, 0.13);
    glEnd();

    p1 = -0.765f; q1 = 0.15f; r1 = 0.015f; ////first bogir man 1
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();

    p1 = -0.735f; q1 = 0.15f; r1 = 0.015f; ////first bogir man 2
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();



    glBegin(GL_QUADS);
    glColor3ub(1, 1, 1); // left sider er 1st train bogi r dorja
    glVertex2f(-0.80f, 0.05f);
    glVertex2f(-0.80f, 0.18f);
    glVertex2f(-0.85f, 0.18f);
    glVertex2f(-0.85f, 0.05f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(1, 1, 1); // calok er cabin left er ta
    glVertex2f(-0.87f, 0.05f);
    glVertex2f(-0.93f, 0.11f);
    glVertex2f(-0.93f, 0.18f);
    glVertex2f(-0.87f, 0.25f);
    glEnd();


    glBegin(GL_QUADS);
    glColor3ub(0, 0, 0); // 2nd bogir er sathe 3rd bogir picher black connection
    glVertex2f(-0.67f, 0.06f);
    glVertex2f(-0.67f, 0.24f);
    glVertex2f(-0.35f, 0.24f);
    glVertex2f(-0.35f, 0.06f);
    glEnd();


    glBegin(GL_QUADS);
    glColor3ub(0, 255, 127); //  2nd bogi screen er left side er
    glVertex2f(-0.69f, 0.05f);
    glVertex2f(-0.69f, 0.25f);
    glVertex2f(-0.45f, 0.25f);
    glVertex2f(-0.45f, 0.05f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(255, 255, 0); // left sider er 2nd train bogi r left janala
    if(!light){glColor3ub(255,239,213);}
    glVertex2f(-0.68f, 0.13f);
    glVertex2f(-0.68f, 0.22f);
    glVertex2f(-0.62f, 0.22f);
    glVertex2f(-0.62f, 0.13);
    glEnd();

    p1 = -0.665f; q1 = 0.15f; r1 = 0.015f; ////2nd  bogir left janala 1st man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();


    p1 = -0.635f; q1 = 0.15f; r1 = 0.015f; ////2nd  bogir left janala 2nd man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();



    glBegin(GL_QUADS);
    glColor3ub(255, 255, 0); // left sider er 2nd train bogi r right janala
    if(!light){glColor3ub(255,239,213);}
    glVertex2f(-0.52f, 0.13f);
    glVertex2f(-0.52f, 0.22f);
    glVertex2f(-0.46f, 0.22f);
    glVertex2f(-0.46f, 0.13);
    glEnd();


    p1 = -0.506f; q1 = 0.15f; r1 = 0.015f; ////2nd  bogir right janala 1st man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();


    p1 = -0.476f; q1 = 0.15f; r1 = 0.015f; ////2nd  bogir righ janala 2nd man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();


    glBegin(GL_QUADS);
    glColor3ub(1, 1, 1); // left sider er 2nd train bogi r dorja
    glVertex2f(-0.54f, 0.05f);
    glVertex2f(-0.54f, 0.18f);
    glVertex2f(-0.60f, 0.18f);
    glVertex2f(-0.60f, 0.05f);
    glEnd();


    glBegin(GL_QUADS);
    glColor3ub(0, 0, 0); // 3rd  bogir er sathe 4th bogir picher black connection
    glVertex2f(-0.42f, 0.06f);
    glVertex2f(-0.42f, 0.24f);
    glVertex2f(-0.1f, 0.24f);
    glVertex2f(-0.1f, 0.06f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(0, 255, 127); // 3rd bogi screen er left side er
    glVertex2f(-0.44f, 0.05f);
    glVertex2f(-0.44f, 0.25f);
    glVertex2f(-0.2f, 0.25f);
    glVertex2f(-0.2f, 0.05f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(255, 255, 0); // left sider er 3rd train bogi r left janala
    if(!light){glColor3ub(255,239,213);}
    glVertex2f(-0.43f, 0.13f);
    glVertex2f(-0.43f, 0.22f);
    glVertex2f(-0.37f, 0.22f);
    glVertex2f(-0.37f, 0.13);
    glEnd();


    p1 = -0.416f; q1 = 0.15f; r1 = 0.015f; ////3rd  bogir left janala 1st man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();


    p1 = -0.385f; q1 = 0.15f; r1 = 0.015f; ////3rd  bogir left janala 2nd man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();


    glBegin(GL_QUADS);
    glColor3ub(1, 1, 1); // left sider er 3rd train bogi r dorja
    glVertex2f(-0.35f, 0.05f);
    glVertex2f(-0.35f, 0.18f);
    glVertex2f(-0.29f, 0.18f);
    glVertex2f(-0.29f, 0.05f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(255, 255, 0); // left sider er 3rd train bogi r right janala
    if(!light){glColor3ub(255,239,213);}
    glVertex2f(-0.27f, 0.13f);
    glVertex2f(-0.27f, 0.22f);
    glVertex2f(-0.21f, 0.22f);
    glVertex2f(-0.21f, 0.13);
    glEnd();

    p1 = -0.255f; q1 = 0.15f; r1 = 0.015f; ////3rd  bogir right janala 1st man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();


    p1 = -0.227f; q1 = 0.15f; r1 = 0.015f; ////3rd  bogir right janala 2nd man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(0, 0, 0); // 4th bogir er sathe 5th bogir picher black connection
    glVertex2f(-0.17f, 0.06f);
    glVertex2f(-0.17f, 0.24f);
    glVertex2f(0.03f, 0.24f);
    glVertex2f(0.03f, 0.06f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(0, 255, 127); // 4th bogi screen er left side er
    glVertex2f(-0.19f, 0.05f);
    glVertex2f(-0.19f, 0.25f);
    glVertex2f(0.05f, 0.25f);
    glVertex2f(0.05f, 0.05f);
    glEnd();


    glBegin(GL_QUADS);
    glColor3ub(255, 255, 0); // left sider er 4th train bogi r left janala
    if(!light){glColor3ub(255,239,213);}
    glVertex2f(-0.18f, 0.13f);
    glVertex2f(-0.18f, 0.22f);
    glVertex2f(-0.12f, 0.22f);
    glVertex2f(-0.12f, 0.13);
    glEnd();



    p1 = -0.165; q1 = 0.15f; r1 = 0.015f; ////4th  bogir left janala 1st man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();


    p1 = -0.135f; q1 = 0.15f; r1 = 0.015f; ////4th  bogir left janala 2nd man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(1, 1, 1); // left sider er 4th train bogi r dorja
    glVertex2f(-0.10f, 0.05f);
    glVertex2f(-0.10f, 0.18f);
    glVertex2f(-0.04, 0.18f);
    glVertex2f(-0.04f, 0.05f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(255, 255, 0); // left sider er 4th train bogi r right janala
    if(!light){glColor3ub(255,239,213);}
    glVertex2f(0.04f, 0.13f);
    glVertex2f(0.04f, 0.22f);
    glVertex2f(-0.02f, 0.22f);
    glVertex2f(-0.02f, 0.13);
    glEnd();


    p1 = 0.025; q1 = 0.15f; r1 = 0.015f; ////4th  bogir right janala 1st man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();


    p1 = -0.005f; q1 = 0.15f; r1 = 0.015f; ////4th  bogir right janala 2nd man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();


    glBegin(GL_QUADS);
    glColor3ub(0, 0, 0); // 5th bogir er sathe right last bogir picher black connection
    glVertex2f(0.05f, 0.06f);
    glVertex2f(0.05f, 0.24f);
    glVertex2f(0.33f, 0.24f);
    glVertex2f(0.33f, 0.06f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(0, 255, 127); // 5th bogi screen er left side er
    glVertex2f(0.06f, 0.05f);
    glVertex2f(0.06f, 0.25f);
    glVertex2f(0.30f, 0.25f);
    glVertex2f(0.30f, 0.05f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(255, 255, 0); // left sider er 5th train bogi r left janala
    if(!light){glColor3ub(255,239,213);}
    glVertex2f(0.07f, 0.13f);
    glVertex2f(0.07f, 0.22f);
    glVertex2f(0.13f, 0.22f);
    glVertex2f(0.13f, 0.13);
    glEnd();

    p1 = 0.083; q1 = 0.15f; r1 = 0.015f; ////5th  bogir left janala 1st man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();

    p1 = 0.117f; q1 = 0.15f; r1 = 0.015f; ////5th  bogir left janala 2nd man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(1, 1, 1); // left sider er 5th train bogi r dorja
    glVertex2f(0.15f, 0.05f);
    glVertex2f(0.15f, 0.18f);
    glVertex2f(0.21, 0.18f);
    glVertex2f(0.21f, 0.05f);
    glEnd();
    glBegin(GL_QUADS);
    glColor3ub(255, 255, 0); // left sider er 5th train bogi r right janala
    if(!light){glColor3ub(255,239,213);}
    glVertex2f(0.23f, 0.13f);
    glVertex2f(0.23f, 0.22f);
    glVertex2f(0.29f, 0.22f);
    glVertex2f(0.29f, 0.13);
    glEnd();

    p1 = 0.245; q1 = 0.15f; r1 = 0.015f; ////5th  bogir right janala 1st man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();

    p1 = 0.275; q1 = 0.15f; r1 = 0.015f; ////5th  bogir right janala 2nd man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(0, 255, 127); // right side er last bogi
    glVertex2f(0.31f, 0.05f);
    glVertex2f(0.31f, 0.25f);
    glVertex2f(0.49f, 0.25f);
    glVertex2f(0.49f, 0.05f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(255, 255, 0); // left sider er last train bogi r  janala
    if(!light){glColor3ub(255,239,213);}
    glVertex2f(0.32f, 0.13f);
    glVertex2f(0.32f, 0.22f);
    glVertex2f(0.38f, 0.22f);
    glVertex2f(0.38f, 0.13);
    glEnd();

    p1 = 0.335; q1 = 0.15f; r1 = 0.015f; ////last bogir right janala 1st man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();

    p1 = 0.365; q1 = 0.15f; r1 = 0.015f; ////last bogir right janala 2nd man
    tringle2 = 40;
    tp2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(1, 1, 1);
    glVertex2f(p1, q1);
    for (i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(1, 1, 1); // righ sider er last train bogi r dorja
    glVertex2f(0.41f, 0.05f);
    glVertex2f(0.41, 0.18f);
    glVertex2f(0.47, 0.18f);
    glVertex2f(0.47f, 0.05f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(1, 1, 1); // calok er cabin left er ta
    glVertex2f(0.49f, 0.05f);
    glVertex2f(0.54f, 0.11f);
    glVertex2f(0.54f, 0.18f);
    glVertex2f(0.49f, 0.25f);
    glEnd();

    glPopMatrix();
}
///obj_15
void car2()
{
    glPushMatrix();
    glTranslatef(carposition2, 0.0f, 0.0f);
    glTranslatef(0, 15.0f, 0.0f);
    glScalef(8.8f,8.8f,1.0f);

    ///car
    glBegin(GL_POLYGON); ///car body
    glColor3ub(181, 230, 29);

    glVertex2f(-0.0479167f, -0.642963f);
    glVertex2f(0.180208f, -0.642963f);
    glVertex2f(0.190625f, -0.628148f);
    glVertex2f(0.190625f, -0.611481f);
    glVertex2f(0.185417f, -0.60963f);
    glVertex2f(0.18125f, -0.55037f);
    glVertex2f(0.107292f, -0.537407f);
    glVertex2f(0.0729167f, -0.483704f);
    glVertex2f(0.0666667f, -0.478148f);
    glVertex2f(0.0270833f, -0.472593f);
    glVertex2f(-0.0229167f, -0.48f);
    glVertex2f(-0.059375f, -0.528148f);
    glVertex2f(-0.0854167f, -0.535556f);
    glVertex2f(-0.0895833f, -0.544815f);
    glVertex2f(-0.0854167f, -0.622593f);
    glVertex2f(-0.075f, -0.637407f);

    glEnd();
    glLineWidth(1.0);
    glBegin(GL_LINES);/// car body stripes

    glColor3ub(45, 45, 45);

    glVertex2f(-0.0875f, -0.541111f);
    glVertex2f(0.104167f, -0.55037f);

    glEnd();
    glBegin(GL_LINES);/// car body stripes

    glColor3ub(45, 45, 45);

    glVertex2f(0.104167f, -0.55037f);
    glVertex2f(0.180208f, -0.568889f);

    glEnd();
    glLineWidth(1.5);
    glBegin(GL_LINES);/// car body stripes

    glColor3ub(0, 0, 0);

    glVertex2f(0.103125f, -0.542963f);
    glVertex2f(0.179167f, -0.561481f);

    glEnd();

    glLineWidth(1.0);
    glBegin(GL_LINES);/// car body stripes

    glColor3ub(45, 45, 45);

    glVertex2f(-0.0885417f, -0.557778f);
    glVertex2f(0.171875f, -0.568889f);

    glEnd();


    glBegin(GL_POLYGON); ///car window z
    glColor3ub(0, 0, 0);

    glVertex2f(-0.00625f, -0.487407f);
    glVertex2f(0.0583333f, -0.487407f);
    glVertex2f(0.0666667f, -0.496667f);
    glVertex2f(0.0875f, -0.541111f);
    glVertex2f(-0.021875f, -0.535556f);
    glVertex2f(-0.009375f, -0.492963f);

    glEnd();

    glBegin(GL_POLYGON); ///car window x
    glColor3ub(0, 0, 0);

    glVertex2f(0.0730167f, -0.483704f);
    glVertex2f(0.071875f, -0.492963f);
    glVertex2f(0.0958333f, -0.541111f);
    glVertex2f(0.10725f, -0.537407f);

    glEnd();

    glBegin(GL_POLYGON); ///car window -x
    glColor3ub(0, 0, 0);

    glVertex2f(-0.021875f, -0.481852f);
    glVertex2f(-0.0218333f, -0.492963f);
    glVertex2f(-0.041625f, -0.526296f);
    glVertex2f(-0.05625f, -0.522593f);

    glEnd();

    glLineWidth(2.5);
    glBegin(GL_LINES);/// car back door upper

    glColor3ub(0, 0, 0);

    glVertex2f(-0.019875f, -0.529259f);
    glVertex2f(-0.019875f, -0.554074f);
    glEnd();
    glBegin(GL_LINES);/// car back door lower

    glColor3ub(0, 0, 0);

    glVertex2f(-0.019875f, -0.554074f);
    glVertex2f(-0.0125f, -0.563333f);
    glEnd();

    glBegin(GL_LINES);/// car back door lower

    glColor3ub(0, 0, 0);

    glVertex2f(-0.0125f, -0.563333f);
    glVertex2f(-0.00104167f, -0.611481f);
    glEnd();

    glBegin(GL_LINES);/// car back door lower

    glColor3ub(0, 0, 0);

    glVertex2f(-0.00104167f, -0.611481f);
    glVertex2f(0.0f, -0.62f);
    glEnd();
    glBegin(GL_LINES);/// car back door lower

    glColor3ub(0, 0, 0);

    glVertex2f(0.0f, -0.62f);
    glVertex2f(0.090625f, -0.62f);
    glEnd();

    glBegin(GL_LINES);/// car back door lower

    glColor3ub(0, 0, 0);

    glVertex2f(0.090625f, -0.62f);
    glVertex2f(0.0989583f, -0.598519f);
    glEnd();

    glBegin(GL_LINES);/// car front door

    glColor3ub(0, 0, 0);

    glVertex2f(0.0989583f, -0.598519f);
    glVertex2f(0.0989583f, -0.578148f);


    glEnd();

    glBegin(GL_LINES);/// car front door

    glColor3ub(0, 0, 0);

    glVertex2f(0.0989583f, -0.578148f);
    glVertex2f(0.0875f, -0.541111f);

    glEnd();

    glBegin(GL_LINES);/// car door divider

    glColor3ub(0, 0, 0);

    glVertex2f(0.0333333f, -0.537963f);
    glVertex2f(0.0301667f, -0.572593f);

    glEnd();

    glBegin(GL_LINES);/// car door divider

    glColor3ub(0, 0, 0);

    glVertex2f(0.0301667f, -0.572593f);
    glVertex2f(0.0353333f, -0.620963f);

    glEnd();

    glLineWidth(4.5);
    glBegin(GL_LINES);/// car window divider

    glColor3ub(181, 230, 29);

    glVertex2f(0.0332083f, -0.487407f);
    glVertex2f(0.0332083f, -0.540963f);

    glEnd();
    glLineWidth(2.5);
    glBegin(GL_LINES);/// car window divider

    glColor3ub(0, 0, 0);

    glVertex2f(-0.021875f, -0.537007f);
    glVertex2f(0.0864583f, -0.543163f);

    glEnd();



    glBegin(GL_POLYGON); ///car side mirror
    glColor3ub(255, 0, 0);

    glVertex2f(0.0708333f, -0.544815f);
    glVertex2f(0.0864583f, -0.542963f);
    glVertex2f(0.0802083f, -0.528148f);
    glVertex2f(0.0708333f, -0.531852f);


    glEnd();

    glBegin(GL_POLYGON); ///car front ventilator
    glColor3ub(0, 0, 0);

    glVertex2f(0.179167f, -0.561481f);
    glVertex2f(0.186333f, -0.554074f);
    glVertex2f(0.191542f, -0.611481f);
    glVertex2f(0.185417f, -0.611481f);

    glEnd();

    glBegin(GL_POLYGON); ///car headlight hole
    glColor3ub(0, 0, 0);
    glVertex2f(0.164667f, -0.570741f);
    glVertex2f(0.177167f, -0.570741f);
    glVertex2f(0.177167f, -0.598519f);
    glVertex2f(0.167792f, -0.598519f);
    glEnd();

    glBegin(GL_POLYGON); ///car headlight
    glColor3ub(255, 255, 255);
    glVertex2f(0.173958f, -0.570741f);
    glVertex2f(0.179167f, -0.570741f);
    glVertex2f(0.179167f, -0.598519f);
    glVertex2f(0.173958f, -0.598519f);
    glEnd();

    if(light)
    {
        glBegin(GL_POLYGON); ///car light
        glColor4ub(255, 255, 255, 100);
        glVertex3f(0.173958f, -0.570741f, 0.5f);
        glVertex3f(0.5f, -0.6f, 0.5f);
        glVertex3f(0.25f, -0.63f, 0.5f);
        glVertex3f(0.173958f, -0.598519f, 0.5f);
        glEnd();
    }


    glBegin(GL_POLYGON); ///car stoplight
    glColor3ub(255, 0, 0);
    glVertex2f(-0.0906417f, -0.55963f);
    glVertex2f(-0.0823083f, -0.55963f);
    glVertex2f(-0.0771f, -0.591111f);
    glVertex2f(-0.0885583f, -0.591111f);
    glEnd();


    glLineWidth(2.5);
    glBegin(GL_LINES); ///car exhaust
    glColor3ub(0, 0, 0);
    glVertex2f(0.191542f, -0.625593f);
    glVertex2f(-0.087375f, -0.625593f);
    glEnd();

    glLineWidth(1.5);
    glBegin(GL_LINES); ///strip below car exhaust
    glColor3ub(0, 0, 0);
    glVertex2f(-0.0697917f, -0.633704f);
    glVertex2f(-0.0510417f, -0.633704f);
    glEnd();

    glLineWidth(1.5);
    glBegin(GL_LINES); ///strip below car exhaust
    glColor3ub(0, 0, 0);
    glVertex2f(0.166833f, -0.633704f);
    glVertex2f(0.182458f, -0.633704f);
    glEnd();

    ///car wheel
     int c;
     GLfloat carwheelXLtri = 40;
     GLfloat carwheelXLp = -0.0230417f;
     GLfloat carwheelXLq = -0.641148f;
     GLfloat carwheelXLr = 0.0283583f;
     GLfloat carwheelXLtp = 1.0f * PI;

    glBegin(GL_TRIANGLE_FAN);///left wheel cover
    glColor3ub(31, 83, 88);


    glVertex2f(carwheelXLp, carwheelXLq);
    for (c = 0;c <= carwheelXLtri; c++)
    {
        glVertex2f(carwheelXLp + (carwheelXLr * cos(c * carwheelXLtp / carwheelXLtri)),
            carwheelXLq + (carwheelXLr * sin(c * carwheelXLtp / carwheelXLtri)));
    }
    glEnd();

    carwheelXLr = 0.02275f;


    carwheelXLtp = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);///left wheel tier
    glColor3ub(0, 0, 0);

    glVertex2f(carwheelXLp, carwheelXLq);
    for (c = 0;c <= carwheelXLtri; c++)
    {
        glVertex2f(carwheelXLp + (carwheelXLr * cos(c * carwheelXLtp / carwheelXLtri)),
            carwheelXLq + (carwheelXLr * sin(c * carwheelXLtp / carwheelXLtri)));
    }
    glEnd();

    carwheelXLr = 0.01235416f;
    glBegin(GL_TRIANGLE_FAN);///left wheel
    glColor3ub(255, 255, 255);

    glVertex2f(carwheelXLp, carwheelXLq);
    for (c = 0;c <= carwheelXLtri; c++)
    {
        glVertex2f(carwheelXLp + (carwheelXLr * cos(c * carwheelXLtp / carwheelXLtri)),
            carwheelXLq + (carwheelXLr * sin(c * carwheelXLtp / carwheelXLtri)));
    }
    glEnd();

    carwheelXLr = 0.00625f;


        ///car right wheel

    carwheelXLp = -0.0230417f + 0.1635003f;
    carwheelXLq = -0.641148f;
    carwheelXLr = 0.0283583f;
    carwheelXLtp = 1.0f * PI;

    glBegin(GL_TRIANGLE_FAN);///right wheel cover
    glColor3ub(31, 83, 88);


    glVertex2f(carwheelXLp, carwheelXLq);
    for (c = 0;c <= carwheelXLtri; c++)
    {
        glVertex2f(carwheelXLp + (carwheelXLr * cos(c * carwheelXLtp / carwheelXLtri)),
            carwheelXLq + (carwheelXLr * sin(c * carwheelXLtp / carwheelXLtri)));
    }
    glEnd();

    carwheelXLr = 0.02275f;


    carwheelXLtp = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);///right wheel tier
    glColor3ub(0, 0, 0);

    glVertex2f(carwheelXLp, carwheelXLq);
    for (c = 0;c <= carwheelXLtri; c++)
    {
        glVertex2f(carwheelXLp + (carwheelXLr * cos(c * carwheelXLtp / carwheelXLtri)),
            carwheelXLq + (carwheelXLr * sin(c * carwheelXLtp / carwheelXLtri)));
    }
    glEnd();

    carwheelXLr = 0.01235416f;
    glBegin(GL_TRIANGLE_FAN);///right wheel
    glColor3ub(255, 255, 255);

    glVertex2f(carwheelXLp, carwheelXLq);
    for (c = 0;c <= carwheelXLtri; c++)
    {
        glVertex2f(carwheelXLp + (carwheelXLr * cos(c * carwheelXLtp / carwheelXLtri)),
            carwheelXLq + (carwheelXLr * sin(c * carwheelXLtp / carwheelXLtri)));
    }
    glEnd();

     int smokeXLtri = 40;
     GLfloat smokeXLp =-0.094875f;
     GLfloat smokeXLq = -0.627778f;
     GLfloat smokeXLr = 0.0143583f;
     GLfloat smokeXLtp = 2.0f * PI;



    glBegin(GL_TRIANGLE_FAN);///car smoke
        glColor4ub(200, 200, 200, 200);



    glVertex2f(smokeXLp, smokeXLq);
    for (c = 0;c <= smokeXLtri; c++)
    {
        glVertex2f(smokeXLp + (smokeXLr * cos(c * smokeXLtp / smokeXLtri)),
            smokeXLq + (smokeXLr * sin(c * smokeXLtp / smokeXLtri)));
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);///car smoke2
       glColor4ub(200, 200, 200, 150);
     smokeXLp =-0.119875f;
    smokeXLq = -0.627778f;
    smokeXLr = 0.0223583f;
    smokeXLtp = 2.0f * PI;

    glVertex2f(smokeXLp, smokeXLq);
    for (c = 0;c <= smokeXLtri; c++)
    {
        glVertex2f(smokeXLp + (smokeXLr * cos(c * smokeXLtp / smokeXLtri)),
            smokeXLq + (smokeXLr * sin(c * smokeXLtp / smokeXLtri)));
    }
    glEnd();

    glPushMatrix();
    glTranslatef(carSmokeposition, 0.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);///car smoke2
       glColor4ub(200, 200, 200, 100);
     smokeXLp =-0.139875f;
    smokeXLq = -0.627778f;
    smokeXLr = 0.0223583f;
    smokeXLtp = 2.0f * PI;


    glVertex2f(smokeXLp, smokeXLq);
    for (c = 0;c <= smokeXLtri; c++)
    {
        glVertex2f(smokeXLp + (smokeXLr * cos(c * smokeXLtp / smokeXLtri)),
            smokeXLq + (smokeXLr * sin(c * smokeXLtp / smokeXLtri)));
    }
    glEnd();
    glPopMatrix();



    glPopMatrix();
}
///obj_16
void bakery()
{
     glPushMatrix();
    glTranslatef(9.0f, 15.9f, 0.0f);
    glScalef(8.8f, 8.8f, 1.0f);


    glBegin(GL_POLYGON); ///bakery floor roof
    glColor3ub(255, 226, 160);
    glVertex2f(-0.89375f,-0.244444f);
    glVertex2f(-0.708333f,-0.244444f);
    glVertex2f(-0.708333f,-0.259259f);
    glVertex2f(-0.89375f,-0.259259f);
    glEnd();
    glBegin(GL_POLYGON); ///bakery floor roof
    glColor3ub(255, 211, 108);
    glVertex2f(-0.89375f,-0.259259f);
    glVertex2f(-0.708333f,-0.259259f);
    glVertex2f(-0.716667f,-0.268519f);
    glVertex2f(-0.882292f,-0.268519f);
    glEnd();

    glBegin(GL_POLYGON); ///bakery shop
    glColor3ub(250, 179, 91);
    glVertex2f(-0.882292f,-0.268519f);
    glVertex2f(-0.716667f,-0.268519f);
    glVertex2f(-0.716667f,-0.468518f);
    glVertex2f(-0.882292f,-0.468518f);
    glEnd();

     glBegin(GL_POLYGON); ///bakery floor bound
    glColor3ub(141, 72, 30);
    glVertex2f(-0.889583f,-0.427778f);
    glVertex2f(-0.714583f,-0.427778f);
    glVertex2f(-0.714583f,-0.49163f);
    glVertex2f(-0.889583f,-0.49163f);
    glEnd();

    glBegin(GL_POLYGON); ///bakery window
    glColor3ub(193, 241,251);
    glVertex2f(-0.876042f,-0.324074f);
    glVertex2f(-0.779167f,-0.324074f);
    glVertex2f(-0.779167f,-0.412963f);
    glVertex2f(-0.876042f,-0.412963f);
    glEnd();

    glBegin(GL_POLYGON); ///bakery window shade
    glColor3ub(238, 94,31);
    glVertex2f(-0.876042f,-0.298148f);
    glVertex2f(-0.778125f,-0.298148f);
    glVertex2f(-0.772917f,-0.333333f);
    glVertex2f(-0.880208f,-0.333333f);
    glEnd();

    glLineWidth(3.5);///bakery window bar
        glBegin(GL_LINES);
        glColor3ub(87,109,120);
        glVertex2f(-0.873958f,-0.359259f);
        glVertex2f(-0.78125f,-0.359259f);
        glEnd();
        glBegin(GL_LINES);
        glColor3ub(87,109,120);
        glVertex2f(-0.873958f,-0.381481f);
        glVertex2f(-0.78125f,-0.381481f);
        glEnd();

    glBegin(GL_POLYGON); ///bakery door
    glColor3ub(238, 94,31);
    glVertex2f(-0.766667f,-0.327778f);
    glVertex2f(-0.729167f,-0.327778f);
    glVertex2f(-0.729167f,-0.461111f);
    glVertex2f(-0.766667f,-0.461111f);

    glEnd();
    glBegin(GL_POLYGON); ///bakery door window
    glColor3ub(132, 174,162);
    glVertex2f(-0.761458f,-0.342593f);
    glVertex2f(-0.734375f,-0.342593f);
    glVertex2f(-0.734375f,-0.405556f);
    glVertex2f(-0.761458f,-0.405556f);

    glEnd();

    glLineWidth(3.0);
    glBegin(GL_LINES);
        glColor3ub(113,89,62);
        glVertex2f(-0.746875f,-0.342593f);
        glVertex2f(-0.746875f,-0.405556f);
        glEnd();
        glBegin(GL_LINES);
        glColor3ub(113,89,62);
        glVertex2f(-0.761375f,-0.372222f);
        glVertex2f(-0.734375f,-0.372222f);
        glEnd();

        glLineWidth(3.0);
    glBegin(GL_LINES);
        glColor3ub(250, 179, 91);
        glVertex2f(-0.759375f,-0.411111f);
        glVertex2f(-0.759375f,-0.425926f);
        glEnd();



     glBegin(GL_POLYGON); ///bakery garden
    glColor3ub(145, 157,59);
    glVertex2f(-0.878125f,-0.468518f);
    glVertex2f(-0.878125f,-0.464815f);
    glVertex2f(-0.880208f,-0.446296f);
    glVertex2f(-0.880208f,-0.446296f);
    glVertex2f(-0.871875f,-0.431481f);
    glVertex2f(-0.860417f,-0.42037f);
    glVertex2f(-0.807292f,-0.438889f);
    glVertex2f(-0.798958f,-0.425926f);
    glVertex2f(-0.779167f,-0.462963f);
    glVertex2f(-0.777083f,-0.47037f);
    glEnd();
    glBegin(GL_POLYGON); ///bakery garden tub
    glColor3ub(250, 209,153);
    glVertex2f(-0.88125f,-0.466667f);
    glVertex2f(-0.776042f,-0.466667f);
    glVertex2f(-0.776042f,-0.487037f);
    glVertex2f(-0.88125f,-0.487037f);
    glEnd();

    glBegin(GL_POLYGON); ///bakery top
    glColor3ub(242, 162,77);
    glVertex2f(-0.883333f,-0.237037f);
    glVertex2f(-0.71875f,-0.237037f);
    glVertex2f(-0.71875f,-0.181481f);
    glVertex2f(-0.883333f,-0.181481f);
    glEnd();
    glPopMatrix();
}



///obj_17
void redLights()
{
    GLfloat p1, q1, r1, tp2 =2.0f * PI; int tringle2;
    int i;
    glPushMatrix();
    glTranslatef(9.0f, 15.16f, 0.0f);  // Translate up by 8 units
    glScalef(8.8f, 8.8f, 1.0f);      // Scale by 80% (0.8, 0.8 for X and Y)
    for(float f = 0.0f; f <= 24.0; f += 0.095)
    {
        glLineWidth(10.5);//////////////////// LIGHT BAR
        glBegin(GL_LINES);
        glColor3ub(139,0,0);
        glVertex2f(-1.0f + f,0.05f);
        glVertex2f(-1.0f + f,0.10f);
        glEnd();

        p1= -1.0f + f;  q1= 0.10f;  r1 = 0.015f; //// RED LIGHT circle
        tringle2=40;
        tp2 =2.0f * PI  ;
        glBegin (GL_TRIANGLE_FAN);
        glColor3ub (253,0,0);
        glVertex2f (p1,q1);
        for(i= 0;i<=tringle2; i++)
        {
            glVertex2f (
                        p1+(r1*cos(i*tp2/tringle2)),
                        q1+(r1*sin(i*tp2/tringle2))
                        );
        }
        if(light)
        {
            p1= -1.0f + f;  q1= 0.10f;  r1 = 0.030f; //// RED LIGHT circle
            tringle2=40;
            tp2 =2.0f * PI  ;
            glBegin (GL_TRIANGLE_FAN);
            glColor4ub (253,0,0,100);
            glVertex2f (p1,q1);
            for(i= 0;i<=tringle2; i++)
            {
                glVertex2f (
                            p1+(r1*cos(i*tp2/tringle2)),
                            q1+(r1*sin(i*tp2/tringle2))
                            );
            }
        }
        glEnd ();
    }
     glPopMatrix();  // Restore the original matrix state
}
///obj_18
void MetroRailLine()
{
    glPushMatrix();
    glTranslatef(8.80f, 15.16f, 0.0f);  // Translate up by 8 units
    glScalef(8.8f, 8.8f, 1.0f);      // Scale by 80% (0.8, 0.8 for X and Y)

    glBegin(GL_QUADS);
    // First deep gray rail line step, spanning till the last pillar
    glBegin(GL_QUADS);
    glColor3ub(47, 79, 79); // Rail line er first deep gray step ta
    glVertex2f(-1.0f, -0.025f);  // Starting point on the left
    glVertex2f(-1.0f, 0.05f);    // Top left corner
    glVertex2f(1.8f, 0.05f);     // Top right corner (extended to rightmost pillar)
    glVertex2f(1.8f, -0.025f);   // Bottom right corner (extended to rightmost pillar)
    glEnd();

    // Second light gray rail line step, spanning till the last pillar
    glBegin(GL_QUADS);
    glColor3ub(255, 215, 0); // Rail line er 2nd light gray step ta
    glVertex2f(-1.0f, -0.07f);  // Starting point on the left
    glVertex2f(-1.0f, -0.025f); // Top left corner
    glVertex2f(1.8f, -0.025f);  // Top right corner (extended to rightmost pillar)
    glVertex2f(1.8f, -0.07f);   // Bottom right corner (extended to rightmost pillar)
    glEnd();



    ///////////////////////////////////// 1st left piller structure

    glBegin(GL_QUADS);
    glColor3ub(139, 0, 0); // left er bridge er line first step up to down
    glVertex2f(-1.0f, -0.11f);
    glVertex2f(-1.0f, -0.065f);
    glVertex2f(-0.9f, -0.065f);
    glVertex2f(-0.9f, -0.11f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(220, 20, 60); // left er bridge er line 2nd step up to down
    glVertex2f(-1.0f, -0.15f);
    glVertex2f(-1.0f, -0.1f);
    glVertex2f(-0.9f, -0.1f);
    glVertex2f(-0.9f, -0.15f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(139, 0, 0); // left er bridge er line 3rd step up to down
    glVertex2f(-1.0f, -0.18f);
    glVertex2f(-1.0f, -0.15f);
    glVertex2f(-0.9f, -0.15f);
    glVertex2f(-0.9f, -0.18f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(160, 82, 45); // left ar bridge er main lenth line light gray
    glVertex2f(-1.0f, -0.7f);
    glVertex2f(-1.0f, -0.18f);
    glVertex2f(-0.958f, -0.18f);
    glVertex2f(-0.958f, -0.7f);
    glEnd();




    // 2nd  from left side piller structure

    glBegin(GL_QUADS);
    glColor3ub(139, 0, 0); // left er bridge er line first step up to down
    glVertex2f(-0.7f, -0.11f);
    glVertex2f(-0.7f, -0.065f);
    glVertex2f(-0.5f, -0.065f);
    glVertex2f(-0.5f, -0.11f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(220, 20, 60); // left er bridge er line 2nd step up to down
    glVertex2f(-0.7f, -0.15f);
    glVertex2f(-0.7f, -0.1f);
    glVertex2f(-0.5f, -0.1f);
    glVertex2f(-0.5f, -0.15f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(139, 0, 0); // left er bridge er line 3rd step up to down
    glVertex2f(-0.7f, -0.18f);
    glVertex2f(-0.7f, -0.15f);
    glVertex2f(-0.5f, -0.15f);
    glVertex2f(-0.5f, -0.18f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(160, 82, 45); // left ar bridge er main lenth line light gray
    glVertex2f(-0.65f, -0.7f);
    glVertex2f(-0.65f, -0.18f);
    glVertex2f(-0.548f, -0.18f);
    glVertex2f(-0.548f, -0.7f);
    glEnd();

    //////////////////////////////////  3rd bridge piller from left structure


    glBegin(GL_QUADS);
    glColor3ub(139, 0, 0); // left er bridge er piller first step up to down
    glVertex2f(-0.3f, -0.11f);
    glVertex2f(-0.3f, -0.065f);
    glVertex2f(-0.1f, -0.065f);
    glVertex2f(-0.1f, -0.11f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(220, 20, 60); // left er bridge er piller 2nd step up to down
    glVertex2f(-0.3f, -0.15f);
    glVertex2f(-0.3f, -0.1f);
    glVertex2f(-0.1f, -0.1f);
    glVertex2f(-0.1f, -0.15f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(139, 0, 0); // left er bridge er piller 3rd step up to down
    glVertex2f(-0.3f, -0.18f);
    glVertex2f(-0.3f, -0.15f);
    glVertex2f(-0.1f, -0.15f);
    glVertex2f(-0.1f, -0.18f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(160, 82, 45); // left ar bridge er main lenth piller light gray
    glVertex2f(-0.25f, -0.7f);
    glVertex2f(-0.25f, -0.18f);
    glVertex2f(-0.148f, -0.18f);
    glVertex2f(-0.148f, -0.7f);
    glEnd();



    //////////////////////////////////  4th bridge piller  structure


    glBegin(GL_QUADS);
    glColor3ub(139, 0, 0); // left er bridge er piller first step up to down
    glVertex2f(0.2f, -0.11f);
    glVertex2f(0.2f, -0.065f);
    glVertex2f(0.4f, -0.065f);
    glVertex2f(0.4f, -0.11f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(220, 20, 60); // left er bridge er piller 2nd step up to down
    glVertex2f(0.2f, -0.15f);
    glVertex2f(0.2f, -0.1f);
    glVertex2f(0.4f, -0.1f);
    glVertex2f(0.4f, -0.15f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(139, 0, 0); // left er bridge er piller 3rd step up to down
    glVertex2f(0.2f, -0.18f);
    glVertex2f(0.2f, -0.15f);
    glVertex2f(0.4f, -0.15f);
    glVertex2f(0.4f, -0.18f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(160, 82, 45); // left ar bridge er main lenth piller light gray
    glVertex2f(0.25f, -0.7f);
    glVertex2f(0.25f, -0.18f);
    glVertex2f(0.348f, -0.18f);
    glVertex2f(0.348f, -0.7f);
    glEnd();



    ////  4th bridge piller structure


    glBegin(GL_QUADS);
    glColor3ub(139, 0, 0); // left er bridge er piller first step up to down
    glVertex2f(0.6f, -0.11f);
    glVertex2f(0.6f, -0.065f);
    glVertex2f(0.8f, -0.065f);
    glVertex2f(0.8f, -0.11f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(220, 20, 60); // left er bridge er piller 2nd step up to down
    glVertex2f(0.6f, -0.15f);
    glVertex2f(0.6f, -0.1f);
    glVertex2f(0.8f, -0.1f);
    glVertex2f(0.8f, -0.15f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(139, 0, 0); // left er bridge er piller 3rd step up to down
    glVertex2f(0.6f, -0.18f);
    glVertex2f(0.6f, -0.15f);
    glVertex2f(0.8f, -0.15f);
    glVertex2f(0.8f, -0.18f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(160, 82, 45); // left ar bridge er main lenth piller light gray
    glVertex2f(0.65f, -0.7f);
    glVertex2f(0.65f, -0.18f);
    glVertex2f(0.748f, -0.18f);
    glVertex2f(0.748f, -0.7f);
    glEnd();

    ///////////////////////////////////// Right pillar structures

    // 1st pillar from the right
    glBegin(GL_QUADS);
    glColor3ub(139, 0, 0); // First step of the first pillar
    glVertex2f(0.9f, -0.11f);
    glVertex2f(0.9f, -0.065f);
    glVertex2f(1.1f, -0.065f);
    glVertex2f(1.1f, -0.11f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(220, 20, 60); // Second step of the first pillar
    glVertex2f(0.9f, -0.15f);
    glVertex2f(0.9f, -0.1f);
    glVertex2f(1.1f, -0.1f);
    glVertex2f(1.1f, -0.15f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(139, 0, 0); // Third step of the first pillar
    glVertex2f(0.9f, -0.18f);
    glVertex2f(0.9f, -0.15f);
    glVertex2f(1.1f, -0.15f);
    glVertex2f(1.1f, -0.18f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(160, 82, 45); // Main pillar body
    glVertex2f(0.95f, -0.7f);
    glVertex2f(0.95f, -0.18f);
    glVertex2f(1.05f, -0.18f);
    glVertex2f(1.05f, -0.7f);
    glEnd();

    // 2nd pillar from the right
    glBegin(GL_QUADS);
    glColor3ub(139, 0, 0); // First step of the second pillar
    glVertex2f(1.2f, -0.11f);
    glVertex2f(1.2f, -0.065f);
    glVertex2f(1.4f, -0.065f);
    glVertex2f(1.4f, -0.11f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(220, 20, 60); // Second step of the second pillar
    glVertex2f(1.2f, -0.15f);
    glVertex2f(1.2f, -0.1f);
    glVertex2f(1.4f, -0.1f);
    glVertex2f(1.4f, -0.15f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(139, 0, 0); // Third step of the second pillar
    glVertex2f(1.2f, -0.18f);
    glVertex2f(1.2f, -0.15f);
    glVertex2f(1.4f, -0.15f);
    glVertex2f(1.4f, -0.18f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(160, 82, 45); // Main pillar body
    glVertex2f(1.25f, -0.7f);
    glVertex2f(1.25f, -0.18f);
    glVertex2f(1.35f, -0.18f);
    glVertex2f(1.35f, -0.7f);
    glEnd();

    // 3rd pillar from the right (moved slightly to the right)
    glBegin(GL_QUADS);
    glColor3ub(139, 0, 0); // First step of the third pillar
    glVertex2f(1.6f, -0.11f);  // Adjusted X position
    glVertex2f(1.6f, -0.065f);
    glVertex2f(1.8f, -0.065f);
    glVertex2f(1.8f, -0.11f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(220, 20, 60); // Second step of the third pillar
    glVertex2f(1.6f, -0.15f);  // Adjusted X position
    glVertex2f(1.6f, -0.1f);
    glVertex2f(1.8f, -0.1f);
    glVertex2f(1.8f, -0.15f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(139, 0, 0); // Third step of the third pillar
    glVertex2f(1.6f, -0.18f);  // Adjusted X position
    glVertex2f(1.6f, -0.15f);
    glVertex2f(1.8f, -0.15f);
    glVertex2f(1.8f, -0.18f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(160, 82, 45); // Main pillar body
    glVertex2f(1.65f, -0.7f);  // Adjusted X position
    glVertex2f(1.65f, -0.18f);
    glVertex2f(1.75f, -0.18f);
    glVertex2f(1.75f, -0.7f);
    glEnd();


    glPopMatrix(); // Restore the original matrix state
}
///obj_19
void night_filter()
{
    glBegin(GL_POLYGON); ///footpath
    glColor4ub(0, 0, 0, 50);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(0.0f,20.0f);
    glVertex2f(24.0f,20.0f);
    glVertex2f(24.0f,0.0f);
    glEnd();
}
///obj_20
void streetLights()
{
    int smokeXLtri = 40;
    GLfloat smokeXLp, smokeXLq, smokeXLr, smokeXLtp;

    // Adjust these variables for the translation effect
    float x = 0.33125;
    float translateX = 18.0f; // Adjust translation in the X direction (beside the pillar)
    float translateY = 15.16f; // Adjust translation in the Y direction (move it lower)
    float scaleX = 8.80f;  // You can scale horizontally if needed
    float scaleY = 8.80f;  // You can scale vertically if needed

    for (int i = 0; i <= 8; i++) {
        glPushMatrix(); // Save the current matrix state

        // Apply translation and scaling
        glTranslatef(translateX, translateY, 0.0f);
        glScalef(scaleX, scaleY, 1.0f);

        glBegin(GL_POLYGON); // Streetlight base polygon
        glColor3ub(95, 95, 95);
        glVertex2f(0.830208f - x * i, -0.7f);
        glVertex2f(0.857292f - x * i, -0.7f);
        glVertex2f(0.851042f - x * i, -0.675926f);
        glVertex2f(0.833333f - x * i, -0.675926f);
        glEnd();

        glLineWidth(4.5);
        glBegin(GL_LINES); // Streetlight pole line
        glColor3ub(95, 95, 95);
        glVertex2f(0.842708f - x * i, -0.674707f);
        glVertex2f(0.842708f - x * i, -0.414111f);
        glEnd();
        glLineWidth(2.5);

        glBegin(GL_LINES); // Right part of the streetlight
        glColor3ub(0, 0, 0);
        glVertex2f(0.842708f - x * i, -0.414111f);
        glVertex2f(0.847917f - x * i, -0.381481f);
        glEnd();

        glBegin(GL_LINES); // Left part of the streetlight
        glColor3ub(0, 0, 0);
        glVertex2f(0.842708f - x * i, -0.414111f);
        glVertex2f(0.839583f - x * i, -0.381481f);
        glEnd();

        glBegin(GL_LINES); // Horizontal segment at the top
        glColor3ub(0, 0, 0);
        glVertex2f(0.847917f - x * i, -0.381481f);
        glVertex2f(0.866667f - x * i, -0.381481f);
        glEnd();

        glBegin(GL_LINES); // Right small segment of the top part
        glColor3ub(0, 0, 0);
        glVertex2f(0.866667f - x * i, -0.381481f);
        glVertex2f(0.86875f - x * i, -0.396296f);
        glEnd();

        glBegin(GL_LINES); // Left small segment of the top part
        glColor3ub(0, 0, 0);
        glVertex2f(0.842708f - x * i, -0.414111f);
        glVertex2f(0.839583f - x * i, -0.381481f);
        glVertex2f(0.822917f - x * i, -0.381481f);
        glEnd();

        glBegin(GL_LINES); // Connecting lines between the left parts
        glColor3ub(0, 0, 0);
        glVertex2f(0.839583f - x * i, -0.381481f);
        glVertex2f(0.822917f - x * i, -0.381481f);
        glEnd();

        glBegin(GL_LINES); // Left side of the streetlight
        glColor3ub(0, 0, 0);
        glVertex2f(0.822917f - x * i, -0.381481f);
        glVertex2f(0.81875f - x * i, -0.396296f);
        glEnd();

        glBegin(GL_LINES); // Horizontal line
        glColor3ub(0, 0, 0);
        glVertex2f(0.810417f - x * i, -0.398148f);
        glVertex2f(0.826042f - x * i, -0.398148f);
        glEnd();

        glBegin(GL_LINES); // Right part of the horizontal line
        glColor3ub(0, 0, 0);
        glVertex2f(0.810417f + 0.052083f - x * i, -0.398148f);
        glVertex2f(0.826042f + 0.052083f - x * i, -0.398148f);
        glEnd();

        // Drawing the light (circle shape)
        glBegin(GL_TRIANGLE_FAN); // Streetlight left side
        glColor4ub(255, 201, 14, 200);
        smokeXLp = 0.81875f - x * i;
        smokeXLq = -0.416519f;
        smokeXLr = 0.016f;
        smokeXLtp = 2.0f * PI;

        glVertex2f(smokeXLp, smokeXLq);
        for (int c = 0; c <= smokeXLtri; c++) {
            glVertex2f(smokeXLp + (smokeXLr * cos(c * smokeXLtp / smokeXLtri)),
                smokeXLq + (smokeXLr * sin(c * smokeXLtp / smokeXLtri)));
        }
        glEnd();

        glBegin(GL_TRIANGLE_FAN); // Streetlight right side
        glColor4ub(255, 201, 14, 200);
        smokeXLp = 0.81875f + 0.052083f - x * i;
        smokeXLq = -0.416519f;
        smokeXLr = 0.016f;
        smokeXLtp = 2.0f * PI;

        glVertex2f(smokeXLp, smokeXLq);
        for (int c = 0; c <= smokeXLtri; c++) {
            glVertex2f(smokeXLp + (smokeXLr * cos(c * smokeXLtp / smokeXLtri)),
                smokeXLq + (smokeXLr * sin(c * smokeXLtp / smokeXLtri)));
        }
        glEnd();

        if(light)
    {
    glBegin(GL_TRIANGLES); // right side er triangle
    glColor3ub(0,139,139);
    glColor4ub(255, 201, 14, 150);
    glVertex2f(0.763542f-x*i,-0.683333f);
    glVertex2f(0.815625f-x*i,-0.446296f);
    glVertex2f(0.871875f-x*i,-0.683333f);

    glEnd();
    glBegin(GL_TRIANGLES); // right side er triangle
    glColor3ub(0,139,139);
    glColor4ub(255, 201, 14, 150);
    glVertex2f(0.815625f-x*i,-0.683333f);
    glVertex2f(0.867708f-x*i,-0.446296f);
    glVertex2f(0.928125f-x*i,-0.683333f);
    }


    glEnd();
        glPopMatrix(); // Restore the matrix to its previous state
    }
}
///obj_21
void building5()
{
    glPushMatrix(); // Save the current matrix state

        // Apply translation and scaling (scaled down and translated into view)
        glTranslatef(13.0f, 13.0f, 0.0f);  // Adjust translation to bring it into the camera view
        glScalef(6.8f, 6.8f, 1.0f); // Scale down to fit into the view
     glBegin(GL_POLYGON);
    glColor3ub(223, 223, 223);
    glVertex2f(-0.31f, 0.60f);
    glVertex2f(0.02f, 0.6f);
    glVertex2f(0.03f, -0.60f);
    glVertex2f(-0.31f, -0.60f);
    glEnd();
    if(light)
    {
        glPushMatrix();
        glTranslatef(-0.13f,0.67f,0.0);
        glRotatef(slrortate, 0, 0, 1);
        glTranslatef(+0.13f,-0.67f,0.0);
        glBegin(GL_POLYGON);     ///NIGHT SKY BUILDING 5 TOP LIGHT
        glColor4ub(254,249,199,100);
        glVertex2f(-0.13f,0.67f);
        glVertex2f(-0.03f,1.5f);
        glVertex2f(-0.23f,1.5f);
        glEnd();
        glPopMatrix();
    }

    glBegin(GL_POLYGON);
    glColor3ub(112,112,112);
    glVertex2f(-0.15f,0.68f);
    glVertex2f(-0.11f,0.68f);
    glVertex2f(-0.11f,0.62f);
    glVertex2f(-0.15f,0.62f);
    glEnd();

    //window 1
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(-0.28f, 0.48f);
    glVertex2f(-0.16f, 0.48f);
    glVertex2f(-0.16f, 0.34f);
    glVertex2f(-0.28f, 0.34f);
    glEnd();

    //window 2
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(-0.14f, 0.48f);
    glVertex2f(-0.02f, 0.48f);
    glVertex2f(-0.02f, 0.34f);
    glVertex2f(-0.14f, 0.34f);
    glEnd();

    //window 3
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(-0.28f, 0.26f);
    glVertex2f(-0.16f, 0.26f);
    glVertex2f(-0.16f, 0.12f);
    glVertex2f(-0.28f, 0.12f);
    glEnd();

    //window 4
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(-0.14f, 0.26f);
    glVertex2f(-0.02f, 0.26f);
    glVertex2f(-0.02f, 0.12f);
    glVertex2f(-0.14f, 0.12f);
    glEnd();

    //window 5
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(-0.28f, 0.04f);
    glVertex2f(-0.16f, 0.04f);
    glVertex2f(-0.16f, -0.10f);
    glVertex2f(-0.28f, -0.10f);
    glEnd();
    //window 6
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(-0.14f, 0.04f);
    glVertex2f(-0.02f, 0.04f);
    glVertex2f(-0.02f, -0.10f);
    glVertex2f(-0.14f, -0.10f);
    glEnd();

    //window 7
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(-0.28f, -0.18f);
    glVertex2f(-0.16f, -0.18f);
    glVertex2f(-0.16f, -0.32f);
    glVertex2f(-0.28f, -0.32f);
    glEnd();

    //window 8
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(-0.14f, -0.18f);
    glVertex2f(-0.02f, -0.18f);
    glVertex2f(-0.02f, -0.32f);
    glVertex2f(-0.14f, -0.32f);
    glEnd();

    //DOOR
    glBegin(GL_POLYGON);
    glColor3ub(89, 29, 0);
    glVertex2f(-0.22f, -0.39f);
    glVertex2f(-0.04f, -0.39f);
    glVertex2f(-0.04f, -0.53f);
    glVertex2f(-0.22f, -0.53f);
    glEnd();

    glPopMatrix(); // Restore the previous matrix state
}


///Obj_22

void building4()
{
     glPushMatrix(); // Save the current matrix state

        // Apply translation and scaling
        glTranslatef(13.0f, 13.0f, 0.0f);
        glScalef(6.8f, 6.8f, 1.0f);
        //Building 4 Main body
    glBegin(GL_POLYGON);
    glColor3ub(193, 193, 193);
    glVertex2f(0.13f, 0.66f);
    glVertex2f(0.49f, 0.66f);
    glVertex2f(0.49f, -0.59f);
    glVertex2f(0.13f, -0.59f);
    glEnd();

    //TOP OF 4..........................
    glBegin(GL_POLYGON);
    glColor3ub(164, 164, 164);
    glVertex2f(-0.32f, 0.65f);
    glVertex2f(0.05f, 0.65f);
    glVertex2f(0.05f, 0.60f);
    glVertex2f(-0.32f, 0.60f);
    glEnd();

    //Building 4 Top part
    glBegin(GL_POLYGON);
    glColor3ub(193, 193, 193);
    glVertex2f(0.21f, 0.97f);
    glVertex2f(0.43f, 0.97f);
    glVertex2f(0.43f, 0.66f);
    glVertex2f(0.21f, 0.66f);
    glEnd();

    //windows 1
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.15f, 0.50f);
    glVertex2f(0.26f, 0.50f);
    glVertex2f(0.26f, 0.37f);
    glVertex2f(0.15f, 0.37f);
    glEnd();
    //windows 2
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.30f, 0.50f);
    glVertex2f(0.41f, 0.50f);
    glVertex2f(0.41f, 0.37f);
    glVertex2f(0.30f, 0.37f);
    glEnd();

    //windows 3
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.15f, 0.25f);
    glVertex2f(0.26f, 0.25f);
    glVertex2f(0.26f, 0.12f);
    glVertex2f(0.15f, 0.12f);
    glEnd();
    //windows 4
    glBegin(GL_POLYGON);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.30f, 0.25f);
    glVertex2f(0.41f, 0.25f);
    glVertex2f(0.41f, 0.12f);
    glVertex2f(0.30f, 0.12f);
    glEnd();

    //windows 5
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.15f, 0.0f);
    glVertex2f(0.26f, 0.0f);
    glVertex2f(0.26f, -0.13f);
    glVertex2f(0.15f, -0.13f);
    glEnd();

    //windows 6
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.30f, 0.0f);
    glVertex2f(0.41f, 0.0f);
    glVertex2f(0.41f, -0.13f);
    glVertex2f(0.30f, -0.13f);
    glEnd();

    //windows 7
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.15f, -0.25f);
    glVertex2f(0.26f, -0.25f);
    glVertex2f(0.26f, -0.38f);
    glVertex2f(0.15f, -0.38f);
    glEnd();

    //windows 8
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.30f, -0.25f);
    glVertex2f(0.41f, -0.25f);
    glVertex2f(0.41f, -0.38f);
    glVertex2f(0.30f, -0.38f);
    glEnd();
    glPopMatrix(); // Restore the previous matrix state
}
///Obj_23
void building3()
{
    glPushMatrix(); // Save the current matrix state

        // Apply translation and scaling
        glTranslatef(13.50f, 15.0f, 0.0f);
        glScalef(7.8f, 7.8f, 1.0f);
    glBegin(GL_POLYGON);
    glColor3ub(164, 164, 164);
    glVertex2f(0.40f, 0.56f);
    glVertex2f(0.59f, 0.56f);
    glVertex2f(0.59f, -0.59f);
    glVertex2f(0.40f, -0.59f);
    glEnd();

    //windows 1
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.45f, 0.42f);
    glVertex2f(0.53f, 0.42f);
    glVertex2f(0.53f, 0.33f);
    glVertex2f(0.45, 0.33f);
    glEnd();

    //windows 2
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.45f, 0.22f);
    glVertex2f(0.53f, 0.22f);
    glVertex2f(0.53f, 0.13f);
    glVertex2f(0.45f, 0.13f);
    glEnd();

    //windows 3
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.45f, 0.02f);
    glVertex2f(0.53f, 0.02f);
    glVertex2f(0.53f, -0.08f);
    glVertex2f(0.45f, -0.08f);
    glEnd();
    //windows 4
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.45f, -0.18f);
    glVertex2f(0.53f, -0.18f);
    glVertex2f(0.53f, -0.27f);
    glVertex2f(0.45f, -0.27f);
    glEnd();

    //windows 4
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.45f, -0.38f);
    glVertex2f(0.53f, -0.38f);
    glVertex2f(0.53f, -0.47f);
    glVertex2f(0.45f, -0.47f);
    glEnd();
    glPopMatrix(); // Restore the previous matrix state
}
///Obj_24
void building2()
{
    glPushMatrix(); // Save the current matrix state

        // Apply translation and scaling
        glTranslatef(15.50f, 14.0f, 0.0f);
        glScalef(4.8f, 4.8f, 1.0f);
    glBegin(GL_POLYGON);
    glColor3ub(223, 223, 223);
    glVertex2f(0.55f, 0.88f);
    glVertex2f(0.82f, 0.88f);
    glVertex2f(0.82f, -0.59f);
    glVertex2f(0.55f, -0.59f);
    glEnd();

    //windows 1
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.58f, 0.68f);
    glVertex2f(0.66f, 0.68f);
    glVertex2f(0.66f, 0.55f);
    glVertex2f(0.58f, 0.55f);
    glEnd();

    //windows 2
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.70f, 0.68f);
    glVertex2f(0.78f, 0.68f);
    glVertex2f(0.78f, 0.55f);
    glVertex2f(0.70f, 0.55f);
    glEnd();

    //windows 3
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.58f, 0.48f);
    glVertex2f(0.66f, 0.48f);
    glVertex2f(0.66f, 0.35f);
    glVertex2f(0.58f, 0.35f);
    glEnd();
    //windows 4
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.70f, 0.48f);
    glVertex2f(0.78f, 0.48f);
    glVertex2f(0.78f, 0.35f);
    glVertex2f(0.70f, 0.35f);
    glEnd();

    //windows 5

    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.58f, 0.28f);
    glVertex2f(0.66f, 0.28f);
    glVertex2f(0.66f, 0.15f);
    glVertex2f(0.58f, 0.15f);
    glEnd();

    //windows 6
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.70f, 0.28f);
    glVertex2f(0.78f, 0.28f);
    glVertex2f(0.78f, 0.15f);
    glVertex2f(0.70f, 0.15f);
    glEnd();

    //windows 7
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.58f, 0.08f);
    glVertex2f(0.66f, 0.08f);
    glVertex2f(0.66f, -0.05f);
    glVertex2f(0.58f, -0.05f);
    glEnd();
    //windows 8
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.70f, 0.08f);
    glVertex2f(0.78f, 0.08f);
    glVertex2f(0.78f, -0.05f);
    glVertex2f(0.70f, -0.05f);
    glEnd();

    //windows 7
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.58f, -0.12f);
    glVertex2f(0.66f, -0.12f);
    glVertex2f(0.66f, -0.25f);
    glVertex2f(0.58f, -0.25f);
    glEnd();
    //windows 8
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.70f, -0.12f);
    glVertex2f(0.78f, -0.12f);
    glVertex2f(0.78f, -0.25f);
    glVertex2f(0.70f, -0.25f);
    glEnd();
    //windows 9
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.58f, -0.32f);
    glVertex2f(0.66f, -0.32f);
    glVertex2f(0.66f, -0.45f);
    glVertex2f(0.58f, -0.45f);
    glEnd();
    //windows 10
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
    glVertex2f(0.70f, -0.32f);
    glVertex2f(0.78f, -0.32f);
    glVertex2f(0.78f, -0.45f);
    glVertex2f(0.70f, -0.45f);
    glEnd();
    glPopMatrix(); // Restore the previous matrix state
}
///Obj_25
void building1()
{
    float height_offset = 5.0f; // Adjust this value to raise the building above the road

    // Building structure
    glBegin(GL_POLYGON);
    glColor3ub(193, 193, 193);
    glVertex2f(19.7f, 14.5f + height_offset);
    glVertex2f(22.1f, 14.5f + height_offset);
    glVertex2f(22.1f, 4.0f + height_offset);
    glVertex2f(19.7f, 4.0f + height_offset);
    glEnd();

    // Windows 1
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if (!light)
    {
        glColor3ub(140, 198, 255);
    }
    glVertex2f(20.2f, 13.5f + height_offset);
    glVertex2f(21.6f, 13.5f + height_offset);
    glVertex2f(21.6f, 11.8f + height_offset);
    glVertex2f(20.2f, 11.8f + height_offset);
    glEnd();

    // Windows 2
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if (!light)
    {
        glColor3ub(140, 198, 255);
    }
    glVertex2f(20.2f, 11.0f + height_offset);
    glVertex2f(21.6f, 11.0f + height_offset);
    glVertex2f(21.6f, 9.3f + height_offset);
    glVertex2f(20.2f, 9.3f + height_offset);
    glEnd();

    // Windows 3
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if (!light)
    {
        glColor3ub(140, 198, 255);
    }
    glVertex2f(20.2f, 8.5f + height_offset);
    glVertex2f(21.6f, 8.5f + height_offset);
    glVertex2f(21.6f, 6.8f + height_offset);
    glVertex2f(20.2f, 6.8f + height_offset);
    glEnd();

    // Windows 4
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 153);
    if (!light)
    {
        glColor3ub(140, 198, 255);
    }
    glVertex2f(20.2f, 6.0f + height_offset);
    glVertex2f(21.6f, 6.0f + height_offset);
    glVertex2f(21.6f, 4.3f + height_offset);
    glVertex2f(20.2f, 4.3f + height_offset);
    glEnd();
}
/*void drawBench() {
    float sideWalkBenchXPosition = 6.0f; // Adjusted starting position

    for (int i = 0; i < 2; i++) { // Now drawing only 2 benches
        if (sideWalkBenchXPosition < 20.0f) {
            // Bench Seat Left
            glBegin(GL_QUADS);
            glColor3ub(62, 72, 123);
            glVertex2f(sideWalkBenchXPosition, 6.0f);
            glVertex2f(sideWalkBenchXPosition - 0.8f, 6.0f); // Smaller width
            glVertex2f(sideWalkBenchXPosition - 0.8f, 5.2f);
            glVertex2f(sideWalkBenchXPosition, 5.2f);
            glEnd();

            // Bench Seat Middle Left
            glBegin(GL_QUADS);
            glColor3ub(62, 72, 123);
            glVertex2f(sideWalkBenchXPosition - 1.0f, 6.0f);
            glVertex2f(sideWalkBenchXPosition - 1.8f, 6.0f); // Smaller width
            glVertex2f(sideWalkBenchXPosition - 1.8f, 5.2f);
            glVertex2f(sideWalkBenchXPosition - 1.0f, 5.2f);
            glEnd();

            // Bench Seat Middle Right
            glBegin(GL_QUADS);
            glColor3ub(62, 72, 123);
            glVertex2f(sideWalkBenchXPosition - 2.0f, 6.0f);
            glVertex2f(sideWalkBenchXPosition - 2.8f, 6.0f); // Smaller width
            glVertex2f(sideWalkBenchXPosition - 2.8f, 5.2f);
            glVertex2f(sideWalkBenchXPosition - 2.0f, 5.2f);
            glEnd();

            // Bench Back Left
            glBegin(GL_QUADS);
            glColor3ub(23, 24, 90);
            glVertex2f(sideWalkBenchXPosition + 0.1f, 5.1f);
            glVertex2f(sideWalkBenchXPosition - 1.0f, 5.1f);
            glVertex2f(sideWalkBenchXPosition - 1.0f, 5.5f);
            glVertex2f(sideWalkBenchXPosition + 0.1f, 5.5f);
            glEnd();

            // Bench Back Middle Left
            glBegin(GL_QUADS);
            glColor3ub(23, 24, 90);
            glVertex2f(sideWalkBenchXPosition - 1.1f, 5.1f);
            glVertex2f(sideWalkBenchXPosition - 2.0f, 5.1f); // Smaller width
            glVertex2f(sideWalkBenchXPosition - 2.0f, 5.5f);
            glVertex2f(sideWalkBenchXPosition - 1.1f, 5.5f);
            glEnd();

            // Bench Back Middle Right
            glBegin(GL_QUADS);
            glColor3ub(23, 24, 90);
            glVertex2f(sideWalkBenchXPosition - 2.1f, 5.1f);
            glVertex2f(sideWalkBenchXPosition - 3.0f, 5.1f); // Smaller width
            glVertex2f(sideWalkBenchXPosition - 3.0f, 5.5f);
            glVertex2f(sideWalkBenchXPosition - 2.1f, 5.5f);
            glEnd();

            // Bench Seat Top
            glBegin(GL_QUADS);
            glColor3ub(110, 110, 110);
            glVertex2f(sideWalkBenchXPosition + 0.2f, 5.1f);
            glVertex2f(sideWalkBenchXPosition - 3.0f, 5.1f); // Smaller width
            glVertex2f(sideWalkBenchXPosition - 3.0f, 5.0f);
            glVertex2f(sideWalkBenchXPosition + 0.2f, 5.0f);
            glEnd();

            // Bench Side Support Right
            glBegin(GL_QUADS);
            glColor3ub(110, 110, 110);
            glVertex2f(sideWalkBenchXPosition + 0.2f, 5.0f);
            glVertex2f(sideWalkBenchXPosition, 5.0f);
            glVertex2f(sideWalkBenchXPosition, 4.5f);
            glVertex2f(sideWalkBenchXPosition + 0.2f, 4.5f);
            glEnd();

            // Bench Side Support Left
            glBegin(GL_QUADS);
            glColor3ub(110, 110, 110);
            glVertex2f(sideWalkBenchXPosition - 2.8f, 5.0f); // Smaller width
            glVertex2f(sideWalkBenchXPosition - 3.0f, 5.0f);
            glVertex2f(sideWalkBenchXPosition - 3.0f, 4.5f);
            glVertex2f(sideWalkBenchXPosition - 2.8f, 4.5f);
            glEnd();
        }
        sideWalkBenchXPosition += 10.0f; // Adjusted smaller spacing
    }
}*/
///Obj_26
// Function to draw the train station light box with light
void drawTrainStationLights(float startX, int numLights, int lightBoxWidth, int lightBoxHeight) {
    int trainStationLightXPosition = startX;  // Starting X position for the light
    for (int i = 0; i < numLights; i++) {
        // Light case (box that holds the light)
        if (trainStationLightXPosition > -6) {
            // Draw the outer box (case for light)
            glBegin(GL_QUADS);
            glColor3ub(120, 127, 117);  // Box color (light casing)
            glVertex2f(trainStationLightXPosition, 9);  // Top right corner
            glVertex2f(trainStationLightXPosition - lightBoxWidth, 9);  // Top left corner
            glVertex2f(trainStationLightXPosition - lightBoxWidth, 7.5f);  // Bottom left corner
            glVertex2f(trainStationLightXPosition, 7.5f);  // Bottom right corner
            glEnd();

            // Draw the light (color changing based on current light state) glColor3ub(255, 255, 153);
    if(!light){glColor3ub(140, 198, 255);}
            glBegin(GL_QUADS);
            glColor3ub(255, 196, 14); // Light color (based on current state)
            if(!light){glColor3ub(193, 196, 196);}
            glVertex2f(trainStationLightXPosition, 7.5f);  // Bottom right corner
            glVertex2f(trainStationLightXPosition - lightBoxWidth, 7.5f);  // Bottom left corner
            glVertex2f(trainStationLightXPosition - lightBoxWidth + 0.2f, 7.0f);  // Adjusted for light
            glVertex2f(trainStationLightXPosition - 0.2f, 7.0f);  // Adjusted for light
            glEnd();

            // Draw the light stand (vertical support)
            glBegin(GL_QUADS);
            glColor3ub(120, 127, 117);  // Box color (light casing)
            glVertex2f(trainStationLightXPosition - 0.2f, 10);  // Top right corner of the stand
            glVertex2f(trainStationLightXPosition - 0.2f, 9);  // Bottom right corner of the stand
            glVertex2f(trainStationLightXPosition - 0.5f, 9);  // Bottom left corner of the stand
            glVertex2f(trainStationLightXPosition - 0.5f, 10);  // Top left corner of the stand
            glEnd();
            // Draw the left side light stand (vertical support) - new addition
            glBegin(GL_QUADS);
            glColor3ub(120, 127, 117);  // Box color (light casing)
            glVertex2f(trainStationLightXPosition - lightBoxWidth + 0.2f, 10);  // Top left corner of the stand
            glVertex2f(trainStationLightXPosition - lightBoxWidth + 0.2f, 9);  // Bottom left corner of the stand
            glVertex2f(trainStationLightXPosition - lightBoxWidth + 0.5f, 9);  // Bottom right corner of the stand
            glVertex2f(trainStationLightXPosition - lightBoxWidth + 0.5f, 10);  // Top right corner of the stand
            glEnd();
        }
        trainStationLightXPosition -= lightBoxWidth * 2.0;  // Adjust the horizontal spacing of the lights
    }
}

///obj_27
void greenGround()
{
    glBegin(GL_POLYGON);
	glColor3ub(60,179,113);
	glVertex2f(0.0f,0.0f);
    glVertex2f(0.0f,9.0f);
    glVertex2f(24.0f,9.0f);
    glVertex2f(24.0f,0.0f);
    glEnd();
}
///obj_28
void day()
{

    //SKY......................................
    sky();

    //SUN......................................
    sun();

    //Clouds................................
    cloud();

    //BUILDING 5 FROM RIGHT...................
    building5();

    //Building 4 FROM RIGHT...................
    building4();

    //Building 3 FROM RIGHT...................
    building3();

    //Building 2 from right side................
    building2();

    //Building 1 from right side.
    building1();

    //Bakery
    bakery();
    //Train...................................
    MetroTrain();
    //Road....................................
    road();
    //BUS.....................................
    bus();

    //Car.....................................
    car();
    car2();
    //Green Ground.....................................
    greenGround();

     //Red Lights..............................
    redLights();

    //Rail-Line..............................
    MetroRailLine();
    //Street Lights
    streetLights();
     //Rail-Line..............................
    drawRailwayLine();
     //Platform................
    drawPlatform();
    //Station-Light
    drawTrainStationLights(16, 2, 4, 1);  // 2 lights, each with width 4 and height 1
    //Trainr
    drawTrain();
    //drawBench();
    //drawTrainStationBenches();


}
///obj_29
void night()
{

    //NIGHT SKY......................................
    nightSky();

    //MOON......................................
    moon();


    //Clouds................................
    cloud();

    //YACHT...................................
    //yacht();

    //BUILDING 5 FROM RIGHT...................
    building5();

    //Building 4 FROM RIGHT...................
    building4();

    //Building 3 FROM RIGHT...................
    building3();

    //Building 2 from right side................
    building2();

    //Building 1 from right side.
    building1();

    //Road....................................
    road();

    //Bakery
    bakery();

    //BUS.....................................
    bus();

    //Car.....................................
    car();
    car2();

    //Street Lights
    streetLights();

    //Train...................................
    MetroTrain();

    //Red Lights..............................
    redLights();
     //Green Ground...........................
    greenGround();

    //Metro-Rail-Line..............................
    MetroRailLine();
    //Rail-Line..............................
    drawRailwayLine();
    //Platform................
    drawPlatform();
    //Station-Light
    drawTrainStationLights(16, 2, 4, 1);  // 2 lights, each with width 4 and height 1
    //Trainr
    drawTrain();
    //drawBench();
    //drawTrainStationBenches();

    night_filter();
}
///anim_01
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glLoadIdentity();
    gluOrtho2D(0.0, 24.0, 0.0, 20.0);




    switch (time)
    {
    case 1:
        day();
        break;
    case 2:
        //evening();
        break;
    case 3:
        night();
        break;
    }

    glFlush();
}
///anim_02
void handleMouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        speedr += 0.1f;
    }
    if (button == GLUT_RIGHT_BUTTON)
    {
        speedr -= 0.1f;
    }
    glutPostRedisplay();
}
///anim_03
void handleKeypress(unsigned char key, int x, int y) {
    switch (key)
    {
    case 'd':
    case 'D':
       time = 1;
       light = false;
       break;
    case 'f':
    case 'F':
        light = !light;
        break;
    case 'n':
    case 'N':
        time = 3;
        light = true;
        break;
    case 's':
    case 'S':
            speedr = 0.0f;  // Set speed to 0 to stop the train
            break;

    case 'r':
    case 'R':
            speedr = 0.05f;  // Set the speed to a positive value to resume movement
            break;


    case '0':
        exit(0);
        break;
    glutPostRedisplay();
    }
}
///anim_04
void update(int value)
{


    /// Sun
    if (positions < -10.0f)
        positions = 20.0f;
    positions -= speeds;

    /// Clouds
    if (positionc >15.0f)
        positionc = -15.0f;
    positionc += speedc;

    /// mTrain
    if (position <-5.0f)
        position = 37.0f;
    position -= speedm;
    /// rTrain
    if (position_train1x >1.50f)
        position_train1x = -1.5f;
        position_train1x += speedr;


    /// Bus
   if (busposition < -3.0f) {
    busposition = 24.0f;  // Reset bus position to the start (rightmost side)
} else {
    busposition -= busspeed;  // Move bus left
}


    /// Car 1
    if (carposition > 24.0f)
        carposition = 0.0f;
    carposition += carspeed;

    /// Car 2
    if (carposition2 > 24.0f)
        carposition2 = 0.0f;
    carposition2 += carspeed;

    /// Car Smoke
    if (carSmokeposition < -0.066875f)
        carSmokeposition = 0.02f;
    carSmokeposition -= carSmokeSpeed;


    /// Sky Light Rotation
    if (slrortate >= 60.0f || slrortate <= -60.0f)
        slfactor *= -1.0f;
    slrortate += slfactor;




    glutPostRedisplay();
    glutTimerFunc(100, update, 0);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1920, 1080);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Railway Station");
    glutFullScreen();
    glClearColor(1.0, 1.0, 1.0, 1.0);  // Set background color to white
    glutDisplayFunc(display);
    glutTimerFunc(100, update, 0);
    glutKeyboardFunc(handleKeypress);
    glutMouseFunc(handleMouse);

    glutMainLoop();
    return 0;
}


