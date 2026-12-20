#include <algorithm>
#include <initializer_list>
#include <GL/freeglut.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <csignal>
#include <sys/wait.h>
#include <unistd.h>

namespace {
constexpr double pi = 3.14159265359;
constexpr int gold = 0xffce74, snow = 0xe1f5ff, bronze = 0x172338;
double seconds;
pid_t player = -1;
bool music = true;
volatile std::sig_atomic_t closing = 0;

void requestClose(int) {
    closing = 1;
}

void stopMusic() {
    if (player > 0) {
        kill(player, SIGTERM);
        waitpid(player, nullptr, 0);
        player = -1;
    }
}

void updateMusic() {
    if (!music) return;
    if (player > 0) {
        int status;
        const auto result = waitpid(player, &status, WNOHANG);
        if (result == 0) return;
        player = -1;
        if (result < 0 || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
            music = false;
            std::fputs("Audio unavailable. Check paplay and the audio output, then press M.\n", stderr);
            return;
        }
    }
    player = fork();
    if (player == 0) {
        std::signal(SIGTERM, SIG_DFL);
        std::signal(SIGINT, SIG_DFL);
        execlp("paplay", "paplay", "assets/audio/jingle_bells.wav", nullptr);
        _exit(127);
    }
    if (player < 0) music = false;
}

void color(int rgb, double opacity = 1) {
    glColor4ub(rgb >> 16, rgb >> 8, rgb, 255 * opacity);
}

void box(double x, double y, double w, double h, int rgb) {
    color(rgb);
    glRectd(x, y, x+w, y+h);
}

void gradient(double y, double height, int bottom, int top) {
    glBegin(GL_QUADS);
    color(bottom);
    glVertex2d(0,y);
    glVertex2d(1280,y);
    color(top);
    glVertex2d(1280,y+height);
    glVertex2d(0,y+height);
    glEnd();
}

void oval(double x, double y, double w, double h, int rgb, double alpha = 1, bool glow = false) {
    glBegin(GL_TRIANGLE_FAN);
    color(rgb, alpha);
    glVertex2d(x,y);
    if (glow) color(rgb, 0);
    for (int i=0; i<=32; ++i) {
        double a = i*pi/16;
        glVertex2d(x+w*cos(a), y+h*sin(a));
    }
    glEnd();
}

void line(double x, double y, double u, double v, int rgb, float width = 1) {
    glLineWidth(width);
    color(rgb);
    glBegin(GL_LINES);
    glVertex2d(x,y);
    glVertex2d(u,v);
    glEnd();
}

void triangle(double x, double y, double w, double h, int rgb) {
    color(rgb);
    glBegin(GL_TRIANGLES);
    glVertex2d(x-w,y);
    glVertex2d(x+w,y);
    glVertex2d(x,y+h);
    glEnd();
}

void bulb(double x, double y, double r, int rgb) {
    oval(x,y,7*r,7*r,rgb,.48,true);
    oval(x,y,r,r,rgb);
    oval(x,y,r*.48,r*.48,0xfffce0);
}

void skyline() {
    gradient(200,520,0xef9688,0x091638);
    oval(255,565,148,148,0xffeab6,.25,true);
    oval(255,565,36,36,0xffefd1);
    for (int i=0; i<210; ++i)
        oval(rand()%1280,415+rand()%305,1,1,snow,.6);
    for (int i=0; i<32; ++i) {
        int x=i*42, h=62+rand()%140;
        box(x,200,39,h,0x344366);
        for (int j=0; j<3; ++j)
            for (int k=8; k<h-5; k+=10)
                box(x+5+11*j,200+k,6,4,rand()%4 ? 0x596185 : gold);
    }
    // Curved blue glass facade on the eastern side of the square.
    for (int y=0; y<305; y+=6) {
        double left=1130+0.0009*y*y;
        box(left,200+y,1230-left,6,0x163e63);
        box(left,200+y,1230-left,1,0x5ca7bd);
        box(left,200+y,3,6,0x99edff);
    }
}

void palace() {
    box(104,208,1072,140,0x8994b3);
    for (int x=116; x<1170; x+=24) {
        for (int y=227; y<335; y+=28) {
            box(x,y,14,21,0x394466);
            box(x+2,y+3,10,16,rand()%3 ? 0xffcc81 : 0x996b66);
        }
        box(x-5,220,4,125,0xffebca);
    }
    box(96,345,1088,6,gold);
    box(92,351,1096,5,snow);
    box(438,207,404,170,0x28304d);
    // Central seated figure and the illuminated portico.
    oval(640,300,49,55,gold,.45,true);
    oval(640,318,11,14,0xb17444);
    triangle(640,329,15,13,gold);
    oval(640,287,25,25,0xad7041);
    oval(640,266,37,10,0xd49758);
    box(598,245,84,15,0x946447);
    for (int x : {450,484,518,552,708,742,776,810}) {
        box(x,237,18,139,0xd39d73);
        box(x+2,237,9,139,0xffedbe);
        box(x-4,232,26,10,snow);
        box(x-4,365,26,10,gold);
    }
    for (int i=0; i<8; ++i)
        box(385+i*8,200+i*4,510-i*16,3,0xd7deed);
    box(414,375,452,13,gold);
    triangle(640,388,239,32,0x354360);
    line(401,389,640,421,snow,4);
    line(640,421,879,389,snow,4);
    line(640,419,640,478,snow,2);
    for (int i=0; i<48; ++i)
        box(641+i,450+3*sin(i*.14-seconds*3),1,25,i/16==1 ? 0x177bd6 : 0xde2548);
    box(647,458,4,11,gold);
}

void monument() {
    glPushMatrix();
    glTranslated(405,110,0);
    oval(0,0,210,17,0x25345a,.48);
    for (int i=0; i<4; ++i) {
        box(-123+i*12,i*9,246-i*24,9,0x65708a);
        box(-123+i*12,i*9+7,246-i*24,2,snow);
    }
    box(-75,36,150,82,0x855959);
    box(-68,39,136,76,0xab7466);
    box(-43,54,86,43,0x543f49);
    for (int i=0; i<3; ++i) box(-30,65+i*9,60,2,gold);
    box(-85,117,170,7,snow);
    // Horse, raised foreleg and rider pointing across the square.
    oval(0,177,67,27,bronze);
    oval(-42,175,29,28,bronze);
    for (int x : {-51,-31,34}) {
        line(x,174,x-10,144,bronze,11);
        line(x-10,144,x-4,122,bronze,8);
    }
    line(46,174,81,161,bronze,10);
    line(81,161,71,139,bronze,8);
    line(-61,191,-83,177,bronze,11);
    line(-83,177,-99,136,bronze,8);
    line(41,187,66,229,bronze,29);
    line(64,228,98,211,bronze,18);
    triangle(70,232,6,18,bronze);
    oval(80,227,2,2,gold);
    oval(-6,221,20,32,bronze);
    oval(-4,265,13,15,bronze);
    oval(-4,275,19,4,bronze);
    line(0,240,60,272,bronze,11);
    line(56,270,78,283,bronze,5);
    line(-15,239,22,214,bronze,10);
    line(22,214,92,207,bronze,2);
    line(-6,198,15,186,0x364653,14);
    line(15,186,10,157,0x364653,10);
    glPopMatrix();
}

void tree() {
    oval(955,77,286,38,0x192e51,.5);
    box(935,75,40,72,0x53383b);
    for (int i=0; i<8; ++i) {
        double y=103+i*55, w=214-i*23;
        triangle(955,y,w,190-i*10,0x0a3440);
        triangle(955,y+10,w*.94,178-i*10,0x125452);
        for (int j=-7; j<=7; ++j) {
            double u=j/7.;
            oval(955+w*.89*u,y+17+18*u*u,w*.095,6,0x86babb);
        }
        for (int j=0; j<=32; ++j) {
            double u=(j-16)/18.;
            double x=955+w*u, height=y+33+22*u*u;
            bulb(x,height,2.2+.9*sin(seconds*3+j+i),gold);
            if (j%4==2)
                bulb(x,height+16,5,(j/4+i)%2 ? 0xff3455 : 0x60eaff);
        }
    }
    oval(955,605,88,88,gold,.6,true);
    glBegin(GL_TRIANGLE_FAN);
    color(0xffef93);
    glVertex2d(955,605);
    for (int i=0; i<=10; ++i) {
        double r=i%2 ? 14 : 34;
        glVertex2d(955+r*sin(i*pi/5),605+r*cos(i*pi/5));
    }
    glEnd();
    for (int x : {788,850,1010,1080}) {
        int h=26+x%31;
        box(x,61,51,h,x%3 ? 0xbf2245 : 0x136778);
        box(x+21,61,8,h,gold);
        box(x-2,56+h,55,6,gold);
    }
}

void display() {
    seconds=glutGet(GLUT_ELAPSED_TIME)/1000.;
    srand(91);
    glClear(GL_COLOR_BUFFER_BIT);
    skyline();
    gradient(0,209,0x47618b,0xcedbea);
    for (int x=-2400; x<=3600; x+=230)
        line(640,209,x,0,0x7693af);
    for (int y=1; y<209; y*=2) line(0,209-y,1280,209-y,0x849aba);
    palace();
    for (int x=36; x<1280; x+=151) {
        box(x,162,5,119,bronze);
        bulb(x+2,284,10,gold);
        oval(x,111,23,89,gold,.42,true);
    }
    monument();
    tree();
    for (int i=0; i<600; ++i) {
        double size=.5+rand()%24*.1;
        double x=fmod(rand()%1280+seconds*19+17*sin(seconds+i)+1280,1280);
        double y=720-fmod(rand()%720+seconds*(17+size*22),720);
        oval(x,y,size,size,snow,.28+.19*size);
    }
    glutSwapBuffers();
}

void resize(int w, int h) {
    int width = std::min(w,h*16/9);
    int height = width*9/16;
    glViewport((w-width)/2,(h-height)/2,width,height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,1280,0,720);
    glMatrixMode(GL_MODELVIEW);
}

void timer(int tick) {
    if (closing) {
        glutLeaveMainLoop();
        return;
    }
    if (tick==0) updateMusic();
    glutPostRedisplay();
    glutTimerFunc(16,timer,(tick+1)%6);
}

void keyboard(unsigned char key, int, int) {
    if (key==27) glutLeaveMainLoop();
    if (key=='m' || key=='M') {
        music = !music;
        if (!music) stopMusic();
    }
}
}

int main(int argc, char **argv) {
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1152,648);
    glutCreateWindow("Christmas in Sukhbaatar Square | M music | Esc exit");
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE,GLUT_ACTION_GLUTMAINLOOP_RETURNS);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0,timer,0);
    std::signal(SIGTERM, requestClose);
    std::signal(SIGINT, requestClose);
    glutMainLoop();
    stopMusic();
}
