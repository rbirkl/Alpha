/*
 * Copyright (c) 2026 Reiner Birkl
 *
 * Licensed under the MIT License.
 * See LICENSE in the root of this repository for details.
 */

  //version
#define VERSION "3.55"

  //name
#define NAME "Alpha"

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

#include "Alpha.h"

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

void initOpenGL(int argc,char *argv[]);
void initOpenCL(int argc,char *argv[]);
void initGlasses();
void initKeyboard();
void initMouse();
void initObserver();
void initPhysics();

void leave();
void finishPhysics();
void finishOpenCL();
void finishOpenGL();

void help();
void console(int argc,char *argv[]);
void visualizeInfo();

bool   str2Int(char *string,WORD &integer);
void   consoleColor(SBYTE which);
void   world2Screen(float world [3],float screen[3]);
void   screen2World(float screen[3],float world [3]);
void   setObserver(BYTE destination);
void   updateObserver();
void   beginScreen();
void   endScreen();
void   beginStereo(SBYTE eye);
void   endStereo  (SBYTE eye);
GLuint loadShader(const char *source);
void   boundingBox(float width,float height,float depth,float boundingBoxWorld[8][3]);

void screenText(SWORD x,SWORD y,const char *text,BYTE mode,void *font,float red,float green,float blue,float alpha);
void sceneText(float x,float y,float z,const char *text,float size,float red,float green,float blue,float alpha);
void colorArrow(BYTE which,float tailRed,float tailGreen,float tailBlue,float tailAlpha,float headRed,float headGreen,float headBlue,float headAlpha);
template <typename TYPE>
void volume(TYPE *field,cl_mem field__OpenCL,REAL offset,REAL factor,bool BH);

void keyboard(WORD key,int x, int y);
void mouse(int button,int state,int x,int y);
void reshape(int width,int height);
void idle();
void render();
void normalRender(bool stereo);
void minimalRender(bool &reset);

double random(double left,double right);
double randomR(double innerR,double outerR);
double randomTheta();
double randomPhi();
double randomX(double innerR,double outerR);
double randomY();
double randomZ();

double round(double number,int digits);

DWORD r(SDWORD number,SDWORD size);
void  switchFields(SBYTE dField);
void  rungeKutta();
REAL  exponential(REAL factor,REAL exponent);

void initVariables();
void finishVariables();

void initialConfiguration();
void initialConstraints();
void initialComputations();
void directComputations(tVariables *variables,bool perturbation);

void perturbation();

void visualizeVariables();
void visualizeFieldInfo();
void background(bool vertexColor);
void gridColor();
void fieldColors();

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

void keyboardNormal (unsigned char key,int x,int y) {keyboard(      key,x,y);}
void keyboardSpecial(int           key,int x,int y) {keyboard(10000+key,x,y);} //+10000, to distinguish from normal keys

void mouseMotion       (int x,int y) {mouse(-1,-1,x,y);}
void mousePassiveMotion(int x,int y) {mouse(-1,-1,x,y);}

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  /*#define NAME VALUE
    QUOTE_NAME(NAME) -> "NAME" at preprocessor level*/
#define QUOTE_NAME(EXPRESSION) #EXPRESSION

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*#define NAME VALUE
    QUOTE_VALUE(NAME) -> "VALUE" at preprocessor level*/
#define QUOTE_VALUE(EXPRESSION) QUOTE_NAME(EXPRESSION)

//#####################################################################################################################################################################################################

  //go the the next line
#define N\
  cout<<"\n";

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //set console color
#define DEFAULT     consoleColor(-1);
#define BLACK       consoleColor(0);
#define RED         consoleColor(1);
#define GREEN       consoleColor(2);
#define ORANGE      consoleColor(3);
#define DARK_BLUE   consoleColor(4);
#define MAGENTA     consoleColor(5);
#define CYAN        consoleColor(6);
#define GRAY        consoleColor(7);
#define DARK_GRAY   consoleColor(8);
#define LIGHT_RED   consoleColor(9);
#define LIGHT_GREEN consoleColor(10);
#define YELLOW      consoleColor(11);
#define BLUE        consoleColor(12);
#define PINK        consoleColor(13);
#define LIGHT_CYAN  consoleColor(14);
#define WHITE       consoleColor(15);

//#####################################################################################################################################################################################################

  //current time
#define T glutGet(GLUT_ELAPSED_TIME)

//#####################################################################################################################################################################################################

  //header physics output
#define COUT_H(TEXT)\
if (PHYSICS && calculations==0)\
{\
  GRAY\
    N cout<<"   "<<TEXT;N\
  DEFAULT\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //header physics output with new line
#define COUT_HN(TEXT)\
if (PHYSICS && calculations==0)\
{\
  GRAY\
    N cout<<"   "<<TEXT;N\
  DARK_GRAY\
    cout<<"   |";N\
  DEFAULT\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //header physics output with new line and condition
#define COUT_HNC(TEXT,CONDITION)\
if (PHYSICS && CONDITION)\
{\
  GRAY\
    N cout<<"   "<<TEXT;N\
  DARK_GRAY\
    cout<<"   |";N\
  DEFAULT\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //single header physics output for particles
#define COUT_P(TEXT)\
if (PHYSICS && p==0)\
{\
  DARK_GRAY\
    cout<<"   |  "<<TEXT;N\
  DEFAULT\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //single header physics output on grid
#define COUT_GRID(TEXT)\
if (PHYSICS && gX==0 && gY==0 && gZ==0)\
{\
  DARK_GRAY\
    cout<<"   |  "<<TEXT;N\
  DEFAULT\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //single header physics output on grid with taking into account exponential function usages
#define COUT_GRID_EXPONENTIALS(TEXT1,TEXT2)\
if (PHYSICS && gX==0 && gY==0 && gZ==0)\
{\
  DARK_GRAY\
    if (exponentials==0)\
    {\
      if (strcmp(TEXT2,"")==0 || strcmp(TEXT2,"0")==0) cout<<"   |  "<<TEXT1<<"0";\
      else                                             cout<<"   |  "<<TEXT1<<TEXT2;\
    }\
    else if (exponentials==1)\
    {\
      if (strcmp(TEXT2,"")==0 || strcmp(TEXT2,"0")==0) cout<<"   |  "<<TEXT1<<"exponential";\
      else										                         cout<<"   |  "<<TEXT1<<"exponential + "<<TEXT2;\
    }\
    else\
    {\
      if (strcmp(TEXT2,"")==0 || strcmp(TEXT2,"0")==0) cout<<"   |  "<<TEXT1<<"exponentials";\
      else										                         cout<<"   |  "<<TEXT1<<"exponentials + "<<TEXT2;\
    }\
    N\
    exponentials=0;\
  DEFAULT\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //physics output without vertical line
#define COUT_E(TEXT)\
if (PHYSICS && calculations==0)\
{\
  DARK_GRAY\
    cout<<"   "<<TEXT;N \
  DEFAULT\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //physics output with new line at the beginning, except if first=true (first variable has to be defined externally)
#define N_COUT(TEXT)\
if (PHYSICS && calculations==0)\
{\
  DARK_GRAY\
    if (!first) cout<<"   |"<<endl;\
    first=false;\
    cout<<"   |  "<<TEXT;N \
  DEFAULT\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //physics output with new line (first variable has to be defined externally)
#define COUT(TEXT)\
if (PHYSICS && calculations==0)\
{\
  DARK_GRAY\
    first=false;\
    cout<<"   |  "<<TEXT;N \
  DEFAULT\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //physics output with new line and condition
#define COUT_C(TEXT,CONDITION)\
if (PHYSICS && CONDITION)\
{\
  DARK_GRAY\
    cout<<"   |  "<<TEXT;N \
  DEFAULT\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //new line
#define P_N if (PHYSICS && calculations==0) N

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //NUMBER^2 (quadratic)
#define SQR(NUMBER) ((NUMBER)*(NUMBER))

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //NUMBER^3 (cubic)
#define CUB(NUMBER) (SQR(NUMBER)*(NUMBER))

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //NUMBER^4 (quartic)
#define QRT(NUMBER) (CUB(NUMBER)*(NUMBER))

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  /*allocate OpenCL array on GPU (includes copy from CPU to GPU)
      TYPE      =data type
      VARIABLE  =variable name
      BRACKETS  =[...] determines which GPU array is chosen
      DIMENISONS=number of dimensions
      SIZE      = width* height*...*/
#define OPEN_CL_ALLOCATE(TYPE,VARIABLE,BRACKETS,DIMENSIONS,SIZE)\
{\
    /*store arguments*/\
  VARIABLE##__OpenCLDimensions=DIMENSIONS;\
  VARIABLE##__OpenCLSize      =SIZE;\
\
    /*allocate*/\
  glGenBuffers(1,&VARIABLE##__OpenGL BRACKETS);\
\
     /*copy from CPU to GPU*/\
   CPU_2_GPU(TYPE,VARIABLE,BRACKETS)\
\
    /*set OpenCL reference to OpenGL buffer (must come after CPU_2_GPU(...))*/\
  VARIABLE##__OpenCL BRACKETS=clCreateFromGLBuffer(openCL,CL_MEM_READ_WRITE,VARIABLE##__OpenGL BRACKETS,NULL);\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*deallocate OpenCL array on GPU
      VARIABLE=variable name
      BRACKETS=[...] determines which GPU array is chosen*/
#define OPEN_CL_DEALLOCATE(VARIABLE,BRACKETS)\
{\
    /*delete OpenGL array*/\
  glBindBuffer(GL_ARRAY_BUFFER,VARIABLE##__OpenGL BRACKETS);\
    glDeleteBuffers(1,&VARIABLE##__OpenGL BRACKETS);\
  glBindBuffer(GL_ARRAY_BUFFER,0);\
\
    /*delete OpenCL array*/\
  clReleaseMemObject(VARIABLE##__OpenCL BRACKETS);\
}\

//#####################################################################################################################################################################################################

  /*copy OpenCL array from CPU to GPU (with OpenCL access disabled)
      TYPE    =data type
      VARIABLE=variable name
      BRACKETS=[...] determines which GPU array is chosen*/
#define CPU_2_GPU(TYPE,VARIABLE,BRACKETS)\
{\
    /*copy to OpenGL buffer*/\
  glBindBuffer(GL_ARRAY_BUFFER,VARIABLE##__OpenGL BRACKETS);\
    glBufferData(GL_ARRAY_BUFFER,sizeof(TYPE)*VARIABLE##__OpenCLSize,VARIABLE BRACKETS,GL_DYNAMIC_DRAW);\
  glBindBuffer(GL_ARRAY_BUFFER,0);\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*copy OpenCL array from GPU to CPU (with OpenCL access disabled)
      TYPE    =data type
      VARIABLE=variable name
      BRACKETS=[...] determines which GPU array is chosen*/
#define GPU_2_CPU(TYPE,VARIABLE,BRACKETS)\
{\
  OPEN_GL_2_OPEN_CL(VARIABLE,BRACKETS)\
    clEnqueueReadBuffer(openCLCommands,VARIABLE##__OpenCL BRACKETS,CL_FALSE,0,sizeof(TYPE)*VARIABLE##__OpenCLSize,VARIABLE BRACKETS,0,NULL,NULL);\
  OPEN_CL_2_OPEN_GL(VARIABLE,BRACKETS)\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*copy OpenCL array from CPU to GPU with OpenCL access enabled (slower than CPU_2_GPU)
      TYPE    =data type
      BRACKETS=[...] determines which GPU array is chosen
      VARIABLE=variable name*/
#define CPU_2_GPU_OPEN_CL(TYPE,VARIABLE,BRACKETS)\
{\
    /*copy to OpenGL buffer*/\
  OPEN_CL_2_OPEN_GL(VARIABLE,BRACKETS)\
  glBindBuffer(GL_ARRAY_BUFFER,VARIABLE##__OpenGL BRACKETS);\
    glBufferData(GL_ARRAY_BUFFER,sizeof(TYPE)*VARIABLE##__OpenCLSize,VARIABLE BRACKETS,GL_DYNAMIC_DRAW);\
  glBindBuffer(GL_ARRAY_BUFFER,0);\
  OPEN_GL_2_OPEN_CL(VARIABLE,BRACKETS)\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*copy OpenCL array from GPU to CPU with OpenCL access enabled (faster than GPU_2_CPU)
      TYPE    =data type
      VARIABLE=variable name
      BRACKETS=[...] determines which GPU array is chosen*/
#define GPU_2_CPU_OPEN_CL(TYPE,VARIABLE,BRACKETS)\
{\
  clEnqueueReadBuffer(openCLCommands,VARIABLE##__OpenCL BRACKETS,CL_FALSE,0,sizeof(TYPE)*VARIABLE##__OpenCLSize,VARIABLE BRACKETS,0,NULL,NULL);\
  clFinish(openCLCommands);\
}

//#####################################################################################################################################################################################################

  /*enable OpenCL access
      VARIABLE=variable name
      BRACKETS=[...] determines which GPU array is chosen*/
#define OPEN_GL_2_OPEN_CL(VARIABLE,BRACKETS)\
{\
  glFinish();\
  clEnqueueAcquireGLObjects(openCLCommands,1,&VARIABLE##__OpenCL BRACKETS,0,NULL,NULL);\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*disable OpenCL access
      VARIABLE=variable name
      BRACKETS=[...] determines which GPU array is chosen*/
#define OPEN_CL_2_OPEN_GL(VARIABLE,BRACKETS)\
{\
  clEnqueueReleaseGLObjects(openCLCommands,1,&VARIABLE##__OpenCL BRACKETS,0,NULL,NULL);\
  clFinish(openCLCommands);\
}

//#####################################################################################################################################################################################################

  /*execute OpenCL kernel
      FUNCTION    =kernel
      VARIABLE_...=arguments of kernel function (VARIABLE_1 must be OpenCL GPU array and determines the grid dimensions)
      BRACKETS_...=[...] determines which OpenCL GPU array is chosen*/
#if CARRIER==0
  #define OPEN_CL_EXECUTE_1(FUNCTION,VARIABLE_1,BRACKETS_1)\
  {\
      /*execute kernel*/\
    clSetKernelArg(FUNCTION,0,sizeof(VARIABLE_1 BRACKETS_1),&VARIABLE_1 BRACKETS_1);\
    size_t dimensions[]={PARTICLES};\
    cl_int result=clEnqueueNDRangeKernel(openCLCommands,FUNCTION,VARIABLE_1##Dimensions,NULL,dimensions,NULL,0,NULL,NULL);\
  \
    ERROR_CODES
#elif CARRIER==1
  #define OPEN_CL_EXECUTE_1(FUNCTION,VARIABLE_1,BRACKETS_1)\
  {\
      /*execute kernel*/\
    clSetKernelArg(FUNCTION,0,sizeof(VARIABLE_1 BRACKETS_1),&VARIABLE_1 BRACKETS_1);\
    size_t dimensions[]={XS,YS,ZS};\
    cl_int result=clEnqueueNDRangeKernel(openCLCommands,FUNCTION,VARIABLE_1##Dimensions,NULL,dimensions,NULL,0,NULL,NULL);\
  \
    ERROR_CODES
#elif CARRIER==2
  #define OPEN_CL_EXECUTE_1(FUNCTION,VARIABLE_1,BRACKETS_1)\
  {\
      /*execute kernel*/\
    clSetKernelArg(FUNCTION,0,sizeof(VARIABLE_1 BRACKETS_1),&VARIABLE_1 BRACKETS_1);\
    size_t dimensions[]={VARIABLE_1##Size};\
    cl_int result=clEnqueueNDRangeKernel(openCLCommands,FUNCTION,VARIABLE_1##Dimensions,NULL,dimensions,NULL,0,NULL,NULL);\
  \
    ERROR_CODES
#endif
#define ERROR_CODES\
    /*error codes*/\
  if (result!=0)\
  {\
    RED\
      switch(result)\
      {\
        case CL_INVALID_PROGRAM_EXECUTABLE:\
          cout<<"  Error: Invalid program executable.";\
        break;\
        case CL_INVALID_KERNEL:\
          cout<<"  Error: Invalid kernel (line "<<__LINE__<<").";\
        break;\
        case CL_INVALID_KERNEL_ARGS:\
          cout<<"  Error: Invalid kernel arguments (line "<<__LINE__<<").";\
        break;\
        case CL_OUT_OF_RESOURCES:\
          cout<<"  Error: Out of resources.";\
        break;\
        case CL_OUT_OF_HOST_MEMORY:\
          cout<<"  Error: Insifficient host memory.";\
        break;\
        default:\
          cout<<"  Error: Unkown error.";\
        break;\
      }\
      N N leave();\
    DEFAULT\
  }\
}
#define OPEN_CL_EXECUTE_2(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2)\
{\
  clSetKernelArg(FUNCTION,1,sizeof(VARIABLE_2 BRACKETS_2),&VARIABLE_2 BRACKETS_2);\
  OPEN_CL_EXECUTE_1(FUNCTION,VARIABLE_1,BRACKETS_1)\
}
#define OPEN_CL_EXECUTE_3(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3)\
{\
  clSetKernelArg(FUNCTION,2,sizeof(VARIABLE_3 BRACKETS_3),&VARIABLE_3 BRACKETS_3);\
  OPEN_CL_EXECUTE_2(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2)\
}
#define OPEN_CL_EXECUTE_4(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4)\
{\
  clSetKernelArg(FUNCTION,3,sizeof(VARIABLE_4 BRACKETS_4),&VARIABLE_4 BRACKETS_4);\
  OPEN_CL_EXECUTE_3(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3)\
}
#define OPEN_CL_EXECUTE_5(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5)\
{\
  clSetKernelArg(FUNCTION,4,sizeof(VARIABLE_5 BRACKETS_5),&VARIABLE_5 BRACKETS_5);\
  OPEN_CL_EXECUTE_4(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4)\
}
#define OPEN_CL_EXECUTE_6(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6)\
{\
  clSetKernelArg(FUNCTION,5,sizeof(VARIABLE_6 BRACKETS_6),&VARIABLE_6 BRACKETS_6);\
  OPEN_CL_EXECUTE_5(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5)\
}
#define OPEN_CL_EXECUTE_7(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7)\
{\
  clSetKernelArg(FUNCTION,6,sizeof(VARIABLE_7 BRACKETS_7),&VARIABLE_7 BRACKETS_7);\
  OPEN_CL_EXECUTE_6(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6)\
}
#define OPEN_CL_EXECUTE_8(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                   VARIABLE_8,BRACKETS_8)\
{\
  clSetKernelArg(FUNCTION,7,sizeof(VARIABLE_8 BRACKETS_8),&VARIABLE_8 BRACKETS_8);\
  OPEN_CL_EXECUTE_7(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7)\
}
#define OPEN_CL_EXECUTE_9(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                   VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9)\
{\
  clSetKernelArg(FUNCTION,8,sizeof(VARIABLE_9 BRACKETS_9),&VARIABLE_9 BRACKETS_9);\
  OPEN_CL_EXECUTE_8(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                             VARIABLE_8,BRACKETS_8)\
}
#define OPEN_CL_EXECUTE_10(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10)\
{\
  clSetKernelArg(FUNCTION,9,sizeof(VARIABLE_10 BRACKETS_10),&VARIABLE_10 BRACKETS_10);\
  OPEN_CL_EXECUTE_9(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                             VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9)\
}
#define OPEN_CL_EXECUTE_11(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11)\
{\
  clSetKernelArg(FUNCTION,10,sizeof(VARIABLE_11 BRACKETS_11),&VARIABLE_11 BRACKETS_11);\
  OPEN_CL_EXECUTE_10(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10)\
}
#define OPEN_CL_EXECUTE_12(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12)\
{\
  clSetKernelArg(FUNCTION,11,sizeof(VARIABLE_12 BRACKETS_12),&VARIABLE_12 BRACKETS_12);\
  OPEN_CL_EXECUTE_11(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11)\
}
#define OPEN_CL_EXECUTE_13(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13)\
{\
  clSetKernelArg(FUNCTION,12,sizeof(VARIABLE_13 BRACKETS_13),&VARIABLE_13 BRACKETS_13);\
  OPEN_CL_EXECUTE_12(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12)\
}
#define OPEN_CL_EXECUTE_14(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,\
                                    VARIABLE_14,BRACKETS_14)\
{\
  clSetKernelArg(FUNCTION,13,sizeof(VARIABLE_14 BRACKETS_14),&VARIABLE_14 BRACKETS_14);\
  OPEN_CL_EXECUTE_13(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13)\
}
#define OPEN_CL_EXECUTE_15(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,\
                                    VARIABLE_14,BRACKETS_14,VARIABLE_15,BRACKETS_15)\
{\
  clSetKernelArg(FUNCTION,14,sizeof(VARIABLE_15 BRACKETS_15),&VARIABLE_15 BRACKETS_15);\
  OPEN_CL_EXECUTE_14(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,VARIABLE_14,BRACKETS_14)\
}
#define OPEN_CL_EXECUTE_16(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,\
                                    VARIABLE_14,BRACKETS_14,VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16)\
{\
  clSetKernelArg(FUNCTION,15,sizeof(VARIABLE_16 BRACKETS_16),&VARIABLE_16 BRACKETS_16);\
  OPEN_CL_EXECUTE_15(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,VARIABLE_14,BRACKETS_14,\
                              VARIABLE_15,BRACKETS_15)\
}
#define OPEN_CL_EXECUTE_17(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,\
                                    VARIABLE_14,BRACKETS_14,VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17)\
{\
  clSetKernelArg(FUNCTION,16,sizeof(VARIABLE_17 BRACKETS_17),&VARIABLE_17 BRACKETS_17);\
  OPEN_CL_EXECUTE_16(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,VARIABLE_14,BRACKETS_14,\
                              VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16)\
}
#define OPEN_CL_EXECUTE_18(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,\
                                    VARIABLE_14,BRACKETS_14,VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18)\
{\
  clSetKernelArg(FUNCTION,17,sizeof(VARIABLE_18 BRACKETS_18),&VARIABLE_18 BRACKETS_18);\
  OPEN_CL_EXECUTE_17(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,VARIABLE_14,BRACKETS_14,\
                              VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17)\
}
#define OPEN_CL_EXECUTE_19(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,\
                                    VARIABLE_14,BRACKETS_14,VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19)\
{\
  clSetKernelArg(FUNCTION,18,sizeof(VARIABLE_19 BRACKETS_19),&VARIABLE_19 BRACKETS_19);\
  OPEN_CL_EXECUTE_18(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,VARIABLE_14,BRACKETS_14,\
                              VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18)\
}
#define OPEN_CL_EXECUTE_20(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,\
                                    VARIABLE_14,BRACKETS_14,VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,\
                                    VARIABLE_20,BRACKETS_20)\
{\
  clSetKernelArg(FUNCTION,19,sizeof(VARIABLE_20 BRACKETS_20),&VARIABLE_20 BRACKETS_20);\
  OPEN_CL_EXECUTE_19(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,VARIABLE_14,BRACKETS_14,\
                              VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19)\
}
#define OPEN_CL_EXECUTE_21(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,\
                                    VARIABLE_14,BRACKETS_14,VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,\
                                    VARIABLE_20,BRACKETS_20,VARIABLE_21,BRACKETS_21)\
{\
  clSetKernelArg(FUNCTION,20,sizeof(VARIABLE_21 BRACKETS_21),&VARIABLE_21 BRACKETS_21);\
  OPEN_CL_EXECUTE_20(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,VARIABLE_14,BRACKETS_14,\
                              VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,VARIABLE_20,BRACKETS_20)\
}
#define OPEN_CL_EXECUTE_22(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,\
                                    VARIABLE_14,BRACKETS_14,VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,\
                                    VARIABLE_20,BRACKETS_20,VARIABLE_21,BRACKETS_21,VARIABLE_22,BRACKETS_22)\
{\
  clSetKernelArg(FUNCTION,21,sizeof(VARIABLE_22 BRACKETS_22),&VARIABLE_22 BRACKETS_22);\
  OPEN_CL_EXECUTE_21(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,VARIABLE_14,BRACKETS_14,\
                              VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,VARIABLE_20,BRACKETS_20,VARIABLE_21,BRACKETS_21)\
}
#define OPEN_CL_EXECUTE_23(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,\
                                    VARIABLE_14,BRACKETS_14,VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,\
                                    VARIABLE_20,BRACKETS_20,VARIABLE_21,BRACKETS_21,VARIABLE_22,BRACKETS_22,VARIABLE_23,BRACKETS_23)\
{\
  clSetKernelArg(FUNCTION,22,sizeof(VARIABLE_23 BRACKETS_23),&VARIABLE_23 BRACKETS_23);\
  OPEN_CL_EXECUTE_22(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,VARIABLE_14,BRACKETS_14,\
                              VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,VARIABLE_20,BRACKETS_20,VARIABLE_21,BRACKETS_21,\
                              VARIABLE_22,BRACKETS_22)\
}
#define OPEN_CL_EXECUTE_24(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,\
                                    VARIABLE_14,BRACKETS_14,VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,\
                                    VARIABLE_20,BRACKETS_20,VARIABLE_21,BRACKETS_21,VARIABLE_22,BRACKETS_22,VARIABLE_23,BRACKETS_23,VARIABLE_24,BRACKETS_24)\
{\
  clSetKernelArg(FUNCTION,23,sizeof(VARIABLE_24 BRACKETS_24),&VARIABLE_24 BRACKETS_24);\
  OPEN_CL_EXECUTE_23(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,VARIABLE_14,BRACKETS_14,\
                              VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,VARIABLE_20,BRACKETS_20,VARIABLE_21,BRACKETS_21,\
                              VARIABLE_22,BRACKETS_22,VARIABLE_23,BRACKETS_23)\
}
#define OPEN_CL_EXECUTE_25(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,\
                                    VARIABLE_14,BRACKETS_14,VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,\
                                    VARIABLE_20,BRACKETS_20,VARIABLE_21,BRACKETS_21,VARIABLE_22,BRACKETS_22,VARIABLE_23,BRACKETS_23,VARIABLE_24,BRACKETS_24,VARIABLE_25,BRACKETS_25)\
{\
  clSetKernelArg(FUNCTION,24,sizeof(VARIABLE_25 BRACKETS_25),&VARIABLE_25 BRACKETS_25);\
  OPEN_CL_EXECUTE_24(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,VARIABLE_14,BRACKETS_14,\
                              VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,VARIABLE_20,BRACKETS_20,VARIABLE_21,BRACKETS_21,\
                              VARIABLE_22,BRACKETS_22,VARIABLE_23,BRACKETS_23,VARIABLE_24,BRACKETS_24)\
}
#define OPEN_CL_EXECUTE_26(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,\
                                    VARIABLE_14,BRACKETS_14,VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,\
                                    VARIABLE_20,BRACKETS_20,VARIABLE_21,BRACKETS_21,VARIABLE_22,BRACKETS_22,VARIABLE_23,BRACKETS_23,VARIABLE_24,BRACKETS_24,VARIABLE_25,BRACKETS_25,\
                                    VARIABLE_26,BRACKETS_26)\
{\
  clSetKernelArg(FUNCTION,25,sizeof(VARIABLE_26 BRACKETS_26),&VARIABLE_26 BRACKETS_26);\
  OPEN_CL_EXECUTE_25(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,VARIABLE_14,BRACKETS_14,\
                              VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,VARIABLE_20,BRACKETS_20,VARIABLE_21,BRACKETS_21,\
                              VARIABLE_22,BRACKETS_22,VARIABLE_23,BRACKETS_23,VARIABLE_24,BRACKETS_24,VARIABLE_25,BRACKETS_25)\
}
#define OPEN_CL_EXECUTE_27(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,\
                                    VARIABLE_14,BRACKETS_14,VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,\
                                    VARIABLE_20,BRACKETS_20,VARIABLE_21,BRACKETS_21,VARIABLE_22,BRACKETS_22,VARIABLE_23,BRACKETS_23,VARIABLE_24,BRACKETS_24,VARIABLE_25,BRACKETS_25,\
                                    VARIABLE_26,BRACKETS_26,VARIABLE_27,BRACKETS_27)\
{\
  clSetKernelArg(FUNCTION,26,sizeof(VARIABLE_27 BRACKETS_27),&VARIABLE_27 BRACKETS_27);\
  OPEN_CL_EXECUTE_26(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,VARIABLE_14,BRACKETS_14,\
                              VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,VARIABLE_20,BRACKETS_20,VARIABLE_21,BRACKETS_21,\
                              VARIABLE_22,BRACKETS_22,VARIABLE_23,BRACKETS_23,VARIABLE_24,BRACKETS_24,VARIABLE_25,BRACKETS_25,VARIABLE_26,BRACKETS_26)\
}
#define OPEN_CL_EXECUTE_28(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,\
                                    VARIABLE_14,BRACKETS_14,VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,\
                                    VARIABLE_20,BRACKETS_20,VARIABLE_21,BRACKETS_21,VARIABLE_22,BRACKETS_22,VARIABLE_23,BRACKETS_23,VARIABLE_24,BRACKETS_24,VARIABLE_25,BRACKETS_25,\
                                    VARIABLE_26,BRACKETS_26,VARIABLE_27,BRACKETS_27,VARIABLE_28,BRACKETS_28)\
{\
  clSetKernelArg(FUNCTION,27,sizeof(VARIABLE_28 BRACKETS_28),&VARIABLE_28 BRACKETS_28);\
  OPEN_CL_EXECUTE_27(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,VARIABLE_14,BRACKETS_14,\
                              VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,VARIABLE_20,BRACKETS_20,VARIABLE_21,BRACKETS_21,\
                              VARIABLE_22,BRACKETS_22,VARIABLE_23,BRACKETS_23,VARIABLE_24,BRACKETS_24,VARIABLE_25,BRACKETS_25,VARIABLE_26,BRACKETS_26,VARIABLE_27,BRACKETS_27)\
}
#define OPEN_CL_EXECUTE_29(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                                    VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,\
                                    VARIABLE_14,BRACKETS_14,VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,\
                                    VARIABLE_20,BRACKETS_20,VARIABLE_21,BRACKETS_21,VARIABLE_22,BRACKETS_22,VARIABLE_23,BRACKETS_23,VARIABLE_24,BRACKETS_24,VARIABLE_25,BRACKETS_25,\
                                    VARIABLE_26,BRACKETS_26,VARIABLE_27,BRACKETS_27,VARIABLE_28,BRACKETS_28,VARIABLE_29,BRACKETS_29)\
{\
  clSetKernelArg(FUNCTION,28,sizeof(VARIABLE_29 BRACKETS_29),&VARIABLE_29 BRACKETS_29);\
  OPEN_CL_EXECUTE_28(FUNCTION,VARIABLE_1,BRACKETS_1,VARIABLE_2,BRACKETS_2,VARIABLE_3,BRACKETS_3,VARIABLE_4,BRACKETS_4,VARIABLE_5,BRACKETS_5,VARIABLE_6,BRACKETS_6,VARIABLE_7,BRACKETS_7,\
                              VARIABLE_8,BRACKETS_8,VARIABLE_9,BRACKETS_9,VARIABLE_10,BRACKETS_10,VARIABLE_11,BRACKETS_11,VARIABLE_12,BRACKETS_12,VARIABLE_13,BRACKETS_13,VARIABLE_14,BRACKETS_14,\
                              VARIABLE_15,BRACKETS_15,VARIABLE_16,BRACKETS_16,VARIABLE_17,BRACKETS_17,VARIABLE_18,BRACKETS_18,VARIABLE_19,BRACKETS_19,VARIABLE_20,BRACKETS_20,VARIABLE_21,BRACKETS_21,\
                              VARIABLE_22,BRACKETS_22,VARIABLE_23,BRACKETS_23,VARIABLE_24,BRACKETS_24,VARIABLE_25,BRACKETS_25,VARIABLE_26,BRACKETS_26,VARIABLE_27,BRACKETS_27,VARIABLE_28,BRACKETS_28)\
}

//#####################################################################################################################################################################################################

  /*create OpenCL kernel
      KERNEL     =kernel
      KERNEL_NAME=kernel name*/
#define OPEN_CL_CREATE_KERNEL(KERNEL,KERNEL_NAME)\
  KERNEL=clCreateKernel(openCLProgram,KERNEL_NAME,NULL);

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*destroy OpenCL kernel
      KERNEL=kernel*/
#define OPEN_CL_DESTROY_KERNEL(KERNEL)\
  clReleaseKernel(KERNEL);

//#####################################################################################################################################################################################################

  //begin OpenCL kernel
#define OPEN_CL_BEGIN \
"{\n"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel using only the current grid point
#define OPEN_CL_BEGIN_0_1D \
"{\n"\
"  unsigned int gPosition=get_global_id(0);\n"
#define OPEN_CL_BEGIN_0_2D \
"{\n"\
"  unsigned int gPosition=get_global_id(0)+get_global_id(1)*get_global_size(0);\n"
#define OPEN_CL_BEGIN_0_3D \
"{\n"\
"  unsigned int gPosition=get_global_id(0)+(get_global_id(1)+get_global_id(2)*get_global_size(1))*get_global_size(0);\n"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel using the current grid point and its first neighbors in one dimension
#define OPEN_CL_BEGIN_1_1D \
"{\n"\
"  unsigned int gPosition=get_global_id(0),\n"\
"								sizeX    =get_global_size(0),\n"\
"               gXM1     =gPosition-1,\n"\
"               gXP1     =gPosition+1;\n"\
"	 if (gPosition==0      ) gXM1+=sizeX;\n"\
"	 if (gPosition==sizeX-1) gXP1-=sizeX;\n"
#define OPEN_CL_BEGIN_1_2D \
"{\n"\
"  unsigned int gX       =get_global_id(0),\n"\
"								gY       =get_global_id(1),\n"\
"								sizeX    =get_global_size(0),\n"\
"								sizeY    =get_global_size(1),\n"\
"							  sizeXY   =sizeX*sizeY,\n"\
"							  gPosition=gX+gY*sizeX,\n"\
"               gXM1Y    =gPosition-1,\n"\
"               gXP1Y    =gPosition+1,\n"\
"               gXYM1    =gPosition-sizeX,\n"\
"               gXYP1    =gPosition+sizeX;\n"\
"	 if (gX==0      ) gXM1Y+=sizeX;\n"\
"	 if (gX==sizeX-1) gXP1Y-=sizeX;\n"\
"	 if (gY==0      ) gXYM1+=sizeXY;\n"\
"	 if (gY==sizeY-1) gXYP1-=sizeXY;\n"
#define OPEN_CL_BEGIN_1_3D \
"{\n"\
"  unsigned int gX       =get_global_id(0),\n"\
"								gY       =get_global_id(1),\n"\
"								gZ       =get_global_id(2),\n"\
"								sizeX    =get_global_size(0),\n"\
"								sizeY    =get_global_size(1),\n"\
"								sizeZ    =get_global_size(2),\n"\
"							  sizeXY   =sizeX *sizeY,\n"\
"							  sizeXYZ  =sizeXY*sizeZ,\n"\
"							  gPosition=gX+(gY+gZ*sizeY)*sizeX,\n"\
"               gXM1YZ   =gPosition-1,\n"\
"               gXP1YZ   =gPosition+1,\n"\
"               gXYM1Z   =gPosition-sizeX,\n"\
"               gXYP1Z   =gPosition+sizeX,\n"\
"               gXYZM1   =gPosition-sizeXY,\n"\
"               gXYZP1   =gPosition+sizeXY;\n"\
"	 if (gX==0      ) gXM1YZ+=sizeX;\n"\
"	 if (gX==sizeX-1) gXP1YZ-=sizeX;\n"\
"	 if (gY==0      ) gXYM1Z+=sizeXY;\n"\
"	 if (gY==sizeY-1) gXYP1Z-=sizeXY;\n"\
"	 if (gZ==0      ) gXYZM1+=sizeXYZ;\n"\
"	 if (gZ==sizeZ-1) gXYZP1-=sizeXYZ;\n"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel using the current grid point and its second neighbors in one dimension
#define OPEN_CL_BEGIN_2_1D \
"{\n"\
"  unsigned int gPosition=get_global_id(0),\n"\
"								sizeX    =get_global_size(0),\n"\
"               gXM2     =gPosition-2,\n"\
"               gXP2     =gPosition+2;\n"\
"	 if (gPosition<=1      ) gXM2+=sizeX;\n"\
"	 if (gPosition>=sizeX-2) gXP2-=sizeX;\n"
#define OPEN_CL_BEGIN_2_2D \
"{\n"\
"  unsigned int gX       =get_global_id(0),\n"\
"								gY       =get_global_id(1),\n"\
"								sizeX    =get_global_size(0),\n"\
"								sizeY    =get_global_size(1),\n"\
"							  sizeXY   =sizeX*sizeY,\n"\
"							  gPosition=gX+gY*sizeX,\n"\
"               gXM2Y    =gPosition-2,\n"\
"               gXP2Y    =gPosition+2,\n"\
"               gXYM2    =gPosition-2*sizeX,\n"\
"               gXYP2    =gPosition+2*sizeX;\n"\
"	 if (gX<=1      ) gXM2Y+=sizeX;\n"\
"	 if (gX>=sizeX-2) gXP2Y-=sizeX;\n"\
"	 if (gY<=1      ) gXYM2+=sizeXY;\n"\
"	 if (gY>=sizeY-2) gXYP2-=sizeXY;\n"
#define OPEN_CL_BEGIN_2_3D \
"{\n"\
"  unsigned int gX       =get_global_id(0),\n"\
"								gY       =get_global_id(1),\n"\
"								gZ       =get_global_id(2),\n"\
"								sizeX    =get_global_size(0),\n"\
"								sizeY    =get_global_size(1),\n"\
"								sizeZ    =get_global_size(2),\n"\
"							  sizeXY   =sizeX *sizeY,\n"\
"							  sizeXYZ  =sizeXY*sizeZ,\n"\
"							  gPosition=gX+(gY+gZ*sizeY)*sizeX,\n"\
"               gXM2YZ   =gPosition-2,\n"\
"               gXP2YZ   =gPosition+2,\n"\
"               gXYM2Z   =gPosition-2*sizeX,\n"\
"               gXYP2Z   =gPosition+2*sizeX,\n"\
"               gXYZM2   =gPosition-2*sizeXY,\n"\
"               gXYZP2   =gPosition+2*sizeXY;\n"\
"	 if (gX<=1      ) gXM2YZ+=sizeX;\n"\
"	 if (gX>=sizeX-2) gXP2YZ-=sizeX;\n"\
"	 if (gY<=1      ) gXYM2Z+=sizeXY;\n"\
"	 if (gY>=sizeY-2) gXYP2Z-=sizeXY;\n"\
"	 if (gZ<=1      ) gXYZM2+=sizeXYZ;\n"\
"	 if (gZ>=sizeZ-2) gXYZP2-=sizeXYZ;\n"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel using the current grid point and its first neighbors in two dimensions (note that OPEN_CL_BEGIN_11_1D=OPEN_CL_BEGIN_1_1D)
#define OPEN_CL_BEGIN_11_2D \
"{\n"\
"  unsigned int gX       =get_global_id(0),\n"\
"								gY       =get_global_id(1),\n"\
"								sizeX    =get_global_size(0),\n"\
"								sizeY    =get_global_size(1),\n"\
"							  sizeXY   =sizeX*sizeY,\n"\
"							  gPosition=gX+gY*sizeX,\n"\
"               gXM1Y    =gPosition-1,\n"\
"               gXP1Y    =gPosition+1,\n"\
"               gXYM1    =gPosition-sizeX,\n"\
"               gXYP1    =gPosition+sizeX,\n"\
"               gXM1YM1  =gXYM1-1,\n"\
"               gXP1YM1  =gXYM1+1,\n"\
"               gXM1YP1  =gXYP1-1,\n"\
"               gXP1YP1  =gXYP1+1;\n"\
"	 if (gX==0)\n"\
"  {\n"\
"    gXM1Y  +=sizeX;\n"\
"    gXM1YM1+=sizeX;\n"\
"    gXM1YP1+=sizeX;\n"\
"  }\n"\
"	 if (gX==sizeX-1)\n"\
"  {\n"\
"    gXP1Y  -=sizeX;\n"\
"    gXP1YM1-=sizeX;\n"\
"    gXP1YP1-=sizeX;\n"\
"  }\n"\
"	 if (gY==0)\n"\
"  {\n"\
"    gXYM1  +=sizeXY;\n"\
"    gXM1YM1+=sizeXY;\n"\
"    gXP1YM1+=sizeXY;\n"\
"  }\n"\
"	 if (gY==sizeY-1)\n"\
"  {\n"\
"    gXYP1  -=sizeXY;\n"\
"    gXM1YP1-=sizeXY;\n"\
"    gXP1YP1-=sizeXY;\n"\
"  }\n"
#define OPEN_CL_BEGIN_11_3D \
"{\n"\
"  unsigned int gX       =get_global_id(0),\n"\
"								gY       =get_global_id(1),\n"\
"								gZ       =get_global_id(2),\n"\
"								sizeX    =get_global_size(0),\n"\
"								sizeY    =get_global_size(1),\n"\
"								sizeZ    =get_global_size(2),\n"\
"							  sizeXY   =sizeX *sizeY,\n"\
"							  sizeXYZ  =sizeXY*sizeZ,\n"\
"							  gPosition=gX+(gY+gZ*sizeY)*sizeX,\n"\
"               gXM1YZ   =gPosition-1,\n"\
"               gXP1YZ   =gPosition+1,\n"\
"               gXYM1Z   =gPosition-sizeX,\n"\
"               gXYP1Z   =gPosition+sizeX,\n"\
"               gXYZM1   =gPosition-sizeXY,\n"\
"               gXYZP1   =gPosition+sizeXY,\n"\
"               gXM1YM1Z =gXYM1Z-1,\n"\
"               gXP1YM1Z =gXYM1Z+1,\n"\
"               gXM1YP1Z =gXYP1Z-1,\n"\
"               gXP1YP1Z =gXYP1Z+1,\n"\
"               gXM1YZM1 =gXYZM1-1,\n"\
"               gXP1YZM1 =gXYZM1+1,\n"\
"               gXM1YZP1 =gXYZP1-1,\n"\
"               gXP1YZP1 =gXYZP1+1,\n"\
"               gXYM1ZM1 =gXYZM1-sizeX,\n"\
"               gXYP1ZM1 =gXYZM1+sizeX,\n"\
"               gXYM1ZP1 =gXYZP1-sizeX,\n"\
"               gXYP1ZP1 =gXYZP1+sizeX;\n"\
"	 if (gX==0)\n"\
"  {\n"\
"    gXM1YZ  +=sizeX;\n"\
"    gXM1YM1Z+=sizeX;\n"\
"    gXM1YP1Z+=sizeX;\n"\
"    gXM1YZM1+=sizeX;\n"\
"    gXM1YZP1+=sizeX;\n"\
"  }\n"\
"	 if (gX==sizeX-1)\n"\
"  {\n"\
"    gXP1YZ  -=sizeX;\n"\
"    gXP1YM1Z-=sizeX;\n"\
"    gXP1YP1Z-=sizeX;\n"\
"    gXP1YZM1-=sizeX;\n"\
"    gXP1YZP1-=sizeX;\n"\
"  }\n"\
"	 if (gY==0)\n"\
"  {\n"\
"    gXYM1Z  +=sizeXY;\n"\
"    gXM1YM1Z+=sizeXY;\n"\
"    gXP1YM1Z+=sizeXY;\n"\
"    gXYM1ZM1+=sizeXY;\n"\
"    gXYM1ZP1+=sizeXY;\n"\
"  }\n"\
"	 if (gY==sizeY-1)\n"\
"  {\n"\
"    gXYP1Z  -=sizeXY;\n"\
"    gXM1YP1Z-=sizeXY;\n"\
"    gXP1YP1Z-=sizeXY;\n"\
"    gXYP1ZM1-=sizeXY;\n"\
"    gXYP1ZP1-=sizeXY;\n"\
"  }\n"\
"	 if (gZ==0)\n"\
"  {\n"\
"    gXYZM1  +=sizeXYZ;\n"\
"    gXM1YZM1+=sizeXYZ;\n"\
"    gXP1YZM1+=sizeXYZ;\n"\
"    gXYM1ZM1+=sizeXYZ;\n"\
"    gXYP1ZM1+=sizeXYZ;\n"\
"  }\n"\
"	 if (gZ==sizeZ-1)\n"\
"  {\n"\
"    gXYZP1  -=sizeXYZ;\n"\
"    gXM1YZP1-=sizeXYZ;\n"\
"    gXP1YZP1-=sizeXYZ;\n"\
"    gXYM1ZP1-=sizeXYZ;\n"\
"    gXYP1ZP1-=sizeXYZ;\n"\
"  }\n"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel using the current grid point and its first and second neighbors in one dimension
#define OPEN_CL_BEGIN_12_1D \
"{\n"\
"  unsigned int gPosition=get_global_id(0),\n"\
"								sizeX    =get_global_size(0),\n"\
"               gXM1     =gPosition-1,\n"\
"               gXP1     =gPosition+1,\n"\
"               gXM2     =gXM1-1,\n"\
"               gXP2     =gXP1+1;\n"\
"	 if (gPosition<=1)\n"\
"  {\n"\
"	   if (gPosition==0)       gXM1+=sizeX;\n"\
"                            gXM2+=sizeX;\n"\
"  }\n"\
"	 if (gPosition>=sizeX-2)\n"\
"  {\n"\
"	   if (gPosition==sizeX-1) gXP1-=sizeX;\n"\
"                            gXP2-=sizeX;\n"\
"  }\n"
#define OPEN_CL_BEGIN_12_2D \
"{\n"\
"  unsigned int gX       =get_global_id(0),\n"\
"								gY       =get_global_id(1),\n"\
"								sizeX    =get_global_size(0),\n"\
"								sizeY    =get_global_size(1),\n"\
"							  sizeXY   =sizeX*sizeY,\n"\
"							  gPosition=gX+gY*sizeX,\n"\
"               gXM1Y    =gPosition-1,\n"\
"               gXP1Y    =gPosition+1,\n"\
"               gXYM1    =gPosition-sizeX,\n"\
"               gXYP1    =gPosition+sizeX,\n"\
"               gXM2Y    =gXM1Y-1,\n"\
"               gXP2Y    =gXP1Y+1,\n"\
"               gXYM2    =gXYM1-sizeX,\n"\
"               gXYP2    =gXYP1+sizeX;\n"\
"	 if (gX<=1)\n"\
"  {\n"\
"	   if (gX==0)       gXM1Y+=sizeX;\n"\
"                     gXM2Y+=sizeX;\n"\
"  }\n"\
"	 if (gX>=sizeX-2)\n"\
"  {\n"\
"	   if (gX==sizeX-1) gXP1Y-=sizeX;\n"\
"                     gXP2Y-=sizeX;\n"\
"  }\n"\
"	 if (gY<=1)\n"\
"  {\n"\
"	   if (gY==0)       gXYM1+=sizeXY;\n"\
"                     gXYM2+=sizeXY;\n"\
"  }\n"\
"	 if (gY>=sizeY-2)\n"\
"  {\n"\
"	   if (gY==sizeY-1) gXYP1-=sizeXY;\n"\
"                     gXYP2-=sizeXY;\n"\
"  }\n"
#define OPEN_CL_BEGIN_12_3D \
"{\n"\
"  unsigned int gX       =get_global_id(0),\n"\
"								gY       =get_global_id(1),\n"\
"								gZ       =get_global_id(2),\n"\
"								sizeX    =get_global_size(0),\n"\
"								sizeY    =get_global_size(1),\n"\
"								sizeZ    =get_global_size(2),\n"\
"							  sizeXY   =sizeX *sizeY,\n"\
"							  sizeXYZ  =sizeXY*sizeZ,\n"\
"							  gPosition=gX+(gY+gZ*sizeY)*sizeX,\n"\
"               gXM1YZ   =gPosition-1,\n"\
"               gXP1YZ   =gPosition+1,\n"\
"               gXYM1Z   =gPosition-sizeX,\n"\
"               gXYP1Z   =gPosition+sizeX,\n"\
"               gXYZM1   =gPosition-sizeXY,\n"\
"               gXYZP1   =gPosition+sizeXY,\n"\
"               gXM2YZ   =gXM1YZ-1,\n"\
"               gXP2YZ   =gXP1YZ+1,\n"\
"               gXYM2Z   =gXYM1Z-sizeX,\n"\
"               gXYP2Z   =gXYP1Z+sizeX,\n"\
"               gXYZM2   =gXYZM1-sizeXY,\n"\
"               gXYZP2   =gXYZP1+sizeXY;\n"\
"	 if (gX<=1)\n"\
"  {\n"\
"  	 if (gX==0)       gXM1YZ+=sizeX;\n"\
"                     gXM2YZ+=sizeX;\n"\
"  }\n"\
"	 if (gX>=sizeX-2)\n"\
"  {\n"\
"	   if (gX==sizeX-1) gXP1YZ-=sizeX;\n"\
"                     gXP2YZ-=sizeX;\n"\
"  }\n"\
"	 if (gY<=1)\n"\
"  {\n"\
"	   if (gY==0)       gXYM1Z+=sizeXY;\n"\
"                     gXYM2Z+=sizeXY;\n"\
"  }\n"\
"	 if (gY>=sizeY-2)\n"\
"  {\n"\
"	   if (gY==sizeY-1) gXYP1Z-=sizeXY;\n"\
"                     gXYP2Z-=sizeXY;\n"\
"  }\n"\
"	 if (gZ<=1)\n"\
"  {\n"\
"	   if (gZ==0)       gXYZM1+=sizeXYZ;\n"\
"                     gXYZM2+=sizeXYZ;\n"\
"  }\n"\
"	 if (gZ>=sizeZ-2)\n"\
"  {\n"\
"	   if (gZ==sizeZ-1) gXYZP1-=sizeXYZ;\n"\
"                     gXYZP2-=sizeXYZ;\n"\
"  }\n"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel using the current grid point and its first neighbors in two dimensions and second neighbors in one dimension (note that OPEN_CL_BEGIN_112_1D=OPEN_CL_BEGIN_12_1D)
#define OPEN_CL_BEGIN_112_2D \
"{\n"\
"  unsigned int gX       =get_global_id(0),\n"\
"								gY       =get_global_id(1),\n"\
"								sizeX    =get_global_size(0),\n"\
"								sizeY    =get_global_size(1),\n"\
"							  sizeXY   =sizeX*sizeY,\n"\
"							  gPosition=gX+gY*sizeX,\n"\
"               gXM1Y    =gPosition-1,\n"\
"               gXP1Y    =gPosition+1,\n"\
"               gXYM1    =gPosition-sizeX,\n"\
"               gXYP1    =gPosition+sizeX,\n"\
"               gXM1YM1  =gXYM1-1,\n"\
"               gXP1YM1  =gXYM1+1,\n"\
"               gXM1YP1  =gXYP1-1,\n"\
"               gXP1YP1  =gXYP1+1,\n"\
"               gXM2Y    =gXM1Y-1,\n"\
"               gXP2Y    =gXP1Y+1,\n"\
"               gXYM2    =gXYM1-sizeX,\n"\
"               gXYP2    =gXYP1+sizeX;\n"\
"	 if (gX<=1)\n"\
"  {\n"\
"	   if (gX==0)\n"\
"    {\n"\
"   	 gXM1Y  +=sizeX;\n"\
"    	 gXM1YM1+=sizeX;\n"\
"      gXM1YP1+=sizeX;\n"\
"    }\n"\
"      gXM2Y  +=sizeX;\n"\
"  }\n"\
"	 if (gX>=sizeX-2)\n"\
"  {\n"\
"	   if (gX==sizeX-1)\n"\
"    {\n"\
"      gXP1Y  -=sizeX;\n"\
"      gXP1YM1-=sizeX;\n"\
"      gXP1YP1-=sizeX;\n"\
"    }\n"\
"      gXP2Y  -=sizeX;\n"\
"  }\n"\
"	 if (gY<=1)\n"\
"  {\n"\
"	   if (gY==0)\n"\
"    {\n"\
"      gXYM1  +=sizeXY;\n"\
"      gXM1YM1+=sizeXY;\n"\
"      gXP1YM1+=sizeXY;\n"\
"    }\n"\
"      gXYM2  +=sizeXY;\n"\
"  }\n"\
"	 if (gY>=sizeY-2)\n"\
"  {\n"\
"	   if (gY==sizeY-1)\n"\
"    {\n"\
"      gXYP1  -=sizeXY;\n"\
"      gXM1YP1-=sizeXY;\n"\
"      gXP1YP1-=sizeXY;\n"\
"    }\n"\
"      gXYP2  -=sizeXY;\n"\
"  }\n"
#define OPEN_CL_BEGIN_112_3D \
"{\n"\
"  unsigned int gX       =get_global_id(0),\n"\
"								gY       =get_global_id(1),\n"\
"								gZ       =get_global_id(2),\n"\
"								sizeX    =get_global_size(0),\n"\
"								sizeY    =get_global_size(1),\n"\
"								sizeZ    =get_global_size(2),\n"\
"							  sizeXY   =sizeX *sizeY,\n"\
"							  sizeXYZ  =sizeXY*sizeZ,\n"\
"							  gPosition=gX+(gY+gZ*sizeY)*sizeX,\n"\
"               gXM1YZ   =gPosition-1,\n"\
"               gXP1YZ   =gPosition+1,\n"\
"               gXYM1Z   =gPosition-sizeX,\n"\
"               gXYP1Z   =gPosition+sizeX,\n"\
"               gXYZM1   =gPosition-sizeXY,\n"\
"               gXYZP1   =gPosition+sizeXY,\n"\
"               gXM1YM1Z =gXYM1Z-1,\n"\
"               gXP1YM1Z =gXYM1Z+1,\n"\
"               gXM1YP1Z =gXYP1Z-1,\n"\
"               gXP1YP1Z =gXYP1Z+1,\n"\
"               gXM1YZM1 =gXYZM1-1,\n"\
"               gXP1YZM1 =gXYZM1+1,\n"\
"               gXM1YZP1 =gXYZP1-1,\n"\
"               gXP1YZP1 =gXYZP1+1,\n"\
"               gXYM1ZM1 =gXYZM1-sizeX,\n"\
"               gXYP1ZM1 =gXYZM1+sizeX,\n"\
"               gXYM1ZP1 =gXYZP1-sizeX,\n"\
"               gXYP1ZP1 =gXYZP1+sizeX,\n"\
"               gXM2YZ   =gXM1YZ-1,\n"\
"               gXP2YZ   =gXP1YZ+1,\n"\
"               gXYM2Z   =gXYM1Z-sizeX,\n"\
"               gXYP2Z   =gXYP1Z+sizeX,\n"\
"               gXYZM2   =gXYZM1-sizeXY,\n"\
"               gXYZP2   =gXYZP1+sizeXY;\n"\
"	 if (gX<=1)\n"\
"  {\n"\
"	   if (gX==0)\n"\
"    {\n"\
"      gXM1YZ  +=sizeX;\n"\
"      gXM1YM1Z+=sizeX;\n"\
"      gXM1YP1Z+=sizeX;\n"\
"      gXM1YZM1+=sizeX;\n"\
"      gXM1YZP1+=sizeX;\n"\
"    }\n"\
"      gXM2YZ  +=sizeX;\n"\
"  }\n"\
"	 if (gX>=sizeX-2)\n"\
"  {\n"\
"	   if (gX==sizeX-1)\n"\
"    {\n"\
"      gXP1YZ  -=sizeX;\n"\
"      gXP1YM1Z-=sizeX;\n"\
"      gXP1YP1Z-=sizeX;\n"\
"      gXP1YZM1-=sizeX;\n"\
"      gXP1YZP1-=sizeX;\n"\
"    }\n"\
"      gXP2YZ  -=sizeX;\n"\
"  }\n"\
"	 if (gY<=1)\n"\
"  {\n"\
"	   if (gY==0)\n"\
"    {\n"\
"      gXYM1Z  +=sizeXY;\n"\
"      gXM1YM1Z+=sizeXY;\n"\
"      gXP1YM1Z+=sizeXY;\n"\
"      gXYM1ZM1+=sizeXY;\n"\
"      gXYM1ZP1+=sizeXY;\n"\
"    }\n"\
"      gXYM2Z  +=sizeXY;\n"\
"  }\n"\
"	 if (gY>=sizeY-2)\n"\
"  {\n"\
"	   if (gY==sizeY-1)\n"\
"    {\n"\
"      gXYP1Z  -=sizeXY;\n"\
"      gXM1YP1Z-=sizeXY;\n"\
"      gXP1YP1Z-=sizeXY;\n"\
"      gXYP1ZM1-=sizeXY;\n"\
"      gXYP1ZP1-=sizeXY;\n"\
"    }\n"\
"      gXYP2Z  -=sizeXY;\n"\
"  }\n"\
"	 if (gZ<=1)\n"\
"  {\n"\
"	   if (gZ==0)\n"\
"    {\n"\
"      gXYZM1  +=sizeXYZ;\n"\
"      gXM1YZM1+=sizeXYZ;\n"\
"      gXP1YZM1+=sizeXYZ;\n"\
"      gXYM1ZM1+=sizeXYZ;\n"\
"      gXYP1ZM1+=sizeXYZ;\n"\
"    }\n"\
"      gXYZM2  +=sizeXYZ;\n"\
"  }\n"\
"	 if (gZ>=sizeZ-2)\n"\
"  {\n"\
"	   if (gZ==sizeZ-1)\n"\
"    {\n"\
"      gXYZP1  -=sizeXYZ;\n"\
"      gXM1YZP1-=sizeXYZ;\n"\
"      gXP1YZP1-=sizeXYZ;\n"\
"      gXYM1ZP1-=sizeXYZ;\n"\
"      gXYP1ZP1-=sizeXYZ;\n"\
"    }\n"\
"      gXYZP2  -=sizeXYZ;\n"\
"  }\n"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel using the current grid point and its first til third neighbors in one dimension
#define OPEN_CL_BEGIN_123_1D \
"{\n"\
"  unsigned int gPosition=get_global_id(0),\n"\
"								sizeX    =get_global_size(0),\n"\
"               gXM1     =gPosition-1,\n"\
"               gXP1     =gPosition+1,\n"\
"               gXM2     =gXM1-1,\n"\
"               gXP2     =gXP1+1,\n"\
"               gXM3     =gXM2-1,\n"\
"               gXP3     =gXP2+1;\n"\
"	 if (gPosition<=2)\n"\
"  {\n"\
"	   if (gPosition<=1)\n"\
"    {\n"\
"	     if (gPosition==0)       gXM1+=sizeX;\n"\
"                              gXM2+=sizeX;\n"\
"    }\n"\
"                              gXM3+=sizeX;\n"\
"  }\n"\
"	 if (gPosition>=sizeX-3)\n"\
"  {\n"\
"	   if (gPosition>=sizeX-2)\n"\
"    {\n"\
"	     if (gPosition==sizeX-1) gXP1-=sizeX;\n"\
"                              gXP2-=sizeX;\n"\
"    }\n"\
"                              gXP3-=sizeX;\n"\
"  }\n"\
#define OPEN_CL_BEGIN_123_2D \
"{\n"\
"  unsigned int gX       =get_global_id(0),\n"\
"								gY       =get_global_id(1),\n"\
"								sizeX    =get_global_size(0),\n"\
"								sizeY    =get_global_size(1),\n"\
"							  sizeXY   =sizeX*sizeY,\n"\
"							  gPosition=gX+gY*sizeX,\n"\
"               gXM1Y    =gPosition-1,\n"\
"               gXP1Y    =gPosition+1,\n"\
"               gXYM1    =gPosition-sizeX,\n"\
"               gXYP1    =gPosition+sizeX,\n"\
"               gXM2Y    =gXM1Y-1,\n"\
"               gXP2Y    =gXP1Y+1,\n"\
"               gXYM2    =gXYM1-sizeX,\n"\
"               gXYP2    =gXYP1+sizeX,\n"\
"               gXM3Y    =gXM2Y-1,\n"\
"               gXP3Y    =gXP2Y+1,\n"\
"               gXYM3    =gXYM2-sizeX,\n"\
"               gXYP3    =gXYP2+sizeX;\n"\
"	 if (gX<=2)\n"\
"  {\n"\
"	   if (gX<=1)\n"\
"    {\n"\
"	     if (gX==0)       gXM1Y+=sizeX;\n"\
"                       gXM2Y+=sizeX;\n"\
"    }\n"\
"                       gXM3Y+=sizeX;\n"\
"  }\n"\
"	 if (gX>=sizeX-3)\n"\
"  {\n"\
"	   if (gX>=sizeX-2)\n"\
"    {\n"\
"	     if (gX==sizeX-1) gXP1Y-=sizeX;\n"\
"                       gXP2Y-=sizeX;\n"\
"    }\n"\
"                       gXP3Y-=sizeX;\n"\
"  }\n"\
"	 if (gY<=2)\n"\
"  {\n"\
"	   if (gY<=1)\n"\
"    {\n"\
"	     if (gY==0)       gXYM1+=sizeXY;\n"\
"                       gXYM2+=sizeXY;\n"\
"    }\n"\
"                       gXYM3+=sizeXY;\n"\
"  }\n"\
"	 if (gY>=sizeY-3)\n"\
"  {\n"\
"	   if (gY>=sizeY-2)\n"\
"    {\n"\
"	     if (gY==sizeY-1) gXYP1-=sizeXY;\n"\
"                       gXYP2-=sizeXY;\n"\
"    }\n"\
"                       gXYP3-=sizeXY;\n"\
"  }\n"
#define OPEN_CL_BEGIN_123_3D \
"{\n"\
"  unsigned int gX       =get_global_id(0),\n"\
"								gY       =get_global_id(1),\n"\
"								gZ       =get_global_id(2),\n"\
"								sizeX    =get_global_size(0),\n"\
"								sizeY    =get_global_size(1),\n"\
"								sizeZ    =get_global_size(2),\n"\
"							  sizeXY   =sizeX *sizeY,\n"\
"							  sizeXYZ  =sizeXY*sizeZ,\n"\
"							  gPosition=gX+(gY+gZ*sizeY)*sizeX,\n"\
"               gXM1YZ   =gPosition-1,\n"\
"               gXP1YZ   =gPosition+1,\n"\
"               gXYM1Z   =gPosition-sizeX,\n"\
"               gXYP1Z   =gPosition+sizeX,\n"\
"               gXYZM1   =gPosition-sizeXY,\n"\
"               gXYZP1   =gPosition+sizeXY,\n"\
"               gXM2YZ   =gXM1YZ-1,\n"\
"               gXP2YZ   =gXP1YZ+1,\n"\
"               gXYM2Z   =gXYM1Z-sizeX,\n"\
"               gXYP2Z   =gXYP1Z+sizeX,\n"\
"               gXYZM2   =gXYZM1-sizeXY,\n"\
"               gXYZP2   =gXYZP1+sizeXY,\n"\
"               gXM3YZ   =gXM2YZ-1,\n"\
"               gXP3YZ   =gXP2YZ+1,\n"\
"               gXYM3Z   =gXYM2Z-sizeX,\n"\
"               gXYP3Z   =gXYP2Z+sizeX,\n"\
"               gXYZM3   =gXYZM2-sizeXY,\n"\
"               gXYZP3   =gXYZP2+sizeXY;\n"\
"	 if (gX<=2)\n"\
"  {\n"\
"	   if (gX<=1)\n"\
"    {\n"\
"  	   if (gX==0)       gXM1YZ+=sizeX;\n"\
"                       gXM2YZ+=sizeX;\n"\
"    }\n"\
"                       gXM3YZ+=sizeX;\n"\
"  }\n"\
"	 if (gX>=sizeX-3)\n"\
"  {\n"\
"	   if (gX>=sizeX-2)\n"\
"    {\n"\
"	     if (gX==sizeX-1) gXP1YZ-=sizeX;\n"\
"                       gXP2YZ-=sizeX;\n"\
"    }\n"\
"                       gXP3YZ-=sizeX;\n"\
"  }\n"\
"	 if (gY<=2)\n"\
"  {\n"\
"	   if (gY<=1)\n"\
"    {\n"\
"	     if (gY==0)       gXYM1Z+=sizeXY;\n"\
"                       gXYM2Z+=sizeXY;\n"\
"    }\n"\
"                       gXYM3Z+=sizeXY;\n"\
"  }\n"\
"	 if (gY>=sizeY-3)\n"\
"  {\n"\
"	   if (gY>=sizeY-2)\n"\
"    {\n"\
"	     if (gY==sizeY-1) gXYP1Z-=sizeXY;\n"\
"                       gXYP2Z-=sizeXY;\n"\
"    }\n"\
"                       gXYP3Z-=sizeXY;\n"\
"  }\n"\
"	 if (gZ<=2)\n"\
"  {\n"\
"	   if (gZ<=1)\n"\
"    {\n"\
"	     if (gZ==0)       gXYZM1+=sizeXYZ;\n"\
"                       gXYZM2+=sizeXYZ;\n"\
"    }\n"\
"                       gXYZM3+=sizeXYZ;\n"\
"  }\n"\
"	 if (gZ>=sizeZ-3)\n"\
"  {\n"\
"	   if (gZ>=sizeZ-2)\n"\
"    {\n"\
"	     if (gZ==sizeZ-1) gXYZP1-=sizeXYZ;\n"\
"                       gXYZP2-=sizeXYZ;\n"\
"    }\n"\
"                       gXYZP3-=sizeXYZ;\n"\
"  }\n"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*begin OpenCL array kernel using the current grid point, its first neighbors in two dimensions and its second plus third neighbors in one dimension (note that
    OPEN_CL_BEGIN_1123_1D=OPEN_CL_BEGIN_123_1D)*/
#define OPEN_CL_BEGIN_1123_2D \
"{\n"\
"  unsigned int gX       =get_global_id(0),\n"\
"								gY       =get_global_id(1),\n"\
"								sizeX    =get_global_size(0),\n"\
"								sizeY    =get_global_size(1),\n"\
"							  sizeXY   =sizeX*sizeY,\n"\
"							  gPosition=gX+gY*sizeX,\n"\
"               gXM1Y    =gPosition-1,\n"\
"               gXP1Y    =gPosition+1,\n"\
"               gXYM1    =gPosition-sizeX,\n"\
"               gXYP1    =gPosition+sizeX,\n"\
"               gXM2Y    =gXM1Y-1,\n"\
"               gXP2Y    =gXP1Y+1,\n"\
"               gXYM2    =gXYM1-sizeX,\n"\
"               gXYP2    =gXYP1+sizeX,\n"\
"               gXM3Y    =gXM2Y-1,\n"\
"               gXP3Y    =gXP2Y+1,\n"\
"               gXYM3    =gXYM2-sizeX,\n"\
"               gXYP3    =gXYP2+sizeX,\n"\
"               gXM1YM1  =gXYM1-1,\n"\
"               gXP1YM1  =gXYM1+1,\n"\
"               gXM1YP1  =gXYP1-1,\n"\
"               gXP1YP1  =gXYP1+1;\n"\
"	 if (gX<=2)\n"\
"  {\n"\
"	   if (gX<=1)\n"\
"    {\n"\
"	     if (gX==0)\n"\
"      {\n"\
"        gXM1Y  +=sizeX;\n"\
"        gXM1YM1+=sizeX;\n"\
"        gXM1YP1+=sizeX;\n"\
"      }\n"\
"        gXM2Y  +=sizeX;\n"\
"    }\n"\
"        gXM3Y  +=sizeX;\n"\
"  }\n"\
"	 if (gX>=sizeX-3)\n"\
"  {\n"\
"	   if (gX>=sizeX-2)\n"\
"    {\n"\
"	     if (gX==sizeX-1)\n"\
"      {\n"\
"        gXP1Y  -=sizeX;\n"\
"        gXP1YM1-=sizeX;\n"\
"        gXP1YP1-=sizeX;\n"\
"      }\n"\
"        gXP2Y  -=sizeX;\n"\
"    }\n"\
"        gXP3Y  -=sizeX;\n"\
"  }\n"\
"	 if (gY<=2)\n"\
"  {\n"\
"	   if (gY<=1)\n"\
"    {\n"\
"	     if (gY==0)\n"\
"      {\n"\
"        gXYM1  +=sizeXY;\n"\
"        gXM1YM1+=sizeXY;\n"\
"        gXP1YM1+=sizeXY;\n"\
"      }\n"\
"        gXYM2  +=sizeXY;\n"\
"    }\n"\
"        gXYM3  +=sizeXY;\n"\
"  }\n"\
"	 if (gY>=sizeY-3)\n"\
"  {\n"\
"	   if (gY>=sizeY-2)\n"\
"    {\n"\
"	     if (gY==sizeY-1)\n"\
"      {\n"\
"        gXYP1  -=sizeXY;\n"\
"        gXM1YP1-=sizeXY;\n"\
"        gXP1YP1-=sizeXY;\n"\
"      }\n"\
"        gXYP2  -=sizeXY;\n"\
"    }\n"\
"        gXYP3  -=sizeXY;\n"\
"  }\n"
#define OPEN_CL_BEGIN_1123_3D \
"{\n"\
"  unsigned int gX       =get_global_id(0),\n"\
"								gY       =get_global_id(1),\n"\
"								gZ       =get_global_id(2),\n"\
"								sizeX    =get_global_size(0),\n"\
"								sizeY    =get_global_size(1),\n"\
"								sizeZ    =get_global_size(2),\n"\
"							  sizeXY   =sizeX *sizeY,\n"\
"							  sizeXYZ  =sizeXY*sizeZ,\n"\
"							  gPosition=gX+(gY+gZ*sizeY)*sizeX,\n"\
"               gXM1YZ   =gPosition-1,\n"\
"               gXP1YZ   =gPosition+1,\n"\
"               gXYM1Z   =gPosition-sizeX,\n"\
"               gXYP1Z   =gPosition+sizeX,\n"\
"               gXYZM1   =gPosition-sizeXY,\n"\
"               gXYZP1   =gPosition+sizeXY,\n"\
"               gXM2YZ   =gXM1YZ-1,\n"\
"               gXP2YZ   =gXP1YZ+1,\n"\
"               gXYM2Z   =gXYM1Z-sizeX,\n"\
"               gXYP2Z   =gXYP1Z+sizeX,\n"\
"               gXYZM2   =gXYZM1-sizeXY,\n"\
"               gXYZP2   =gXYZP1+sizeXY,\n"\
"               gXM3YZ   =gXM2YZ-1,\n"\
"               gXP3YZ   =gXP2YZ+1,\n"\
"               gXYM3Z   =gXYM2Z-sizeX,\n"\
"               gXYP3Z   =gXYP2Z+sizeX,\n"\
"               gXYZM3   =gXYZM2-sizeXY,\n"\
"               gXYZP3   =gXYZP2+sizeXY,\n"\
"               gXM1YM1Z =gXYM1Z-1,\n"\
"               gXP1YM1Z =gXYM1Z+1,\n"\
"               gXM1YP1Z =gXYP1Z-1,\n"\
"               gXP1YP1Z =gXYP1Z+1,\n"\
"               gXM1YZM1 =gXYZM1-1,\n"\
"               gXP1YZM1 =gXYZM1+1,\n"\
"               gXM1YZP1 =gXYZP1-1,\n"\
"               gXP1YZP1 =gXYZP1+1,\n"\
"               gXYM1ZM1 =gXYZM1-sizeX,\n"\
"               gXYP1ZM1 =gXYZM1+sizeX,\n"\
"               gXYM1ZP1 =gXYZP1-sizeX,\n"\
"               gXYP1ZP1 =gXYZP1+sizeX;\n"\
"	 if (gX<=2)\n"\
"  {\n"\
"	   if (gX<=1)\n"\
"    {\n"\
"  	   if (gX==0)\n"\
"      {\n"\
"        gXM1YZ  +=sizeX;\n"\
"        gXM1YM1Z+=sizeX;\n"\
"        gXM1YP1Z+=sizeX;\n"\
"        gXM1YZM1+=sizeX;\n"\
"        gXM1YZP1+=sizeX;\n"\
"      }\n"\
"        gXM2YZ  +=sizeX;\n"\
"    }\n"\
"        gXM3YZ  +=sizeX;\n"\
"  }\n"\
"	 if (gX>=sizeX-3)\n"\
"  {\n"\
"	   if (gX>=sizeX-2)\n"\
"    {\n"\
"	     if (gX==sizeX-1)\n"\
"      {\n"\
"        gXP1YZ  -=sizeX;\n"\
"        gXP1YM1Z-=sizeX;\n"\
"        gXP1YP1Z-=sizeX;\n"\
"        gXP1YZM1-=sizeX;\n"\
"        gXP1YZP1-=sizeX;\n"\
"      }\n"\
"        gXP2YZ  -=sizeX;\n"\
"    }\n"\
"        gXP3YZ  -=sizeX;\n"\
"  }\n"\
"	 if (gY<=2)\n"\
"  {\n"\
"	   if (gY<=1)\n"\
"    {\n"\
"	     if (gY==0)\n"\
"      {\n"\
"        gXYM1Z  +=sizeXY;\n"\
"        gXM1YM1Z+=sizeXY;\n"\
"        gXP1YM1Z+=sizeXY;\n"\
"        gXYM1ZM1+=sizeXY;\n"\
"        gXYM1ZP1+=sizeXY;\n"\
"      }\n"\
"        gXYM2Z  +=sizeXY;\n"\
"    }\n"\
"        gXYM3Z  +=sizeXY;\n"\
"  }\n"\
"	 if (gY>=sizeY-3)\n"\
"  {\n"\
"	   if (gY>=sizeY-2)\n"\
"    {\n"\
"	     if (gY==sizeY-1)\n"\
"      {\n"\
"        gXYP1Z  -=sizeXY;\n"\
"        gXM1YP1Z-=sizeXY;\n"\
"        gXP1YP1Z-=sizeXY;\n"\
"        gXYP1ZM1-=sizeXY;\n"\
"        gXYP1ZP1-=sizeXY;\n"\
"      }\n"\
"        gXYP2Z  -=sizeXY;\n"\
"    }\n"\
"        gXYP3Z  -=sizeXY;\n"\
"  }\n"\
"	 if (gZ<=2)\n"\
"  {\n"\
"	   if (gZ<=1)\n"\
"    {\n"\
"	     if (gZ==0)\n"\
"      {\n"\
"        gXYZM1  +=sizeXYZ;\n"\
"        gXM1YZM1+=sizeXYZ;\n"\
"        gXP1YZM1+=sizeXYZ;\n"\
"        gXYM1ZM1+=sizeXYZ;\n"\
"        gXYP1ZM1+=sizeXYZ;\n"\
"      }\n"\
"        gXYZM2  +=sizeXYZ;\n"\
"    }\n"\
"        gXYZM3  +=sizeXYZ;\n"\
"  }\n"\
"	 if (gZ>=sizeZ-3)\n"\
"  {\n"\
"	   if (gZ>=sizeZ-2)\n"\
"    {\n"\
"	     if (gZ==sizeZ-1)\n"\
"      {\n"\
"        gXYZP1  -=sizeXYZ;\n"\
"        gXM1YZP1-=sizeXYZ;\n"\
"        gXP1YZP1-=sizeXYZ;\n"\
"        gXYM1ZP1-=sizeXYZ;\n"\
"        gXYP1ZP1-=sizeXYZ;\n"\
"      }\n"\
"        gXYZP2  -=sizeXYZ;\n"\
"    }\n"\
"        gXYZP3  -=sizeXYZ;\n"\
"  }\n"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*begin OpenCL array kernel using the current grid point, its first and second neighbors in two dimensions as well as the mixed first and second neighbors (for simplicity, we consider only the 3D
    case)*/
#define OPEN_CL_BEGIN_1122M_3D \
"{\n"\
"  unsigned int gX       =get_global_id(0),\n"\
"								gY       =get_global_id(1),\n"\
"								gZ       =get_global_id(2),\n"\
"								sizeX    =get_global_size(0),\n"\
"								sizeY    =get_global_size(1),\n"\
"								sizeZ    =get_global_size(2),\n"\
"							  sizeXY   =sizeX *sizeY,\n"\
"							  sizeXYZ  =sizeXY*sizeZ,\n"\
"							  gPosition=gX+(gY+gZ*sizeY)*sizeX,\n"\
"               gXM1YZ   =gPosition-1,\n"\
"               gXP1YZ   =gPosition+1,\n"\
"               gXYM1Z   =gPosition-sizeX,\n"\
"               gXYP1Z   =gPosition+sizeX,\n"\
"               gXYZM1   =gPosition-sizeXY,\n"\
"               gXYZP1   =gPosition+sizeXY,\n"\
"               gXM1YM1Z =gXYM1Z-1,\n"\
"               gXP1YM1Z =gXYM1Z+1,\n"\
"               gXM1YP1Z =gXYP1Z-1,\n"\
"               gXP1YP1Z =gXYP1Z+1,\n"\
"               gXM1YZM1 =gXYZM1-1,\n"\
"               gXP1YZM1 =gXYZM1+1,\n"\
"               gXM1YZP1 =gXYZP1-1,\n"\
"               gXP1YZP1 =gXYZP1+1,\n"\
"               gXYM1ZM1 =gXYZM1-sizeX,\n"\
"               gXYP1ZM1 =gXYZM1+sizeX,\n"\
"               gXYM1ZP1 =gXYZP1-sizeX,\n"\
"               gXYP1ZP1 =gXYZP1+sizeX,\n"\
"               gXM2YZ   =gXM1YZ-1,\n"\
"               gXP2YZ   =gXP1YZ+1,\n"\
"               gXYM2Z   =gXYM1Z-sizeX,\n"\
"               gXYP2Z   =gXYP1Z+sizeX,\n"\
"               gXYZM2   =gXYZM1-sizeXY,\n"\
"               gXYZP2   =gXYZP1+sizeXY,\n"\
"               gXM2YM2Z =gXYM2Z-2,\n"\
"               gXP2YM2Z =gXYM2Z+2,\n"\
"               gXM2YP2Z =gXYP2Z-2,\n"\
"               gXP2YP2Z =gXYP2Z+2,\n"\
"               gXM2YZM2 =gXYZM2-2,\n"\
"               gXP2YZM2 =gXYZM2+2,\n"\
"               gXM2YZP2 =gXYZP2-2,\n"\
"               gXP2YZP2 =gXYZP2+2,\n"\
"               gXYM2ZM2 =gXYZM2-2*sizeX,\n"\
"               gXYP2ZM2 =gXYZM2+2*sizeX,\n"\
"               gXYM2ZP2 =gXYZP2-2*sizeX,\n"\
"               gXYP2ZP2 =gXYZP2+2*sizeX,\n"\
"               gXM1YM2Z =gXM1YM1Z-sizeX,\n"\
"               gXP1YM2Z =gXP1YM1Z-sizeX,\n"\
"               gXM1YP2Z =gXM1YP1Z+sizeX,\n"\
"               gXP1YP2Z =gXP1YP1Z+sizeX,\n"\
"               gXM1YZM2 =gXM1YZM1-sizeXY,\n"\
"               gXP1YZM2 =gXP1YZM1-sizeXY,\n"\
"               gXM1YZP2 =gXM1YZP1+sizeXY,\n"\
"               gXP1YZP2 =gXP1YZP1+sizeXY,\n"\
"               gXYM1ZM2 =gXYM1ZM1-sizeXY,\n"\
"               gXYP1ZM2 =gXYP1ZM1-sizeXY,\n"\
"               gXYM1ZP2 =gXYM1ZP1+sizeXY,\n"\
"               gXYP1ZP2 =gXYP1ZP1+sizeXY,\n"\
"               gXM2YM1Z =gXM1YM1Z-1,\n"\
"               gXP2YM1Z =gXP1YM1Z+1,\n"\
"               gXM2YP1Z =gXM1YP1Z-1,\n"\
"               gXP2YP1Z =gXP1YP1Z+1,\n"\
"               gXM2YZM1 =gXM1YZM1-1,\n"\
"               gXP2YZM1 =gXP1YZM1+1,\n"\
"               gXM2YZP1 =gXM1YZP1-1,\n"\
"               gXP2YZP1 =gXP1YZP1+1,\n"\
"               gXYM2ZM1 =gXYM1ZM1-sizeX,\n"\
"               gXYP2ZM1 =gXYP1ZM1+sizeX,\n"\
"               gXYM2ZP1 =gXYM1ZP1-sizeX,\n"\
"               gXYP2ZP1 =gXYP1ZP1+sizeX;\n"\
"	 if (gX<=1)\n"\
"  {\n"\
"	   if (gX==0)\n"\
"    {\n"\
"      gXM1YZ  +=sizeX;\n"\
"      gXM1YM1Z+=sizeX;\n"\
"      gXM1YP1Z+=sizeX;\n"\
"      gXM1YZM1+=sizeX;\n"\
"      gXM1YZP1+=sizeX;\n"\
"      gXM1YM2Z+=sizeX;\n"\
"      gXM1YP2Z+=sizeX;\n"\
"      gXM1YZM2+=sizeX;\n"\
"      gXM1YZP2+=sizeX;\n"\
"    }\n"\
"      gXM2YZ  +=sizeX;\n"\
"      gXM2YM2Z+=sizeX;\n"\
"      gXM2YP2Z+=sizeX;\n"\
"      gXM2YZM2+=sizeX;\n"\
"      gXM2YZP2+=sizeX;\n"\
"      gXM2YM1Z+=sizeX;\n"\
"      gXM2YP1Z+=sizeX;\n"\
"      gXM2YZM1+=sizeX;\n"\
"      gXM2YZP1+=sizeX;\n"\
"  }\n"\
"	 if (gX>=sizeX-2)\n"\
"  {\n"\
"	   if (gX==sizeX-1)\n"\
"    {\n"\
"      gXP1YZ  -=sizeX;\n"\
"      gXP1YM1Z-=sizeX;\n"\
"      gXP1YP1Z-=sizeX;\n"\
"      gXP1YZM1-=sizeX;\n"\
"      gXP1YZP1-=sizeX;\n"\
"      gXP1YM2Z-=sizeX;\n"\
"      gXP1YP2Z-=sizeX;\n"\
"      gXP1YZM2-=sizeX;\n"\
"      gXP1YZP2-=sizeX;\n"\
"    }\n"\
"      gXP2YZ  -=sizeX;\n"\
"      gXP2YM2Z-=sizeX;\n"\
"      gXP2YP2Z-=sizeX;\n"\
"      gXP2YZM2-=sizeX;\n"\
"      gXP2YZP2-=sizeX;\n"\
"      gXP2YM1Z-=sizeX;\n"\
"      gXP2YP1Z-=sizeX;\n"\
"      gXP2YZM1-=sizeX;\n"\
"      gXP2YZP1-=sizeX;\n"\
"  }\n"\
"	 if (gY<=1)\n"\
"  {\n"\
"	   if (gY==0)\n"\
"    {\n"\
"      gXYM1Z  +=sizeXY;\n"\
"      gXM1YM1Z+=sizeXY;\n"\
"      gXP1YM1Z+=sizeXY;\n"\
"      gXYM1ZM1+=sizeXY;\n"\
"      gXYM1ZP1+=sizeXY;\n"\
"      gXYM1ZM2+=sizeXY;\n"\
"      gXYM1ZP2+=sizeXY;\n"\
"      gXM2YM1Z+=sizeXY;\n"\
"      gXP2YM1Z+=sizeXY;\n"\
"    }\n"\
"      gXYM2Z  +=sizeXY;\n"\
"      gXM2YM2Z+=sizeXY;\n"\
"      gXP2YM2Z+=sizeXY;\n"\
"      gXYM2ZM2+=sizeXY;\n"\
"      gXYM2ZP2+=sizeXY;\n"\
"      gXM1YM2Z+=sizeXY;\n"\
"      gXP1YM2Z+=sizeXY;\n"\
"      gXYM2ZM1+=sizeXY;\n"\
"      gXYM2ZP1+=sizeXY;\n"\
"  }\n"\
"	 if (gY>=sizeY-2)\n"\
"  {\n"\
"	   if (gY==sizeY-1)\n"\
"    {\n"\
"      gXYP1Z  -=sizeXY;\n"\
"      gXM1YP1Z-=sizeXY;\n"\
"      gXP1YP1Z-=sizeXY;\n"\
"      gXYP1ZM1-=sizeXY;\n"\
"      gXYP1ZP1-=sizeXY;\n"\
"      gXYP1ZM2-=sizeXY;\n"\
"      gXYP1ZP2-=sizeXY;\n"\
"      gXM2YP1Z-=sizeXY;\n"\
"      gXP2YP1Z-=sizeXY;\n"\
"    }\n"\
"      gXYP2Z  -=sizeXY;\n"\
"      gXM2YP2Z-=sizeXY;\n"\
"      gXP2YP2Z-=sizeXY;\n"\
"      gXYP2ZM2-=sizeXY;\n"\
"      gXYP2ZP2-=sizeXY;\n"\
"      gXM1YP2Z-=sizeXY;\n"\
"      gXP1YP2Z-=sizeXY;\n"\
"      gXYP2ZM1-=sizeXY;\n"\
"      gXYP2ZP1-=sizeXY;\n"\
"  }\n"\
"	 if (gZ<=1)\n"\
"  {\n"\
"	   if (gZ==0)\n"\
"    {\n"\
"      gXYZM1  +=sizeXYZ;\n"\
"      gXM1YZM1+=sizeXYZ;\n"\
"      gXP1YZM1+=sizeXYZ;\n"\
"      gXYM1ZM1+=sizeXYZ;\n"\
"      gXYP1ZM1+=sizeXYZ;\n"\
"      gXM2YZM1+=sizeXYZ;\n"\
"      gXP2YZM1+=sizeXYZ;\n"\
"      gXYM2ZM1+=sizeXYZ;\n"\
"      gXYP2ZM1+=sizeXYZ;\n"\
"    }\n"\
"      gXYZM2  +=sizeXYZ;\n"\
"      gXM2YZM2+=sizeXYZ;\n"\
"      gXP2YZM2+=sizeXYZ;\n"\
"      gXYM2ZM2+=sizeXYZ;\n"\
"      gXYP2ZM2+=sizeXYZ;\n"\
"      gXM1YZM2+=sizeXYZ;\n"\
"      gXP1YZM2+=sizeXYZ;\n"\
"      gXYM1ZM2+=sizeXYZ;\n"\
"      gXYP1ZM2+=sizeXYZ;\n"\
"  }\n"\
"	 if (gZ>=sizeZ-2)\n"\
"  {\n"\
"	   if (gZ==sizeZ-1)\n"\
"    {\n"\
"      gXYZP1  -=sizeXYZ;\n"\
"      gXM1YZP1-=sizeXYZ;\n"\
"      gXP1YZP1-=sizeXYZ;\n"\
"      gXYM1ZP1-=sizeXYZ;\n"\
"      gXYP1ZP1-=sizeXYZ;\n"\
"      gXM2YZP1-=sizeXYZ;\n"\
"      gXP2YZP1-=sizeXYZ;\n"\
"      gXYM2ZP1-=sizeXYZ;\n"\
"      gXYP2ZP1-=sizeXYZ;\n"\
"    }\n"\
"      gXYZP2  -=sizeXYZ;\n"\
"      gXM2YZP2-=sizeXYZ;\n"\
"      gXP2YZP2-=sizeXYZ;\n"\
"      gXYM2ZP2-=sizeXYZ;\n"\
"      gXYP2ZP2-=sizeXYZ;\n"\
"      gXM1YZP2-=sizeXYZ;\n"\
"      gXP1YZP2-=sizeXYZ;\n"\
"      gXYM1ZP2-=sizeXYZ;\n"\
"      gXYP1ZP2-=sizeXYZ;\n"\
"  }\n"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*begin OpenCL array kernel using the current grid point, its first and second neighbors in two dimensions, its third neighbors in one dimension as well as the mixed first and second neighbors
    (for simplicity, we consider only the 3D case)*/
#define OPEN_CL_BEGIN_11223M_3D \
"{\n"\
"  unsigned int gX       =get_global_id(0),\n"\
"								gY       =get_global_id(1),\n"\
"								gZ       =get_global_id(2),\n"\
"								sizeX    =get_global_size(0),\n"\
"								sizeY    =get_global_size(1),\n"\
"								sizeZ    =get_global_size(2),\n"\
"							  sizeXY   =sizeX *sizeY,\n"\
"							  sizeXYZ  =sizeXY*sizeZ,\n"\
"							  gPosition=gX+(gY+gZ*sizeY)*sizeX,\n"\
"               gXM1YZ   =gPosition-1,\n"\
"               gXP1YZ   =gPosition+1,\n"\
"               gXYM1Z   =gPosition-sizeX,\n"\
"               gXYP1Z   =gPosition+sizeX,\n"\
"               gXYZM1   =gPosition-sizeXY,\n"\
"               gXYZP1   =gPosition+sizeXY,\n"\
"               gXM1YM1Z =gXYM1Z-1,\n"\
"               gXP1YM1Z =gXYM1Z+1,\n"\
"               gXM1YP1Z =gXYP1Z-1,\n"\
"               gXP1YP1Z =gXYP1Z+1,\n"\
"               gXM1YZM1 =gXYZM1-1,\n"\
"               gXP1YZM1 =gXYZM1+1,\n"\
"               gXM1YZP1 =gXYZP1-1,\n"\
"               gXP1YZP1 =gXYZP1+1,\n"\
"               gXYM1ZM1 =gXYZM1-sizeX,\n"\
"               gXYP1ZM1 =gXYZM1+sizeX,\n"\
"               gXYM1ZP1 =gXYZP1-sizeX,\n"\
"               gXYP1ZP1 =gXYZP1+sizeX,\n"\
"               gXM2YZ   =gXM1YZ-1,\n"\
"               gXP2YZ   =gXP1YZ+1,\n"\
"               gXYM2Z   =gXYM1Z-sizeX,\n"\
"               gXYP2Z   =gXYP1Z+sizeX,\n"\
"               gXYZM2   =gXYZM1-sizeXY,\n"\
"               gXYZP2   =gXYZP1+sizeXY,\n"\
"               gXM2YM2Z =gXYM2Z-2,\n"\
"               gXP2YM2Z =gXYM2Z+2,\n"\
"               gXM2YP2Z =gXYP2Z-2,\n"\
"               gXP2YP2Z =gXYP2Z+2,\n"\
"               gXM2YZM2 =gXYZM2-2,\n"\
"               gXP2YZM2 =gXYZM2+2,\n"\
"               gXM2YZP2 =gXYZP2-2,\n"\
"               gXP2YZP2 =gXYZP2+2,\n"\
"               gXYM2ZM2 =gXYZM2-2*sizeX,\n"\
"               gXYP2ZM2 =gXYZM2+2*sizeX,\n"\
"               gXYM2ZP2 =gXYZP2-2*sizeX,\n"\
"               gXYP2ZP2 =gXYZP2+2*sizeX,\n"\
"               gXM3YZ   =gXM2YZ-1,\n"\
"               gXP3YZ   =gXP2YZ+1,\n"\
"               gXYM3Z   =gXYM2Z-sizeX,\n"\
"               gXYP3Z   =gXYP2Z+sizeX,\n"\
"               gXYZM3   =gXYZM2-sizeXY,\n"\
"               gXYZP3   =gXYZP2+sizeXY,\n"\
"               gXM1YM2Z =gXM1YM1Z-sizeX,\n"\
"               gXP1YM2Z =gXP1YM1Z-sizeX,\n"\
"               gXM1YP2Z =gXM1YP1Z+sizeX,\n"\
"               gXP1YP2Z =gXP1YP1Z+sizeX,\n"\
"               gXM1YZM2 =gXM1YZM1-sizeXY,\n"\
"               gXP1YZM2 =gXP1YZM1-sizeXY,\n"\
"               gXM1YZP2 =gXM1YZP1+sizeXY,\n"\
"               gXP1YZP2 =gXP1YZP1+sizeXY,\n"\
"               gXYM1ZM2 =gXYM1ZM1-sizeXY,\n"\
"               gXYP1ZM2 =gXYP1ZM1-sizeXY,\n"\
"               gXYM1ZP2 =gXYM1ZP1+sizeXY,\n"\
"               gXYP1ZP2 =gXYP1ZP1+sizeXY,\n"\
"               gXM2YM1Z =gXM1YM1Z-1,\n"\
"               gXP2YM1Z =gXP1YM1Z+1,\n"\
"               gXM2YP1Z =gXM1YP1Z-1,\n"\
"               gXP2YP1Z =gXP1YP1Z+1,\n"\
"               gXM2YZM1 =gXM1YZM1-1,\n"\
"               gXP2YZM1 =gXP1YZM1+1,\n"\
"               gXM2YZP1 =gXM1YZP1-1,\n"\
"               gXP2YZP1 =gXP1YZP1+1,\n"\
"               gXYM2ZM1 =gXYM1ZM1-sizeX,\n"\
"               gXYP2ZM1 =gXYP1ZM1+sizeX,\n"\
"               gXYM2ZP1 =gXYM1ZP1-sizeX,\n"\
"               gXYP2ZP1 =gXYP1ZP1+sizeX;\n"\
"	 if (gX<=2)\n"\
"  {\n"\
"	   if (gX<=1)\n"\
"    {\n"\
"	     if (gX==0)\n"\
"      {\n"\
"        gXM1YZ  +=sizeX;\n"\
"        gXM1YM1Z+=sizeX;\n"\
"        gXM1YP1Z+=sizeX;\n"\
"        gXM1YZM1+=sizeX;\n"\
"        gXM1YZP1+=sizeX;\n"\
"        gXM1YM2Z+=sizeX;\n"\
"        gXM1YP2Z+=sizeX;\n"\
"        gXM1YZM2+=sizeX;\n"\
"        gXM1YZP2+=sizeX;\n"\
"      }\n"\
"        gXM2YZ  +=sizeX;\n"\
"        gXM2YM2Z+=sizeX;\n"\
"        gXM2YP2Z+=sizeX;\n"\
"        gXM2YZM2+=sizeX;\n"\
"        gXM2YZP2+=sizeX;\n"\
"        gXM2YM1Z+=sizeX;\n"\
"        gXM2YP1Z+=sizeX;\n"\
"        gXM2YZM1+=sizeX;\n"\
"        gXM2YZP1+=sizeX;\n"\
"    }\n"\
"        gXM3YZ  +=sizeX;\n"\
"  }\n"\
"	 if (gX>=sizeX-3)\n"\
"  {\n"\
"	   if (gX>=sizeX-2)\n"\
"    {\n"\
"	     if (gX==sizeX-1)\n"\
"      {\n"\
"        gXP1YZ  -=sizeX;\n"\
"        gXP1YM1Z-=sizeX;\n"\
"        gXP1YP1Z-=sizeX;\n"\
"        gXP1YZM1-=sizeX;\n"\
"        gXP1YZP1-=sizeX;\n"\
"        gXP1YM2Z-=sizeX;\n"\
"        gXP1YP2Z-=sizeX;\n"\
"        gXP1YZM2-=sizeX;\n"\
"        gXP1YZP2-=sizeX;\n"\
"      }\n"\
"        gXP2YZ  -=sizeX;\n"\
"        gXP2YM2Z-=sizeX;\n"\
"        gXP2YP2Z-=sizeX;\n"\
"        gXP2YZM2-=sizeX;\n"\
"        gXP2YZP2-=sizeX;\n"\
"        gXP2YM1Z-=sizeX;\n"\
"        gXP2YP1Z-=sizeX;\n"\
"        gXP2YZM1-=sizeX;\n"\
"        gXP2YZP1-=sizeX;\n"\
"    }\n"\
"        gXP3YZ  -=sizeX;\n"\
"  }\n"\
"	 if (gY<=2)\n"\
"  {\n"\
"	   if (gY<=1)\n"\
"    {\n"\
"	     if (gY==0)\n"\
"      {\n"\
"        gXYM1Z  +=sizeXY;\n"\
"        gXM1YM1Z+=sizeXY;\n"\
"        gXP1YM1Z+=sizeXY;\n"\
"        gXYM1ZM1+=sizeXY;\n"\
"        gXYM1ZP1+=sizeXY;\n"\
"        gXYM1ZM2+=sizeXY;\n"\
"        gXYM1ZP2+=sizeXY;\n"\
"        gXM2YM1Z+=sizeXY;\n"\
"        gXP2YM1Z+=sizeXY;\n"\
"      }\n"\
"        gXYM2Z  +=sizeXY;\n"\
"        gXM2YM2Z+=sizeXY;\n"\
"        gXP2YM2Z+=sizeXY;\n"\
"        gXYM2ZM2+=sizeXY;\n"\
"        gXYM2ZP2+=sizeXY;\n"\
"        gXM1YM2Z+=sizeXY;\n"\
"        gXP1YM2Z+=sizeXY;\n"\
"        gXYM2ZM1+=sizeXY;\n"\
"        gXYM2ZP1+=sizeXY;\n"\
"    }\n"\
"        gXYM3Z  +=sizeXY;\n"\
"  }\n"\
"	 if (gY>=sizeY-3)\n"\
"  {\n"\
"	   if (gY>=sizeY-2)\n"\
"    {\n"\
"	     if (gY==sizeY-1)\n"\
"      {\n"\
"        gXYP1Z  -=sizeXY;\n"\
"        gXM1YP1Z-=sizeXY;\n"\
"        gXP1YP1Z-=sizeXY;\n"\
"        gXYP1ZM1-=sizeXY;\n"\
"        gXYP1ZP1-=sizeXY;\n"\
"        gXYP1ZM2-=sizeXY;\n"\
"        gXYP1ZP2-=sizeXY;\n"\
"        gXM2YP1Z-=sizeXY;\n"\
"        gXP2YP1Z-=sizeXY;\n"\
"      }\n"\
"        gXYP2Z  -=sizeXY;\n"\
"        gXM2YP2Z-=sizeXY;\n"\
"        gXP2YP2Z-=sizeXY;\n"\
"        gXYP2ZM2-=sizeXY;\n"\
"        gXYP2ZP2-=sizeXY;\n"\
"        gXM1YP2Z-=sizeXY;\n"\
"        gXP1YP2Z-=sizeXY;\n"\
"        gXYP2ZM1-=sizeXY;\n"\
"        gXYP2ZP1-=sizeXY;\n"\
"    }\n"\
"        gXYP3Z  -=sizeXY;\n"\
"  }\n"\
"	 if (gZ<=2)\n"\
"  {\n"\
"	   if (gZ<=1)\n"\
"    {\n"\
"	     if (gZ==0)\n"\
"      {\n"\
"        gXYZM1  +=sizeXYZ;\n"\
"        gXM1YZM1+=sizeXYZ;\n"\
"        gXP1YZM1+=sizeXYZ;\n"\
"        gXYM1ZM1+=sizeXYZ;\n"\
"        gXYP1ZM1+=sizeXYZ;\n"\
"        gXM2YZM1+=sizeXYZ;\n"\
"        gXP2YZM1+=sizeXYZ;\n"\
"        gXYM2ZM1+=sizeXYZ;\n"\
"        gXYP2ZM1+=sizeXYZ;\n"\
"      }\n"\
"        gXYZM2  +=sizeXYZ;\n"\
"        gXM2YZM2+=sizeXYZ;\n"\
"        gXP2YZM2+=sizeXYZ;\n"\
"        gXYM2ZM2+=sizeXYZ;\n"\
"        gXYP2ZM2+=sizeXYZ;\n"\
"        gXM1YZM2+=sizeXYZ;\n"\
"        gXP1YZM2+=sizeXYZ;\n"\
"        gXYM1ZM2+=sizeXYZ;\n"\
"        gXYP1ZM2+=sizeXYZ;\n"\
"    }\n"\
"        gXYZM3  +=sizeXYZ;\n"\
"  }\n"\
"	 if (gZ>=sizeZ-3)\n"\
"  {\n"\
"	   if (gZ>=sizeZ-2)\n"\
"    {\n"\
"	     if (gZ==sizeZ-1)\n"\
"      {\n"\
"        gXYZP1  -=sizeXYZ;\n"\
"        gXM1YZP1-=sizeXYZ;\n"\
"        gXP1YZP1-=sizeXYZ;\n"\
"        gXYM1ZP1-=sizeXYZ;\n"\
"        gXYP1ZP1-=sizeXYZ;\n"\
"        gXM2YZP1-=sizeXYZ;\n"\
"        gXP2YZP1-=sizeXYZ;\n"\
"        gXYM2ZP1-=sizeXYZ;\n"\
"        gXYP2ZP1-=sizeXYZ;\n"\
"      }\n"\
"        gXYZP2  -=sizeXYZ;\n"\
"        gXM2YZP2-=sizeXYZ;\n"\
"        gXP2YZP2-=sizeXYZ;\n"\
"        gXYM2ZP2-=sizeXYZ;\n"\
"        gXYP2ZP2-=sizeXYZ;\n"\
"        gXM1YZP2-=sizeXYZ;\n"\
"        gXP1YZP2-=sizeXYZ;\n"\
"        gXYM1ZP2-=sizeXYZ;\n"\
"        gXYP1ZP2-=sizeXYZ;\n"\
"    }\n"\
"        gXYZP3  -=sizeXYZ;\n"\
"  }\n"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //end OpenCL kernel
#define OPEN_CL_END \
"}\n"

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //simple volume shader
#define SOURCE_VOLUME\
    "/*corners of bounding box in relative world coordinates*/\
  uniform vec3 boundingBoxRelative0,boundingBoxRelative1,boundingBoxRelative2,boundingBoxRelative3;\
\
    /*scalar field encoded via (x,y,z,w)=(R,G,unused,A)*/\
   uniform sampler3D field;\
\
   void main()\
   {\
      /*ancillary variable*/\
    float f1MXYZ=1.-gl_TexCoord[0].x-gl_TexCoord[0].y-gl_TexCoord[0].z;\
\
      /*compute field position*/\
    vec3 position;\
    position=.5+f1MXYZ*boundingBoxRelative0+gl_TexCoord[0].x*boundingBoxRelative1+gl_TexCoord[0].y*boundingBoxRelative2+gl_TexCoord[0].z*boundingBoxRelative3;\
\
      /*set fragment color*/\
    gl_FragColor.xyw=texture3D(field,position).xyw;\
  }"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //volume shader with diffuse shading, specular shading and glowing effect
#define SOURCE_VOLUME_DSG\
    "/*corners of bounding box in relative world coordinates*/\
  uniform vec3 boundingBoxRelative0,boundingBoxRelative1,boundingBoxRelative2,boundingBoxRelative3;\
\
    /*normalized vector in upwards screen direction*/\
  uniform vec3 up;\
\
    /*normalized vector in upwards and outer screen direction*/\
  uniform vec3 upOut;\
\
    /*scalar field encoded via (x,y,z,w)=(R,G,component whose gradient defines normal vectors,A)*/\
   uniform sampler3D field;\
\
   void main()\
   {\
      /*ancillary variable*/\
    float f1MXYZ=1.-gl_TexCoord[0].x-gl_TexCoord[0].y-gl_TexCoord[0].z;\
\
      /*compute field position*/\
    vec3 position;\
    position=.5+f1MXYZ*boundingBoxRelative0+gl_TexCoord[0].x*boundingBoxRelative1+gl_TexCoord[0].y*boundingBoxRelative2+gl_TexCoord[0].z*boundingBoxRelative3;\
\
      /*diffuse and specular shading is anyway so slow that manual clamping (instead of automatic clamping with GL_CLAMP_TO_BORDER) can be used to prevent unnecessary usage of the below code (gap\
        .05 required for grid surface)*/\
    if (position.x>-.05 && position.x<1.05 && position.y>-.05 && position.y<1.05 && position.z>-.05 && position.z<1.05)\
      if (position.x<.05 || position.x>.95 || position.y<.05 || position.y>.95 || position.z<.05 || position.z>.95 || texture3D(field,position).z>.4)\
      {\
          /*compute unnormalized normal vector*/\
        vec3 normal,pos;\
        pos.yz   =position.yz;\
        pos.x    =position.x+1./"QUOTE_VALUE(XS)".;\
        normal.x =-texture3D(field,pos).z;\
        pos.x    =position.x-1./"QUOTE_VALUE(XS)".;\
        normal.x+=texture3D(field,pos).z;\
        pos.x    =position.x;\
        pos.y    =position.y+1./"QUOTE_VALUE(YS)".;\
        normal.y =-texture3D(field,pos).z;\
        pos.y    =position.y-1./"QUOTE_VALUE(YS)".;\
        normal.y+=texture3D(field,pos).z;\
        pos.y    =position.y;\
        pos.z    =position.z+1./"QUOTE_VALUE(ZS)".;\
        normal.z =-texture3D(field,pos).z;\
        pos.z    =position.z-1./"QUOTE_VALUE(ZS)".;\
        normal.z+=texture3D(field,pos).z;\
        float length     =sqrt(normal.x*normal.x+normal.y*normal.y+normal.z*normal.z),\
              iLengthHalf=.5/length;\
\
          /*compute diffuse strength*/\
        float diffuse =.5+(normal.x*up.x+normal.y*up.y+normal.z*up.z)*iLengthHalf;\
\
          /*compute specular strength*/\
        float specular      =.5+(normal.x*upOut.x+normal.y*upOut.y+normal.z*upOut.z)*iLengthHalf,\
              specular2     =specular  *specular,\
              specular4     =specular2 *specular2,\
              specular8     =specular4 *specular4,\
              specular16    =specular8 *specular8,\
              specular32    =specular16*specular16,\
              specular64    =specular32*specular32,\
              specularUsed  ="SPECULAR",\
              specular1MUsed=1.-specularUsed;\
\
          /*ancillary variable*/\
        float specular1MUsedDiffuse2=specular1MUsed*diffuse*diffuse;\
\
          /*set fragment color*/\
        gl_FragColor.x=specularUsed+texture3D(field,position).x*specular1MUsedDiffuse2;\
        gl_FragColor.y=specularUsed+texture3D(field,position).y*specular1MUsedDiffuse2;\
        gl_FragColor.z=specularUsed;\
        gl_FragColor.w=texture3D(field,position).w;\
      }\
      else\
      {\
          /*glowing effect*/\
        if (texture3D(field,position).x>texture3D(field,position).y)\
        {\
          gl_FragColor.x=.3;\
          gl_FragColor.y=.2;\
        }\
        else\
        {\
          gl_FragColor.x=.2;\
          gl_FragColor.y=.3;\
        }\
        gl_FragColor.w=texture3D(field,position).w;\
      }\
   }"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //volume shader for black hole
#define SOURCE_VOLUME_BH\
    "/*corners of bounding box in relative world coordinates*/\
  uniform vec3 boundingBoxRelative0,boundingBoxRelative1,boundingBoxRelative2,boundingBoxRelative3;\
\
    /*normalized vector in upwards screen direction*/\
  uniform vec3 up;\
\
    /*normalized vector in upwards and outer screen direction*/\
  uniform vec3 upOut;\
\
    /*scalar field encoded via (x,y,z,w)=(R,G,component whose gradient defines normal vectors,A)*/\
   uniform sampler3D field;\
\
   void main()\
   {\
      /*ancillary variable*/\
    float f1MXYZ=1.-gl_TexCoord[0].x-gl_TexCoord[0].y-gl_TexCoord[0].z;\
\
      /*compute field position*/\
    vec3 position;\
    position=.5+f1MXYZ*boundingBoxRelative0+gl_TexCoord[0].x*boundingBoxRelative1+gl_TexCoord[0].y*boundingBoxRelative2+gl_TexCoord[0].z*boundingBoxRelative3;\
\
      /*gap .05 required for grid surface*/\
    if (position.x>-.05 && position.x<1.05 && position.y>-.05 && position.y<1.05 && position.z>-.05 && position.z<1.05)\
    {\
        /*glowing effect*/\
      if (texture3D(field,position).x>texture3D(field,position).y)\
      {\
        gl_FragColor.x=1.;\
        gl_FragColor.y=1.;\
        gl_FragColor.z=1.;\
      }\
      gl_FragColor.w=texture3D(field,position).w;\
    }\
   }"

//#####################################################################################################################################################################################################

  /*visualize OpenCL array
      PRIMITIVES     =GL_POINTS,GL_LINES,...
      TYPE           =vertex type
      VERTEX         =OpenCL vertex array (with OpenCL access disabled)
      VERTEX_BRACKETS=[...] determines which vertex array is chosen
      START,END      =visualized vertices*/
#define VISUALIZE_V(PRIMITIVES,TYPE,VERTEX,VERTEX_BRACKETS,START,END)\
{\
  glEnableClientState(GL_VERTEX_ARRAY);\
\
      /*select vertices*/\
    glBindBuffer(GL_ARRAY_BUFFER,VERTEX##__OpenGL VERTEX_BRACKETS);\
      glVertexPointer(4,TYPE,0,NULL);\
    glBindBuffer(GL_ARRAY_BUFFER,0);\
\
      /*visualize array*/\
    glDrawArrays(PRIMITIVES,START,END);\
\
  glDisableClientState(GL_VERTEX_ARRAY);\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*visualize OpenCL array
      PRIMITIVES     =GL_POINTS,GL_LINES,...
      VERTEX         =OpenCL vertex array (with OpenCL access disabled)
      VERTEX_BRACKETS=[...] determines which vertex array is chosen
      COLOR          =OpenCL color  array (with OpenCL access disabled)
      COLOR_BRACKETS =[...] determines which color array is chosen*/
#define VISUALIZE_VC(PRIMITIVES,VERTEX,VERTEX_BRACKETS,COLOR,COLOR_BRACKETS)\
{\
  glEnableClientState(GL_COLOR_ARRAY);\
  glEnableClientState(GL_VERTEX_ARRAY);\
\
      /*select colors*/\
    glBindBuffer(GL_ARRAY_BUFFER,COLOR##__OpenGL COLOR_BRACKETS);\
      glColorPointer(4,GL_FLOAT,0,NULL);\
\
      /*select vertices*/\
    glBindBuffer(GL_ARRAY_BUFFER,VERTEX##__OpenGL VERTEX_BRACKETS);\
      glVertexPointer(4,GL_FLOAT,0,NULL);\
    glBindBuffer(GL_ARRAY_BUFFER,0);\
\
      /*visualize array*/\
    glDrawArrays(PRIMITIVES,0,VERTEX##__OpenCLSize);\
\
  glDisableClientState(GL_VERTEX_ARRAY);\
  glDisableClientState(GL_COLOR_ARRAY);\
}

//#####################################################################################################################################################################################################

  /*visualize positions
      X             =position x^a (with OpenCL access enabled)
      START,END     =visualized positions
      RED,GREEN,BLUE=color*/
#define VISUALIZE_POSITIONS(X,START,END,RED,GREEN,BLUE)\
{\
  glDepthMask(GL_FALSE);\
  glEnable(GL_BLEND);\
    glColor4f(RED,GREEN,BLUE,.1);\
    OPEN_CL_2_OPEN_GL(X,)\
      VISUALIZE_V(GL_POINTS,GL_REAL,X,,START,END)\
    OPEN_GL_2_OPEN_CL(X,)\
  glDisable(GL_BLEND);\
  glDepthMask(GL_TRUE);\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*visualize volume
      TYPE         =field type in {N_REAL, N_COMPLEX}
      FIELD        =scalar field (with OpenCL access enabled)
      BRACKETS     =[...] determines which GPU array is chosen
      OFFSET			 =offset the scalar field is reduced by (evaluated only for TYPE_OFFSET==1)
      FACTOR       =factor the scalar field is multiplied by
      MANUAL_OFFSET=manual offset the scalar field is first reduced by (used only for TYPE_OFFSET==0)
      MANUAL_FACTOR=additional manual factor for the automatic factor computation
      TYPE_OFFSET
        0=manual (OFFSET is not computed)
        1=automatic
      BH           =use black hole volume shader?*/
#define VISUALIZE_VOLUME(TYPE,FIELD,BRACKETS,OFFSET,FACTOR,MANUAL_OFFSET,MANUAL_FACTOR,TYPE_OFFSET,BH)\
{\
    /*compute field multiplication factor*/\
  REAL manual_offset,manual_factor;\
  if (TYPE==N_REAL)\
  {\
    manual_offset=MANUAL_OFFSET;\
    manual_factor=MANUAL_FACTOR;\
  }\
  else\
  {\
    manual_offset=(!keyi)?COMPLEX(MANUAL_OFFSET).real():COMPLEX(MANUAL_OFFSET).imag();\
    manual_factor=(!keyi)?COMPLEX(MANUAL_FACTOR).real():COMPLEX(MANUAL_FACTOR).imag();\
  }\
  COMPUTE_OFFSET_FACTOR(OFFSET,FACTOR,TYPE,FIELD,BRACKETS,manual_offset,manual_factor,TYPE_OFFSET,true)\
  \
    /*copy OpenCL array from GPU to CPU*/\
  if (!SCALARS_VIA_GPU) GPU_2_CPU_OPEN_CL(REAL,FIELD,BRACKETS)\
  \
    /*visualize volume*/\
  if (TYPE_OFFSET==0)	volume(&FIELD BRACKETS[0][0][0],FIELD##__OpenCL BRACKETS,manual_offset,FACTOR,BH);\
  else                volume(&FIELD BRACKETS[0][0][0],FIELD##__OpenCL BRACKETS,OFFSET,FACTOR,BH);\
}
      
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*visualize arrows
      TYPE         =field type in {N_VECTOR, N_C_VECTOR}
      FIELD        =vector field (with OpenCL access enabled)
      BRACKETS     =[...] determines which GPU array is chosen
      FACTOR       =factor the vector field is afterwards multiplied with
      MANUAL_FACTOR=used manual factor for the automatic factor computation
      CHANGE_FACTOR=change factor?
      INDEX        =vector color index (0,1,...)*/
#define VISUALIZE_ARROWS(TYPE,FIELD,BRACKETS,FACTOR,MANUAL_FACTOR,CHANGE_FACTOR,INDEX)\
{\
    /*compute offset and field multiplication factor*/\
  REAL manual_factor;\
  if (TYPE==N_VECTOR)\
  {\
    manual_factor=MANUAL_FACTOR;\
  }\
  else\
  {\
    manual_factor=(!keyi)?COMPLEX(MANUAL_FACTOR).real():COMPLEX(MANUAL_FACTOR).imag();\
  }\
  COMPUTE_OFFSET_FACTOR(offset__dummy,FACTOR,TYPE,FIELD,BRACKETS,0,manual_factor,0,CHANGE_FACTOR)\
  \
  const REAL length=FACTOR;\
  INT        slice =(1-sliceLever)*(YS-1);\
  OPEN_GL_2_OPEN_CL(vectorVertex,)\
    if (TYPE==N_VECTOR)\
    {\
      OPEN_CL_EXECUTE_7(setVectorHeadReal,FIELD##__OpenCL,BRACKETS,vectorVertex__OpenCL,,D_X,,D_Y,,D_Z,,length,,slice,)\
    }\
    else\
    {\
      const char use_real_part=!keyi;\
      OPEN_CL_EXECUTE_8(setVectorHeadComplex,FIELD##__OpenCL,BRACKETS,vectorVertex__OpenCL,,D_X,,D_Y,,D_Z,,length,,slice,,use_real_part,)\
    }\
  OPEN_CL_2_OPEN_GL(vectorVertex,)\
  static bool old_keyi=false;\
  if (keyi==old_keyi) VISUALIZE_VC(GL_LINES,vectorVertex,,vectorColor,[INDEX])\
  old_keyi=keyi;\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*visualize 1D-function
      FUNCTION      =vector x^a, where x^1 is the 1D-function and (x^2,x^3) is used for visualization (with OpenCL access enabled)
      START,END     =visualized function values
      FACTOR        =factor the 1D-function is multiplied with
      RED,GREEN,BLUE=color*/
#define VISUALIZE_FUNCTION_1D(FUNCTION,START,END,FACTOR,RED,GREEN,BLUE)\
{\
  const REAL factor=FACTOR;\
  glColor3f(RED,GREEN,BLUE);\
  OPEN_GL_2_OPEN_CL(functionVertex,)\
    OPEN_CL_EXECUTE_3(setFunction1D,functionVertex__OpenCL,,FUNCTION##__OpenCL,,factor,)\
  OPEN_CL_2_OPEN_GL(functionVertex,)\
  VISUALIZE_V(GL_LINE_STRIP,GL_FLOAT,functionVertex,,START,END)\
}

//#####################################################################################################################################################################################################

  /*set arrow color
      INDEX=color index (0,1,...)
      COLOR=arrow color*/
#define COLOR_ARROW(INDEX,COLOR) colorArrow(INDEX,COLOR[0][0],COLOR[0][1],COLOR[0][2],COLOR[0][3],COLOR[1][0],COLOR[1][1],COLOR[1][2],COLOR[1][3]);

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*get the real or imaginary part depending on keyi
      NUMBER=real,imaginary*/
#define PART(NUMBER) ((!keyi)?COMPLEX(NUMBER).real():COMPLEX(NUMBER).imag())

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*visualize field info
      LEFT          =left    field text
      LEFT_COLOR    =left    field text color
        0=blue  (basic field)
        1=red   (ancillary field, constraint)
        2=green (ancillary field, additional)
      CENTER        =central field text
        CENTER_COLOR=central field text color (same values as LEFT_COLOR)
      RIGHT         =right   field text
        RIGHT_COLOR =right   field text color (same values as LEFT_COLOR)
      FACTOR        =factor of central field
      OFFSET        =offset of central field*/
#define FIELD_INFO(LEFT,LEFT_COLOR,CENTER,CENTER_COLOR,RIGHT,RIGHT_COLOR,FACTOR,OFFSET)\
{\
    /*evaluate offset and format*/\
  char factor[20],offset[30];\
  if ((OFFSET)==0)\
  {\
    if ((FACTOR)==1) sprintf(factor,"");\
    else if ((FACTOR)>1) sprintf(factor,"%g * "  ,REAL(FACTOR));\
    else                 sprintf(factor,"%.2g * ",REAL(FACTOR));\
    sprintf(offset,"");\
  }\
  else\
    if ((FACTOR)==1)\
    {\
      sprintf(factor,"");\
      if (fabs(OFFSET)>1)\
      {\
        if ((OFFSET)>0) sprintf(offset," - %g", REAL(OFFSET));\
        else            sprintf(offset," + %g",-REAL(OFFSET));\
      }\
      else\
      {\
        if ((OFFSET)>0) sprintf(offset," - %.2g", REAL(OFFSET));\
        else            sprintf(offset," + %.2g",-REAL(OFFSET));\
      }\
    }\
    else\
    {\
      sprintf(factor,"%g * ( ",REAL(FACTOR));\
      if (fabs(OFFSET)>1)\
      {\
        if ((OFFSET)>0) sprintf(offset," - %g )", REAL(OFFSET));\
        else            sprintf(offset," + %g )",-REAL(OFFSET));\
      }\
      else\
      {\
        if ((OFFSET)>0) sprintf(offset," - %.2g )", REAL(OFFSET));\
        else            sprintf(offset," + %.2g )",-REAL(OFFSET));\
      }\
    }\
  \
    /*field info*/\
  screenText(glutGet(GLUT_WINDOW_WIDTH)/2-glutBitmapLength(GLUT_BITMAP_HELVETICA_18,(BYTE*)LEFT)/2-300,glutGet(GLUT_WINDOW_HEIGHT)-50,LEFT,0,GLUT_BITMAP_HELVETICA_18,\
                     .5+.4*(LEFT_COLOR==1),.5+.3*(LEFT_COLOR==2),.5+.5*(LEFT_COLOR==0),.2*fieldAlpha);\
  screenText(glutGet(GLUT_WINDOW_WIDTH)/2-( glutBitmapLength(GLUT_BITMAP_HELVETICA_18,(BYTE*)factor)\
                                           +glutBitmapLength(GLUT_BITMAP_HELVETICA_18,(BYTE*)CENTER)\
                                           +glutBitmapLength(GLUT_BITMAP_HELVETICA_18,(BYTE*)offset))/2,glutGet(GLUT_WINDOW_HEIGHT)-50,factor,0,GLUT_BITMAP_HELVETICA_18,1,1,1,.08*fieldAlpha);\
  screenText(0,glutGet(GLUT_WINDOW_HEIGHT)-50,CENTER,2,GLUT_BITMAP_HELVETICA_18,.5+.3*(CENTER_COLOR==1),.5+.2*(CENTER_COLOR==2),.5+.5*(CENTER_COLOR==0),.5*fieldAlpha);\
  screenText(0,glutGet(GLUT_WINDOW_HEIGHT)-50,offset,2,GLUT_BITMAP_HELVETICA_18,1,1,1,.08*fieldAlpha);\
  screenText(glutGet(GLUT_WINDOW_WIDTH)/2-glutBitmapLength(GLUT_BITMAP_HELVETICA_18,(BYTE*)RIGHT)/2+300,glutGet(GLUT_WINDOW_HEIGHT)-50,RIGHT,0,GLUT_BITMAP_HELVETICA_18,\
                     .5+.4*(RIGHT_COLOR==1),.5+.3*(RIGHT_COLOR==2),.5+.5*(RIGHT_COLOR==0),.2*fieldAlpha);\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*visualize field info (extended version)
      LEFT          =left    field text
      LEFT_COLOR    =left    field text color
        0=blue  (basic field)
        1=red   (ancillary field, constraint)
        2=green (ancillary field, additional)
      CENTER        =central field text
        CENTER_COLOR=central field text color (same values as LEFT_COLOR)
      RIGHT         =right   field text
        RIGHT_COLOR =right   field text color (same values as LEFT_COLOR)
      FACTOR        =factor of central field
      OFFSET        =offset of central field
      BRACKET_LEFT  =left  bracket
      BRACKET_RIGHT =right bracket
      ADDITIONAL    =additional field text*/
#define FIELD_INFO_EXTENDED(LEFT,LEFT_COLOR,CENTER,CENTER_COLOR,RIGHT,RIGHT_COLOR,FACTOR,OFFSET,BRACKET_LEFT,BRACKET_RIGHT,ADDITIONAL)\
{\
    /*evaluate offset and format*/\
  char factor[20],additional[20],bracket[20],offset[30];\
  if ((OFFSET)==0)\
  {\
    if ((FACTOR)==1) sprintf(factor,"");\
    else if ((FACTOR)>1) sprintf(factor,"%g * "  ,REAL(FACTOR));\
    else                 sprintf(factor,"%.2g * ",REAL(FACTOR));\
    sprintf(additional,ADDITIONAL);\
    sprintf(bracket,"");\
    sprintf(offset,"");\
  }\
  else\
    if ((FACTOR)==1)\
    {\
      sprintf(factor    ,"");\
      sprintf(additional,ADDITIONAL);\
      sprintf(bracket,"");\
      if (fabs(OFFSET)>1)\
      {\
        if ((OFFSET)>0) sprintf(offset," - %g", REAL(OFFSET));\
        else            sprintf(offset," + %g",-REAL(OFFSET));\
      }\
      else\
      {\
        if ((OFFSET)>0) sprintf(offset," - %.2g", REAL(OFFSET));\
        else            sprintf(offset," + %.2g",-REAL(OFFSET));\
      }\
    }\
    else\
    {\
      sprintf(factor    ,"%g * ",REAL(FACTOR));\
      sprintf(additional,ADDITIONAL);\
      sprintf(bracket,BRACKET_LEFT" ");\
      if (fabs(OFFSET)>1)\
      {\
        if ((OFFSET)>0) sprintf(offset," - %g " BRACKET_RIGHT, REAL(OFFSET));\
        else            sprintf(offset," + %g " BRACKET_RIGHT,-REAL(OFFSET));\
      }\
      else\
      {\
        if ((OFFSET)>0) sprintf(offset," - %.2g " BRACKET_RIGHT, REAL(OFFSET));\
        else            sprintf(offset," + %.2g " BRACKET_RIGHT,-REAL(OFFSET));\
      }\
    }\
  \
    /*field info*/\
  screenText(glutGet(GLUT_WINDOW_WIDTH)/2-glutBitmapLength(GLUT_BITMAP_HELVETICA_18,(BYTE*)LEFT)/2-300,glutGet(GLUT_WINDOW_HEIGHT)-50,LEFT,0,GLUT_BITMAP_HELVETICA_18,\
                     .5+.4*(LEFT_COLOR==1),.5+.3*(LEFT_COLOR==2),.5+.5*(LEFT_COLOR==0),.2*fieldAlpha);\
  screenText(glutGet(GLUT_WINDOW_WIDTH)/2-( glutBitmapLength(GLUT_BITMAP_HELVETICA_18,(BYTE*)factor)\
                                           +glutBitmapLength(GLUT_BITMAP_HELVETICA_18,(BYTE*)additional)\
                                           +glutBitmapLength(GLUT_BITMAP_HELVETICA_18,(BYTE*)bracket)\
                                           +glutBitmapLength(GLUT_BITMAP_HELVETICA_18,(BYTE*)CENTER)\
                                           +glutBitmapLength(GLUT_BITMAP_HELVETICA_18,(BYTE*)offset))/2,glutGet(GLUT_WINDOW_HEIGHT)-50,factor,0,GLUT_BITMAP_HELVETICA_18,1,1,1,.08*fieldAlpha);\
  screenText(0,glutGet(GLUT_WINDOW_HEIGHT)-50,additional,2,GLUT_BITMAP_HELVETICA_18,.5+.3*(CENTER_COLOR==1),.5+.2*(CENTER_COLOR==2),.5+.5*(CENTER_COLOR==0),.5*fieldAlpha);\
  screenText(0,glutGet(GLUT_WINDOW_HEIGHT)-50,bracket   ,2,GLUT_BITMAP_HELVETICA_18,1,1,1,.08*fieldAlpha);\
  screenText(0,glutGet(GLUT_WINDOW_HEIGHT)-50,CENTER    ,2,GLUT_BITMAP_HELVETICA_18,.5+.3*(CENTER_COLOR==1),.5+.2*(CENTER_COLOR==2),.5+.5*(CENTER_COLOR==0),.5*fieldAlpha);\
  screenText(0,glutGet(GLUT_WINDOW_HEIGHT)-50,offset    ,2,GLUT_BITMAP_HELVETICA_18,1,1,1,.08*fieldAlpha);\
  screenText(glutGet(GLUT_WINDOW_WIDTH)/2-glutBitmapLength(GLUT_BITMAP_HELVETICA_18,(BYTE*)RIGHT)/2+300,glutGet(GLUT_WINDOW_HEIGHT)-50,RIGHT,0,GLUT_BITMAP_HELVETICA_18,\
                     .5+.4*(RIGHT_COLOR==1),.5+.3*(RIGHT_COLOR==2),.5+.5*(RIGHT_COLOR==0),.2*fieldAlpha);\
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*compute offset and field multiplication factor and offset
      OFFSET			 =computed offset (evaluated only for TYPE_OFFSET==1)
      FACTOR       =computed factor
      TYPE         =field type in {N_REAL, N_COMPLEX, N_VECTOR, N_C_VECTOR}
      FIELD        =scanned field
      BRACKETS     =[...] determines which GPU array is chosen
      MANUAL_OFFSET=manual offset the field is first reduced by (used only for TYPE_OFFSET==0)
      MANUAL_FACTOR=additional manual factor
      TYPE_OFFSET
        0=manual
        1=automatic
      CHANGE_FACTOR=change factor?*/
#define COMPUTE_OFFSET_FACTOR(OFFSET,FACTOR,TYPE,FIELD,BRACKETS,MANUAL_OFFSET,MANUAL_FACTOR,TYPE_OFFSET,CHANGE_FACTOR)\
{\
  static bool first=true;\
  if (first || keyUp || FACTOR==INFINITY)\
  {\
    first=false;\
    \
      /*set scan resolution*/\
    INT resolution;\
    if (initialResolution) resolution=INITIAL_SCAN_RESOLUTION;\
    else                   resolution=SCAN_RESOLUTION;\
    \
      /*compute maximum*/\
    returnLong[0]=0;\
    CPU_2_GPU_OPEN_CL(unsigned long,returnLong,)\
      if ((TYPE==N_REAL) || (TYPE==N_COMPLEX))\
      {\
        REAL offset;\
        if (TYPE_OFFSET==1)\
        {\
          if (TYPE==N_REAL)\
          {\
            clSetKernelArg(getAverageReal,2,sizeof(returnLong__OpenCL),&returnLong__OpenCL);\
            OPEN_CL_EXECUTE_2(getAverageReal,FIELD##__OpenCL,BRACKETS,resolution,)\
          }\
          else\
          {\
            const char use_real_part=!keyi;\
            clSetKernelArg(getAverageComplex,3,sizeof(returnLong__OpenCL),&returnLong__OpenCL);\
            OPEN_CL_EXECUTE_3(getAverageComplex,FIELD##__OpenCL,BRACKETS,resolution,,use_real_part,)\
          }\
          GPU_2_CPU_OPEN_CL(unsigned long,returnLong,)\
            INT numberX=1+(XS-1)/resolution,\
                numberY=1+(YS-1)/resolution,\
                numberZ=1+(ZS-1)/resolution;\
            offset=returnLong[0]/REAL(FACTOR_REAL_INT)/(numberX*numberY*numberZ);\
            returnLong[0]=0;\
          CPU_2_GPU_OPEN_CL(unsigned long,returnLong,)\
          OFFSET=offset;\
        }\
        else offset=MANUAL_OFFSET;\
        if (TYPE==N_REAL)\
        {\
          clSetKernelArg(getMaxAbsReal,3,sizeof(returnLong__OpenCL),&returnLong__OpenCL);\
          OPEN_CL_EXECUTE_3(getMaxAbsReal,FIELD##__OpenCL,BRACKETS,resolution,,offset,)\
        }\
        else\
        {\
          const char use_real_part=!keyi;\
          clSetKernelArg(getMaxAbsComplex,4,sizeof(returnLong__OpenCL),&returnLong__OpenCL);\
          OPEN_CL_EXECUTE_4(getMaxAbsComplex,FIELD##__OpenCL,BRACKETS,resolution,,offset,,use_real_part,)\
        }\
      }\
      else\
      {\
        if (TYPE==N_VECTOR)\
        {\
          clSetKernelArg(getMaxLengthReal,2,sizeof(returnLong__OpenCL),&returnLong__OpenCL);\
          OPEN_CL_EXECUTE_2(getMaxLengthReal,FIELD##__OpenCL,BRACKETS,resolution,)\
        }\
        else\
        {\
          const char use_real_part=!keyi;\
          clSetKernelArg(getMaxLengthComplex,3,sizeof(returnLong__OpenCL),&returnLong__OpenCL);\
          OPEN_CL_EXECUTE_3(getMaxLengthComplex,FIELD##__OpenCL,BRACKETS,resolution,,use_real_part,)\
        }\
        GPU_2_CPU_OPEN_CL(unsigned long,returnLong,)\
      }\
    GPU_2_CPU_OPEN_CL(unsigned long,returnLong,)\
    \
      /*compute factor*/\
    if (!CHANGE_FACTOR) firstMaximum=returnLong[0];\
    else\
    {\
      REAL globalFactor= ((TYPE==N_REAL  ) || (TYPE==N_COMPLEX ) && !keyi)*GLOBAL_FACTOR_REAL_PART       +((TYPE==N_COMPLEX ) && keyi)*GLOBAL_FACTOR_IMAGINARY_PART\
                        +((TYPE==N_VECTOR) || (TYPE==N_C_VECTOR) && !keyi)*GLOBAL_FACTOR_VECTOR_REAL_PART+((TYPE==N_C_VECTOR) && keyi)*GLOBAL_FACTOR_VECTOR_IMAGINARY_PART;\
      REAL newFactor=globalFactor*MANUAL_FACTOR/(REAL(firstMaximum+returnLong[0])/FACTOR_REAL_INT/(1+(firstMaximum!=0)));\
      static bool old_keyi=false;\
      if (initialResolution || calculations<=3 || keyi!=old_keyi) FACTOR=                                       newFactor; /*<=3 to get some delayed configurations to work*/\
      else                                                        FACTOR=(1-FACTOR_CHANGE)*FACTOR+FACTOR_CHANGE*newFactor;\
      old_keyi=keyi;\
      if (FACTOR>1e13) FACTOR=1.1e13;\
      firstMaximum=0;\
    }\
  }\
}

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //component helper macros
#ifndef USE_IMAGINARY_PART
  #define CX ".x"
  #define CY ".y"
  #define CZ ".z"
#else
  #define CX ".s04"
  #define CY ".s15"
  #define CZ ".s26"
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //1+0*i
#ifndef USE_IMAGINARY_PART
  #define ONE S_REAL" one=1;\n"
#else
  #define ONE S_COMPLEX" one=("S_COMPLEX")(1,0);\n"
#endif

//#####################################################################################################################################################################################################

  //d_a-derivative
#if SPATIAL_ORDER==0
     //2nd order due to the line after (6.21) of the book of Baumgarte
  #ifndef YS
    #define d_x(FIELD,COMPONENT) "((" FIELD "[gXP1  ]" COMPONENT "-" FIELD "[gXM1  ]" COMPONENT ")*i2DA)"
  #else
    #define d_x(FIELD,COMPONENT) "((" FIELD "[gXP1YZ]" COMPONENT "-" FIELD "[gXM1YZ]" COMPONENT ")*i2DA.x)"
    #define d_y(FIELD,COMPONENT) "((" FIELD "[gXYP1Z]" COMPONENT "-" FIELD "[gXYM1Z]" COMPONENT ")*i2DA.y)"
    #define d_z(FIELD,COMPONENT) "((" FIELD "[gXYZP1]" COMPONENT "-" FIELD "[gXYZM1]" COMPONENT ")*i2DA.z)"
  #endif
#else
    //see (6.23) of the book of Baumgarte
  #ifndef YS
    #define d_x(FIELD,COMPONENT) "((" FIELD "[gXM2  ]" COMPONENT "-8*" FIELD "[gXM1  ]" COMPONENT "+8*" FIELD "[gXP1  ]" COMPONENT "-" FIELD "[gXP2  ]" COMPONENT ")*i2DA/6)"
  #else
    #define d_x(FIELD,COMPONENT) "((" FIELD "[gXM2YZ]" COMPONENT "-8*" FIELD "[gXM1YZ]" COMPONENT "+8*" FIELD "[gXP1YZ]" COMPONENT "-" FIELD "[gXP2YZ]" COMPONENT ")*i2DA.x/6)"
    #define d_y(FIELD,COMPONENT) "((" FIELD "[gXYM2Z]" COMPONENT "-8*" FIELD "[gXYM1Z]" COMPONENT "+8*" FIELD "[gXYP1Z]" COMPONENT "-" FIELD "[gXYP2Z]" COMPONENT ")*i2DA.y/6)"
    #define d_z(FIELD,COMPONENT) "((" FIELD "[gXYZM2]" COMPONENT "-8*" FIELD "[gXYZM1]" COMPONENT "+8*" FIELD "[gXYZP1]" COMPONENT "-" FIELD "[gXYZP2]" COMPONENT ")*i2DA.z/6)"
  #endif
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //d_ab-derivative
#if SPATIAL_ORDER==0
     //2nd order due to the line after (6.22) of the book of Baumgarte for a=b and due to applying d_a twice for a!=b
  #ifndef YS
    #define d_xx(FIELD,COMPONENT) "((" FIELD "[gXP1  ]" COMPONENT "+" FIELD "[gXM1  ]" COMPONENT "-2*" FIELD "[gPosition]" COMPONENT ")*iDA2)"
  #else
    #define d_xx(FIELD,COMPONENT) "((" FIELD "[gXP1YZ]" COMPONENT "+" FIELD "[gXM1YZ]" COMPONENT "-2*" FIELD "[gPosition]" COMPONENT ")*iDA2.x)"
    #define d_yy(FIELD,COMPONENT) "((" FIELD "[gXYP1Z]" COMPONENT "+" FIELD "[gXYM1Z]" COMPONENT "-2*" FIELD "[gPosition]" COMPONENT ")*iDA2.y)"
    #define d_zz(FIELD,COMPONENT) "((" FIELD "[gXYZP1]" COMPONENT "+" FIELD "[gXYZM1]" COMPONENT "-2*" FIELD "[gPosition]" COMPONENT ")*iDA2.z)"
    #define d_xy(FIELD,COMPONENT) "((" FIELD "[gXM1YM1Z]" COMPONENT "-" FIELD "[gXM1YP1Z]" COMPONENT "-" FIELD "[gXP1YM1Z]" COMPONENT "+" FIELD "[gXP1YP1Z]" COMPONENT ")*i2DA.x*i2DA.y)"
    #define d_xz(FIELD,COMPONENT) "((" FIELD "[gXM1YZM1]" COMPONENT "-" FIELD "[gXM1YZP1]" COMPONENT "-" FIELD "[gXP1YZM1]" COMPONENT "+" FIELD "[gXP1YZP1]" COMPONENT ")*i2DA.x*i2DA.z)"
    #define d_yz(FIELD,COMPONENT) "((" FIELD "[gXYM1ZM1]" COMPONENT "-" FIELD "[gXYM1ZP1]" COMPONENT "-" FIELD "[gXYP1ZM1]" COMPONENT "+" FIELD "[gXYP1ZP1]" COMPONENT ")*i2DA.y*i2DA.z)"
  #endif
#else
    //see (2.3) and (2.4) of Zlochower et al 2008
  #ifndef YS
    #define d_xx(FIELD,COMPONENT) "((-" FIELD "[gXM2  ]" COMPONENT "+16*" FIELD "[gXM1  ]" COMPONENT "-30*" FIELD "[gPosition]" COMPONENT "+16*" FIELD "[gXP1  ]" COMPONENT "-" FIELD "[gXP2  ]" COMPONENT ")*iDA2/12)"
  #else
    #define d_xx(FIELD,COMPONENT) "((-" FIELD "[gXM2YZ]" COMPONENT "+16*" FIELD "[gXM1YZ]" COMPONENT "-30*" FIELD "[gPosition]" COMPONENT "+16*" FIELD "[gXP1YZ]" COMPONENT "-" FIELD "[gXP2YZ]" COMPONENT ")*iDA2.x/12)"
    #define d_yy(FIELD,COMPONENT) "((-" FIELD "[gXYM2Z]" COMPONENT "+16*" FIELD "[gXYM1Z]" COMPONENT "-30*" FIELD "[gPosition]" COMPONENT "+16*" FIELD "[gXYP1Z]" COMPONENT "-" FIELD "[gXYP2Z]" COMPONENT ")*iDA2.y/12)"
    #define d_zz(FIELD,COMPONENT) "((-" FIELD "[gXYZM2]" COMPONENT "+16*" FIELD "[gXYZM1]" COMPONENT "-30*" FIELD "[gPosition]" COMPONENT "+16*" FIELD "[gXYZP1]" COMPONENT "-" FIELD "[gXYZP2]" COMPONENT ")*iDA2.z/12)"
    #define d_xy(FIELD,COMPONENT) "(( 64*( " FIELD "[gXM1YM1Z]" COMPONENT "-" FIELD "[gXM1YP1Z]" COMPONENT "-" FIELD "[gXP1YM1Z]" COMPONENT "+" FIELD "[gXP1YP1Z]" COMPONENT ")"\
                                  "  + 8*(-" FIELD "[gXM1YM2Z]" COMPONENT "+" FIELD "[gXM1YP2Z]" COMPONENT "+" FIELD "[gXP1YM2Z]" COMPONENT "-" FIELD "[gXP1YP2Z]" COMPONENT ""\
                                  "       -" FIELD "[gXM2YM1Z]" COMPONENT "+" FIELD "[gXM2YP1Z]" COMPONENT "+" FIELD "[gXP2YM1Z]" COMPONENT "-" FIELD "[gXP2YP1Z]" COMPONENT ")"\
                                  "	 +     " FIELD "[gXM2YM2Z]" COMPONENT "-" FIELD "[gXM2YP2Z]" COMPONENT "-" FIELD "[gXP2YM2Z]" COMPONENT "+" FIELD "[gXP2YP2Z]" COMPONENT " )*i2DA.x*i2DA.y/36)"
    #define d_xz(FIELD,COMPONENT) "( (64*( " FIELD "[gXM1YZM1]" COMPONENT "-" FIELD "[gXM1YZP1]" COMPONENT "-" FIELD "[gXP1YZM1]" COMPONENT "+" FIELD "[gXP1YZP1]" COMPONENT ")"\
                                  " +  8*(-" FIELD "[gXM1YZM2]" COMPONENT "+" FIELD "[gXM1YZP2]" COMPONENT "+" FIELD "[gXP1YZM2]" COMPONENT "-" FIELD "[gXP1YZP2]" COMPONENT ""\
                                  "	      -" FIELD "[gXM2YZM1]" COMPONENT "+" FIELD "[gXM2YZP1]" COMPONENT "+" FIELD "[gXP2YZM1]" COMPONENT "-" FIELD "[gXP2YZP1]" COMPONENT ")"\
                                  "	+	     " FIELD "[gXM2YZM2]" COMPONENT "-" FIELD "[gXM2YZP2]" COMPONENT "-" FIELD "[gXP2YZM2]" COMPONENT "+" FIELD "[gXP2YZP2]" COMPONENT " )*i2DA.x*i2DA.z/36)"
    #define d_yz(FIELD,COMPONENT) "( (64*( " FIELD "[gXYM1ZM1]" COMPONENT "-" FIELD "[gXYM1ZP1]" COMPONENT "-" FIELD "[gXYP1ZM1]" COMPONENT "+" FIELD "[gXYP1ZP1]" COMPONENT ")"\
                                  " +  8*(-" FIELD "[gXYM1ZM2]" COMPONENT "+" FIELD "[gXYM1ZP2]" COMPONENT "+" FIELD "[gXYP1ZM2]" COMPONENT "-" FIELD "[gXYP1ZP2]" COMPONENT ""\
                                  "	      -" FIELD "[gXYM2ZM1]" COMPONENT "+" FIELD "[gXYM2ZP1]" COMPONENT "+" FIELD "[gXYP2ZM1]" COMPONENT "-" FIELD "[gXYP2ZP1]" COMPONENT ")"\
                                  "	+	     " FIELD "[gXYM2ZM2]" COMPONENT "-" FIELD "[gXYM2ZP2]" COMPONENT "-" FIELD "[gXYP2ZM2]" COMPONENT "+" FIELD "[gXYP2ZP2]" COMPONENT " )*i2DA.y*i2DA.z/36)"
  #endif
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //d_a^6-derivative times iDA5 (required only for Kreiss-Oliger dissipation and thus only 2nd order, see (@L45.1+2))
#ifndef YS
  #define d_x6T(FIELD,COMPONENT) "(( " FIELD "[gXP3]" COMPONENT "-6*" FIELD "[gXP2]" COMPONENT "+15*" FIELD "[gXP1]" COMPONENT "-20*" FIELD "[gPosition]" COMPONENT "\
                                    +" FIELD "[gXM3]" COMPONENT "-6*" FIELD "[gXM2]" COMPONENT "+15*" FIELD "[gXM1]" COMPONENT "                                     )*iDA)"
  #define d_y6T(FIELD,COMPONENT) "(( " FIELD "[gYP3]" COMPONENT "-6*" FIELD "[gYP2]" COMPONENT "+15*" FIELD "[gYP1]" COMPONENT "-20*" FIELD "[gPosition]" COMPONENT "\
                                    +" FIELD "[gYM3]" COMPONENT "-6*" FIELD "[gYM2]" COMPONENT "+15*" FIELD "[gYM1]" COMPONENT "                                     )*iDA)"
  #define d_z6T(FIELD,COMPONENT) "(( " FIELD "[gZP3]" COMPONENT "-6*" FIELD "[gZP2]" COMPONENT "+15*" FIELD "[gZP1]" COMPONENT "-20*" FIELD "[gPosition]" COMPONENT "\
                                    +" FIELD "[gZM3]" COMPONENT "-6*" FIELD "[gZM2]" COMPONENT "+15*" FIELD "[gZM1]" COMPONENT "                                     )*iDA)"
#else
  #define d_x6T(FIELD,COMPONENT) "(( " FIELD "[gXP3YZ]" COMPONENT "-6*" FIELD "[gXP2YZ]" COMPONENT "+15*" FIELD "[gXP1YZ]" COMPONENT "-20*" FIELD "[gPosition]" COMPONENT "\
                                    +" FIELD "[gXM3YZ]" COMPONENT "-6*" FIELD "[gXM2YZ]" COMPONENT "+15*" FIELD "[gXM1YZ]" COMPONENT "                                     )*iDA.x)"
  #define d_y6T(FIELD,COMPONENT) "(( " FIELD "[gXYP3Z]" COMPONENT "-6*" FIELD "[gXYP2Z]" COMPONENT "+15*" FIELD "[gXYP1Z]" COMPONENT "-20*" FIELD "[gPosition]" COMPONENT "\
                                    +" FIELD "[gXYM3Z]" COMPONENT "-6*" FIELD "[gXYM2Z]" COMPONENT "+15*" FIELD "[gXYM1Z]" COMPONENT "                                     )*iDA.y)"
  #define d_z6T(FIELD,COMPONENT) "(( " FIELD "[gXYZP3]" COMPONENT "-6*" FIELD "[gXYZP2]" COMPONENT "+15*" FIELD "[gXYZP1]" COMPONENT "-20*" FIELD "[gPosition]" COMPONENT "\
                                    +" FIELD "[gXYZM3]" COMPONENT "-6*" FIELD "[gXYZM2]" COMPONENT "+15*" FIELD "[gXYZM1]" COMPONENT "                                     )*iDA.z)"
#endif

//#####################################################################################################################################################################################################
  //basic physical variable update method (D=with numerical dissipation)
#if INTEGRATOR==0 || INTEGRATOR==2
  #define UPDATE       "+=dT*"
  #if DISSIPATION==0
    #define UPDATE_D    "+=dT*("
    #define UPDATE_D_x  "+=dT*("
    #define UPDATE_D_y  "+=dT*("
    #define UPDATE_D_z  "+=dT*("
    #define UPDATE_D_X  "+=dT*("
    #define UPDATE_D_Y  "+=dT*("
    #define UPDATE_D_Z  "+=dT*("
    #define UPDATE_D_xx "+=dT*("
    #define UPDATE_D_xy "+=dT*("
    #define UPDATE_D_xz "+=dT*("
    #define UPDATE_D_yy "+=dT*("
    #define UPDATE_D_yz "+=dT*("
    #define UPDATE_D_zz "+=dT*("
  #else
    #define UPDATE_D    "+=dT*("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs","")"+"d_y6T("lhs","")"+"d_z6T("lhs","")")+"
    #define UPDATE_D_x  "+=dT*("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_x","")"+"d_y6T("lhs_x","")"+"d_z6T("lhs_x","")")+"
    #define UPDATE_D_y  "+=dT*("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_y","")"+"d_y6T("lhs_y","")"+"d_z6T("lhs_y","")")+"
    #define UPDATE_D_z  "+=dT*("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_z","")"+"d_y6T("lhs_z","")"+"d_z6T("lhs_z","")")+"
    #define UPDATE_D_X  "+=dT*("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_X","")"+"d_y6T("lhs_X","")"+"d_z6T("lhs_X","")")+"
    #define UPDATE_D_Y  "+=dT*("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_Y","")"+"d_y6T("lhs_Y","")"+"d_z6T("lhs_Y","")")+"
    #define UPDATE_D_Z  "+=dT*("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_Z","")"+"d_y6T("lhs_Z","")"+"d_z6T("lhs_Z","")")+"
    #define UPDATE_D_xx "+=dT*("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_xx","")"+"d_y6T("lhs_xx","")"+"d_z6T("lhs_xx","")")+"
    #define UPDATE_D_xy "+=dT*("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_xy","")"+"d_y6T("lhs_xy","")"+"d_z6T("lhs_xy","")")+"
    #define UPDATE_D_xz "+=dT*("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_xz","")"+"d_y6T("lhs_xz","")"+"d_z6T("lhs_xz","")")+"
    #define UPDATE_D_yy "+=dT*("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_yy","")"+"d_y6T("lhs_yy","")"+"d_z6T("lhs_yy","")")+"
    #define UPDATE_D_yz "+=dT*("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_yz","")"+"d_y6T("lhs_yz","")"+"d_z6T("lhs_yz","")")+"
    #define UPDATE_D_zz "+=dT*("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_zz","")"+"d_y6T("lhs_zz","")"+"d_z6T("lhs_zz","")")+"
  #endif
#else
  #define UPDATE "="
  #if DISSIPATION==0
    #define UPDATE_D    "=("
    #define UPDATE_D_x  "=("
    #define UPDATE_D_y  "=("
    #define UPDATE_D_z  "=("
    #define UPDATE_D_X  "=("
    #define UPDATE_D_Y  "=("
    #define UPDATE_D_Z  "=("
    #define UPDATE_D_xx "=("
    #define UPDATE_D_xy "=("
    #define UPDATE_D_xz "=("
    #define UPDATE_D_yy "=("
    #define UPDATE_D_yz "=("
    #define UPDATE_D_zz "=("
  #else
    #define UPDATE_D    "=("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs","")"+"d_y6T("lhs","")"+"d_z6T("lhs","")")+"
    #define UPDATE_D_x  "=("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_x","")"+"d_y6T("lhs_x","")"+"d_z6T("lhs_x","")")+"
    #define UPDATE_D_y  "=("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_y","")"+"d_y6T("lhs_y","")"+"d_z6T("lhs_y","")")+"
    #define UPDATE_D_z  "=("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_z","")"+"d_y6T("lhs_z","")"+"d_z6T("lhs_z","")")+"
    #define UPDATE_D_X  "=("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_X","")"+"d_y6T("lhs_X","")"+"d_z6T("lhs_X","")")+"
    #define UPDATE_D_Y  "=("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_Y","")"+"d_y6T("lhs_Y","")"+"d_z6T("lhs_Y","")")+"
    #define UPDATE_D_Z  "=("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_Z","")"+"d_y6T("lhs_Z","")"+"d_z6T("lhs_Z","")")+"
    #define UPDATE_D_xx "=("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_xx","")"+"d_y6T("lhs_xx","")"+"d_z6T("lhs_xx","")")+"
    #define UPDATE_D_xy "=("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_xy","")"+"d_y6T("lhs_xy","")"+"d_z6T("lhs_xy","")")+"
    #define UPDATE_D_xz "=("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_xz","")"+"d_y6T("lhs_xz","")"+"d_z6T("lhs_xz","")")+"
    #define UPDATE_D_yy "=("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_yy","")"+"d_y6T("lhs_yy","")"+"d_z6T("lhs_yy","")")+"
    #define UPDATE_D_yz "=("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_yz","")"+"d_y6T("lhs_yz","")"+"d_z6T("lhs_yz","")")+"
    #define UPDATE_D_zz "=("QUOTE_VALUE(DISSIPATION_FACTOR)"*("d_x6T("lhs_zz","")"+"d_y6T("lhs_zz","")"+"d_z6T("lhs_zz","")")+"
  #endif
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //continue basic physical variable update method
#if INTEGRATOR==0 || INTEGRATOR==2
  #define C_UPDATE "+=dT*"
#else
  #define C_UPDATE "+="
#endif

//#####################################################################################################################################################################################################
  //the versions below take the spatial order into account

  //begin OpenCL array kernel in which a d_a-derivative is used
#if SPATIAL_ORDER==0
  #define OPEN_CL_BEGIN_S1_1D  OPEN_CL_BEGIN_1_1D
  #define OPEN_CL_BEGIN_S1_3D  OPEN_CL_BEGIN_1_3D
#else
  #define OPEN_CL_BEGIN_S1_1D  OPEN_CL_BEGIN_12_1D
  #define OPEN_CL_BEGIN_S1_3D  OPEN_CL_BEGIN_12_3D
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel in which a d_a- and d_ab-derivative are used
#if SPATIAL_ORDER==0
  #define OPEN_CL_BEGIN_S12_1D OPEN_CL_BEGIN_1_1D
  #define OPEN_CL_BEGIN_S12_3D OPEN_CL_BEGIN_11_3D
#else
  #define OPEN_CL_BEGIN_S12_1D OPEN_CL_BEGIN_12_1D
  #define OPEN_CL_BEGIN_S12_3D OPEN_CL_BEGIN_1122M_3D
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel in which a d_aa-derivative is used
#if SPATIAL_ORDER==0
  #define OPEN_CL_BEGIN_SE_1D  OPEN_CL_BEGIN_S1_1D
  #define OPEN_CL_BEGIN_SE_3D  OPEN_CL_BEGIN_S1_3D
#else
  #define OPEN_CL_BEGIN_SE_1D  OPEN_CL_BEGIN_S1_1D
  #define OPEN_CL_BEGIN_SE_3D  OPEN_CL_BEGIN_S1_3D
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel in which a d_a- and d_aa-derivative are used
#if SPATIAL_ORDER==0
  #define OPEN_CL_BEGIN_S1E_3D OPEN_CL_BEGIN_S1_3D
#else
  #define OPEN_CL_BEGIN_S1E_3D OPEN_CL_BEGIN_S1_3D
#endif

//#####################################################################################################################################################################################################
  //the versions below take the spatial order and radiative boundary condition into account

  //begin OpenCL array kernel without derivatives
#if !RADIATION_BOUNDARY
  #define OPEN_CL_BEGIN_R0_1D\
    OPEN_CL_BEGIN_0_1D
  #define OPEN_CL_BEGIN_R0_3D\
    OPEN_CL_BEGIN_0_3D
#else
  #define OPEN_CL_BEGIN_R0_1D\
    OPEN_CL_BEGIN_1_1D\
      "if (gX>0 && gX<sizeX-1)\n"\
      "{\n"
  #define OPEN_CL_BEGIN_R0_3D\
    OPEN_CL_BEGIN_1_3D\
      "if (gX>0 && gY>0 && gZ>0 && gX<sizeX-1 && gY<sizeY-1 && gZ<sizeZ-1)\n"\
      "{\n"
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel in which a d_a-derivative is used
#if !RADIATION_BOUNDARY
  #define OPEN_CL_BEGIN_R1_1D\
    OPEN_CL_BEGIN_S1_1D
  #define OPEN_CL_BEGIN_R1_3D\
    OPEN_CL_BEGIN_S1_3D
#else
  #define OPEN_CL_BEGIN_R1_1D\
    OPEN_CL_BEGIN_S1_1D\
      "if (gX>0 && gX<sizeX-1)\n"\
      "{\n"
  #define OPEN_CL_BEGIN_R1_3D\
    OPEN_CL_BEGIN_S1_3D\
      "if (gX>0 && gY>0 && gZ>0 && gX<sizeX-1 && gY<sizeY-1 && gZ<sizeZ-1)\n"\
      "{\n"
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel in which a d_a- and d_ab-derivative are used
#if !RADIATION_BOUNDARY
  #define OPEN_CL_BEGIN_R12_1D\
    OPEN_CL_BEGIN_S12_1D
  #define OPEN_CL_BEGIN_R12_3D\
    OPEN_CL_BEGIN_S12_3D
#else
  #define OPEN_CL_BEGIN_R12_1D\
    OPEN_CL_BEGIN_S12_1D\
      "if (gX>0 && gX<sizeX-1)\n"\
      "{\n"
  #define OPEN_CL_BEGIN_R12_3D\
    OPEN_CL_BEGIN_S12_3D\
      "if (gX>0 && gY>0 && gZ>0 && gX<sizeX-1 && gY<sizeY-1 && gZ<sizeZ-1)\n"\
      "{\n"
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel in which a d_aa-derivative is used
#if !RADIATION_BOUNDARY
  #define OPEN_CL_BEGIN_RE_1D\
    OPEN_CL_BEGIN_SE_1D
  #define OPEN_CL_BEGIN_RE_3D\
    OPEN_CL_BEGIN_SE_3D
#else
  #define OPEN_CL_BEGIN_RE_1D\
    OPEN_CL_BEGIN_S12_1D\
      "if (gX>0 && gX<sizeX-1)\n"\
      "{\n"
  #define OPEN_CL_BEGIN_RE_3D\
    OPEN_CL_BEGIN_S1E_3D\
      "if (gX>0 && gY>0 && gZ>0 && gX<sizeX-1 && gY<sizeY-1 && gZ<sizeZ-1)\n"\
      "{\n"
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel in which a d_a- and d_aa-derivative are used
#if !RADIATION_BOUNDARY
  #define OPEN_CL_BEGIN_R1E_3D\
    OPEN_CL_BEGIN_S1E_3D
#else
  #define OPEN_CL_BEGIN_R1E_3D\
    OPEN_CL_BEGIN_S1E_3D\
      "if (gX>0 && gY>0 && gZ>0 && gX<sizeX-1 && gY<sizeY-1 && gZ<sizeZ-1)\n"\
      "{\n"
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel based on OPEN_CL_BEGIN_112_3D
#if !RADIATION_BOUNDARY
  #define OPEN_CL_BEGIN_R112_3D\
    OPEN_CL_BEGIN_112_3D
#else
  #define OPEN_CL_BEGIN_R112_3D\
    OPEN_CL_BEGIN_112_3D\
      "if (gX>0 && gY>0 && gZ>0 && gX<sizeX-1 && gY<sizeY-1 && gZ<sizeZ-1)\n"\
      "{\n"
#endif

//#####################################################################################################################################################################################################
  //the versions below take the spatial order and numerical dissipation into account

  //begin OpenCL array kernel without derivatives
#if DISSIPATION==0
  #define OPEN_CL_BEGIN_D0_1D  OPEN_CL_BEGIN_0_1D
  #define OPEN_CL_BEGIN_D0_3D  OPEN_CL_BEGIN_0_3D
#else
  #define OPEN_CL_BEGIN_D0_1D  OPEN_CL_BEGIN_123_1D
  #define OPEN_CL_BEGIN_D0_3D  OPEN_CL_BEGIN_123_3D
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel in which a d_a-derivative is used
#if DISSIPATION==0
  #define OPEN_CL_BEGIN_D1_1D  OPEN_CL_BEGIN_S1_1D
  #define OPEN_CL_BEGIN_D1_3D  OPEN_CL_BEGIN_S1_3D
#else
  #define OPEN_CL_BEGIN_D1_1D  OPEN_CL_BEGIN_123_1D
  #define OPEN_CL_BEGIN_D1_3D  OPEN_CL_BEGIN_123_3D
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel in which a d_a- and d_ab-derivative are used
#if DISSIPATION==0
  #define OPEN_CL_BEGIN_D12_1D OPEN_CL_BEGIN_S12_1D
  #define OPEN_CL_BEGIN_D12_3D OPEN_CL_BEGIN_S12_3D
#else
  #define OPEN_CL_BEGIN_D12_1D OPEN_CL_BEGIN_123_1D
  #if SPATIAL_ORDER==0
    #define OPEN_CL_BEGIN_D12_3D OPEN_CL_BEGIN_1123_3D
  #else
    #define OPEN_CL_BEGIN_D12_3D OPEN_CL_BEGIN_11223M_3D
  #endif
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel in which a d_aa-derivative is used
#if DISSIPATION==0
  #define OPEN_CL_BEGIN_DE_1D  OPEN_CL_BEGIN_D1_1D
  #define OPEN_CL_BEGIN_DE_3D  OPEN_CL_BEGIN_D1_3D
#else
  #define OPEN_CL_BEGIN_DE_1D  OPEN_CL_BEGIN_D1_1D
  #define OPEN_CL_BEGIN_DE_3D  OPEN_CL_BEGIN_D1_3D
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel in which a d_a- and d_aa-derivative are used
#if DISSIPATION==0
  #define OPEN_CL_BEGIN_D1E_3D OPEN_CL_BEGIN_D1_3D
#else
  #define OPEN_CL_BEGIN_D1E_3D OPEN_CL_BEGIN_D1_3D
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel based on OPEN_CL_BEGIN_112_3D
#if DISSIPATION==0
  #define OPEN_CL_BEGIN_D112_3D OPEN_CL_BEGIN_112_3D
#else
  #define OPEN_CL_BEGIN_D112_3D OPEN_CL_BEGIN_1123_3D
#endif

//#####################################################################################################################################################################################################
  //the versions below take the spatial oder, radiative boundary condition and numerical dissipation into account

  //begin OpenCL array kernel without derivatives
#if !RADIATION_BOUNDARY
  #define OPEN_CL_BEGIN_RD0_1D\
    OPEN_CL_BEGIN_D0_1D
  #define OPEN_CL_BEGIN_RD0_3D\
    OPEN_CL_BEGIN_D0_3D
#else
  #define OPEN_CL_BEGIN_RD0_1D\
    OPEN_CL_BEGIN_D1_1D\
      "if (gX>0 && gX<sizeX-1)\n"\
      "{\n"
  #define OPEN_CL_BEGIN_RD0_3D\
    OPEN_CL_BEGIN_D1_3D\
      "if (gX>0 && gY>0 && gZ>0 && gX<sizeX-1 && gY<sizeY-1 && gZ<sizeZ-1)\n"\
      "{\n"
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel in which a d_a-derivative is used
#if !RADIATION_BOUNDARY
  #define OPEN_CL_BEGIN_RD1_1D\
    OPEN_CL_BEGIN_D1_1D
  #define OPEN_CL_BEGIN_RD1_3D\
    OPEN_CL_BEGIN_D1_3D
#else
  #define OPEN_CL_BEGIN_RD1_1D\
    OPEN_CL_BEGIN_D1_1D\
      "if (gX>0 && gX<sizeX-1)\n"\
      "{\n"
  #define OPEN_CL_BEGIN_RD1_3D\
    OPEN_CL_BEGIN_D1_3D\
      "if (gX>0 && gY>0 && gZ>0 && gX<sizeX-1 && gY<sizeY-1 && gZ<sizeZ-1)\n"\
      "{\n"
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel in which a d_a- and d_ab-derivative are used
#if !RADIATION_BOUNDARY
  #define OPEN_CL_BEGIN_RD12_1D\
    OPEN_CL_BEGIN_D12_1D
  #define OPEN_CL_BEGIN_RD12_3D\
    OPEN_CL_BEGIN_D12_3D
#else
  #define OPEN_CL_BEGIN_RD12_1D\
    OPEN_CL_BEGIN_D12_1D\
      "if (gX>0 && gX<sizeX-1)\n"\
      "{\n"
  #define OPEN_CL_BEGIN_RD12_3D\
    OPEN_CL_BEGIN_D12_3D\
      "if (gX>0 && gY>0 && gZ>0 && gX<sizeX-1 && gY<sizeY-1 && gZ<sizeZ-1)\n"\
      "{\n"
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel in which a d_aa-derivative is used
#if !RADIATION_BOUNDARY
  #define OPEN_CL_BEGIN_RDE_1D\
    OPEN_CL_BEGIN_DE_1D
  #define OPEN_CL_BEGIN_RDE_3D\
    OPEN_CL_BEGIN_DE_3D
#else
  #define OPEN_CL_BEGIN_RDE_1D\
    OPEN_CL_BEGIN_D12_1D\
      "if (gX>0 && gX<sizeX-1)\n"\
      "{\n"
  #define OPEN_CL_BEGIN_RDE_3D\
    OPEN_CL_BEGIN_D1E_3D\
      "if (gX>0 && gY>0 && gZ>0 && gX<sizeX-1 && gY<sizeY-1 && gZ<sizeZ-1)\n"\
      "{\n"
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel in which a d_a- and d_aa-derivative are used
#if !RADIATION_BOUNDARY
  #define OPEN_CL_BEGIN_RD1E_3D\
    OPEN_CL_BEGIN_D1E_3D
#else
  #define OPEN_CL_BEGIN_RD1E_3D\
    OPEN_CL_BEGIN_D1E_3D\
      "if (gX>0 && gY>0 && gZ>0 && gX<sizeX-1 && gY<sizeY-1 && gZ<sizeZ-1)\n"\
      "{\n"
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //begin OpenCL array kernel based on OPEN_CL_BEGIN_112_3D
#if !RADIATION_BOUNDARY
  #define OPEN_CL_BEGIN_RD112_3D\
    OPEN_CL_BEGIN_D112_3D
#else
  #define OPEN_CL_BEGIN_RD112_3D\
    OPEN_CL_BEGIN_D112_3D\
      "if (gX>0 && gY>0 && gZ>0 && gX<sizeX-1 && gY<sizeY-1 && gZ<sizeZ-1)\n"\
      "{\n"
#endif

//#####################################################################################################################################################################################################

  //compute x,y,z,1/r (implemented for real and complex case, where complex case is equal to real one)
#define COMPUTE__XIR\
    /*ancillary computations*/\
  S_REAL" x =(gPosition+1-("QUOTE_VALUE(XS)"+1)/2.)*.5/i2DA,\n"\
  "				iR=1/x;\n"
#define COMPUTE__XYZIR\
    /*ancillary computations*/\
  S_REAL" x =(gX+1-("QUOTE_VALUE(XS)"+1)/2.)*.5/i2DA.x,\n"\
  "				y =(gY+1-("QUOTE_VALUE(YS)"+1)/2.)*.5/i2DA.y,\n"\
  "				z =(gZ+1-("QUOTE_VALUE(ZS)"+1)/2.)*.5/i2DA.z,\n"\
  "				iR=1/sqrt(x*x+y*y+z*z);\n"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*end scalar OpenCL kernel (implemented for real and complex case)
      FIELD=field name
      VALUE=value of field at spatial infinity
      SPEED=wave speed*/
#if !RADIATION_BOUNDARY
  #define OPEN_CL_END_R_1D(FIELD,VALUE,SPEED)\
    OPEN_CL_END
  #define OPEN_CL_END_R_3D(FIELD,VALUE,SPEED)\
    OPEN_CL_END
#else
  #define OPEN_CL_END_R_1D(FIELD,VALUE,SPEED)\
      "}\n"\
      "else\n"\
      "{\n"\
          /*compute d_a lhs without trespassing the grid boundaries*/\
        COMPUTE__d_D__lhs__UNTRESPASSING\
        \
          /*compute x,1/r*/\
        COMPUTE__XIR\
        \
          /*update field*/\
        FIELD"[gPosition]"UPDATE"( " VALUE "-lhs[gPosition]\n"\
        "													-x*d_D__lhs[0])*iR*" SPEED ";\n"\
      "}\n"\
    OPEN_CL_END
  #define OPEN_CL_END_R_3D(FIELD,VALUE,SPEED)\
      "}\n"\
      "else\n"\
      "{\n"\
          /*compute d_a lhs without trespassing the grid boundaries*/\
        COMPUTE__d_D__lhs__UNTRESPASSING\
        \
          /*compute x,y,z,1/r*/\
        COMPUTE__XYZIR\
        \
          /*update field*/\
        FIELD"[gPosition]"UPDATE"( " VALUE "-lhs[gPosition]\n"\
        "													-x*d_D__lhs[0]-y*d_D__lhs[1]-z*d_D__lhs[2])*iR*" SPEED ";\n"\
        "}\n"\
    OPEN_CL_END
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*end covariant vector OpenCL kernel (implemented for real and complex case)
      FIELD                    =field name
      (VALUE_x,VALUE_y,VALUE_z)=value of field at spatial infinity*/
#if !RADIATION_BOUNDARY
  #define OPEN_CL_END_R_D_3D(FIELD,VALUE_x,VALUE_y,VALUE_z)\
    OPEN_CL_END
#else
  #define OPEN_CL_END_R_D_3D(FIELD,VALUE_x,VALUE_y,VALUE_z)\
      "}\n"\
      "else\n"\
      "{\n"\
          /*compute d_a lhs_b without trespassing the grid boundaries*/\
        COMPUTE__d_D__lhs_D__UNTRESPASSING\
        \
          /*compute x,y,z,1/r*/\
        COMPUTE__XYZIR\
        \
          /*update field*/\
        FIELD"[gPosition]"CX UPDATE"( " VALUE_x "-lhs_x[gPosition]\n"\
        "										  			 -x*d_D__lhs_D[0][0]-y*d_D__lhs_D[1][0]-z*d_D__lhs_D[2][0])*iR;\n"\
        FIELD"[gPosition]"CY UPDATE"( " VALUE_y "-lhs_y[gPosition]\n"\
        "													   -x*d_D__lhs_D[0][1]-y*d_D__lhs_D[1][1]-z*d_D__lhs_D[2][1])*iR;\n"\
        FIELD"[gPosition]"CZ UPDATE"( " VALUE_z "-lhs_z[gPosition]\n"\
        "													   -x*d_D__lhs_D[0][2]-y*d_D__lhs_D[1][2]-z*d_D__lhs_D[2][2])*iR;\n"\
      "}\n"\
    OPEN_CL_END
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*end contravariant vector OpenCL kernel (implemented for real and complex case)
      FIELD                    =field name
      (VALUE_X,VALUE_Y,VALUE_Z)=value of field at spatial infinity*/
#if !RADIATION_BOUNDARY
  #define OPEN_CL_END_R_U_3D(FIELD,VALUE_X,VALUE_Y,VALUE_Z)\
    OPEN_CL_END
#else
  #define OPEN_CL_END_R_U_3D(FIELD,VALUE_X,VALUE_Y,VALUE_Z)\
      "}\n"\
      "else\n"\
      "{\n"\
          /*compute d_a lhs_b without trespassing the grid boundaries*/\
        COMPUTE__d_D__lhs_U__UNTRESPASSING\
        \
          /*compute x,y,z,1/r*/\
        COMPUTE__XYZIR\
        \
          /*update field*/\
        FIELD"[gPosition]"CX UPDATE"( " VALUE_X "-lhs_X[gPosition]\n"\
        "													   -x*d_D__lhs_U[0][0]-y*d_D__lhs_U[1][0]-z*d_D__lhs_U[2][0])*iR;\n"\
        FIELD"[gPosition]"CY UPDATE"( " VALUE_Y "-lhs_Y[gPosition]\n"\
        "													   -x*d_D__lhs_U[0][1]-y*d_D__lhs_U[1][1]-z*d_D__lhs_U[2][1])*iR;\n"\
        FIELD"[gPosition]"CZ UPDATE"( " VALUE_Z "-lhs_Z[gPosition]\n"\
        "													   -x*d_D__lhs_U[0][2]-y*d_D__lhs_U[1][2]-z*d_D__lhs_U[2][2])*iR;\n"\
      "}\n"\
    OPEN_CL_END
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*end tensor OpenCL kernel
      FIELD                    															 =field name
      (VALUE_xx,VALUE_yy,VALUE_zz,VALUE_xy,VALUE_xz,VALUE_yz)=value of field at spatial infinity*/
#if !RADIATION_BOUNDARY
  #define OPEN_CL_END_R_DD_3D(FIELD,VALUE_xx,VALUE_yy,VALUE_zz,VALUE_xy,VALUE_xz,VALUE_yz)\
    OPEN_CL_END
#else
  #define OPEN_CL_END_R_DD_3D(FIELD,VALUE_xx,VALUE_yy,VALUE_zz,VALUE_xy,VALUE_xz,VALUE_yz)\
      "}\n"\
      "else\n"\
      "{\n"\
          /*compute d_a lhs_b without trespassing the grid boundaries*/\
        COMPUTE__d_D__lhs_DD__UNTRESPASSING\
        \
          /*compute x,y,z,1/r*/\
        COMPUTE__XYZIR\
        \
          /*update field*/\
        FIELD"_xx[gPosition]"UPDATE"( "QUOTE_VALUE(VALUE_xx)"-lhs_xx[gPosition]\n"\
        "													   -x*d_D__lhs_DD[0][0][0]-y*d_D__lhs_DD[1][0][0]-z*d_D__lhs_DD[2][0][0])*iR;\n"\
        FIELD"_yy[gPosition]"UPDATE"( "QUOTE_VALUE(VALUE_yy)"-lhs_yy[gPosition]\n"\
        "													   -x*d_D__lhs_DD[0][1][1]-y*d_D__lhs_DD[1][1][1]-z*d_D__lhs_DD[2][1][1])*iR;\n"\
        FIELD"_zz[gPosition]"UPDATE"( "QUOTE_VALUE(VALUE_zz)"-lhs_zz[gPosition]\n"\
        "													   -x*d_D__lhs_DD[0][2][2]-y*d_D__lhs_DD[1][2][2]-z*d_D__lhs_DD[2][2][2])*iR;\n"\
        FIELD"_xy[gPosition]"UPDATE"( "QUOTE_VALUE(VALUE_xy)"-lhs_xy[gPosition]\n"\
        "													   -x*d_D__lhs_DD[0][0][1]-y*d_D__lhs_DD[1][0][1]-z*d_D__lhs_DD[2][0][1])*iR;\n"\
        FIELD"_xz[gPosition]"UPDATE"( "QUOTE_VALUE(VALUE_xz)"-lhs_xz[gPosition]\n"\
        "													   -x*d_D__lhs_DD[0][0][2]-y*d_D__lhs_DD[1][0][2]-z*d_D__lhs_DD[2][0][2])*iR;\n"\
        FIELD"_yz[gPosition]"UPDATE"( "QUOTE_VALUE(VALUE_yz)"-lhs_yz[gPosition]\n"\
        "													   -x*d_D__lhs_DD[0][1][2]-y*d_D__lhs_DD[1][1][2]-z*d_D__lhs_DD[2][1][2])*iR;\n"\
      "}\n"\
    OPEN_CL_END
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //radiative boundary condition alternatives
#if !RADIATION_BOUNDARY
  #define OPEN_CL_EXECUTE_4_R1  OPEN_CL_EXECUTE_4
  #define OPEN_CL_EXECUTE_5_R1  OPEN_CL_EXECUTE_5
  #define OPEN_CL_EXECUTE_6_R1  OPEN_CL_EXECUTE_6
  #define OPEN_CL_EXECUTE_6_R2  OPEN_CL_EXECUTE_6
  #define OPEN_CL_EXECUTE_4_R3  OPEN_CL_EXECUTE_4
  #define OPEN_CL_EXECUTE_5_R3  OPEN_CL_EXECUTE_5
  #define OPEN_CL_EXECUTE_6_R3  OPEN_CL_EXECUTE_6
  #define OPEN_CL_EXECUTE_7_R3  OPEN_CL_EXECUTE_7
  #define OPEN_CL_EXECUTE_8_R3  OPEN_CL_EXECUTE_8
  #define OPEN_CL_EXECUTE_10_R3 OPEN_CL_EXECUTE_10
  #define OPEN_CL_EXECUTE_11_R3 OPEN_CL_EXECUTE_11
#else
  #define OPEN_CL_EXECUTE_4_R1  OPEN_CL_EXECUTE_5
  #define OPEN_CL_EXECUTE_5_R1  OPEN_CL_EXECUTE_6
  #define OPEN_CL_EXECUTE_6_R1  OPEN_CL_EXECUTE_7
  #define OPEN_CL_EXECUTE_6_R2  OPEN_CL_EXECUTE_8
  #define OPEN_CL_EXECUTE_4_R3  OPEN_CL_EXECUTE_7
  #define OPEN_CL_EXECUTE_5_R3  OPEN_CL_EXECUTE_8
  #define OPEN_CL_EXECUTE_6_R3  OPEN_CL_EXECUTE_9
  #define OPEN_CL_EXECUTE_7_R3  OPEN_CL_EXECUTE_10
  #define OPEN_CL_EXECUTE_8_R3  OPEN_CL_EXECUTE_11
  #define OPEN_CL_EXECUTE_10_R3 OPEN_CL_EXECUTE_13
  #define OPEN_CL_EXECUTE_11_R3 OPEN_CL_EXECUTE_14
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //radiative boundary condition and numerical dissipation alternatives
#if !RADIATION_BOUNDARY && DISSIPATION==0
  #define OPEN_CL_EXECUTE_4_RD1  OPEN_CL_EXECUTE_4
  #define OPEN_CL_EXECUTE_5_RD1  OPEN_CL_EXECUTE_5
  #define OPEN_CL_EXECUTE_6_RD1  OPEN_CL_EXECUTE_6
  #define OPEN_CL_EXECUTE_8_RD1  OPEN_CL_EXECUTE_8
  #define OPEN_CL_EXECUTE_9_RD1  OPEN_CL_EXECUTE_9
  #define OPEN_CL_EXECUTE_10_RD1 OPEN_CL_EXECUTE_10
  #define OPEN_CL_EXECUTE_11_RD1 OPEN_CL_EXECUTE_11
  #define OPEN_CL_EXECUTE_6_RD2  OPEN_CL_EXECUTE_6
  #define OPEN_CL_EXECUTE_4_RD3  OPEN_CL_EXECUTE_4
  #define OPEN_CL_EXECUTE_5_RD3  OPEN_CL_EXECUTE_5
  #define OPEN_CL_EXECUTE_6_RD3  OPEN_CL_EXECUTE_6
  #define OPEN_CL_EXECUTE_7_RD3  OPEN_CL_EXECUTE_7
  #define OPEN_CL_EXECUTE_8_RD3  OPEN_CL_EXECUTE_8
  #define OPEN_CL_EXECUTE_9_RD3  OPEN_CL_EXECUTE_9
  #define OPEN_CL_EXECUTE_10_RD3 OPEN_CL_EXECUTE_10
  #define OPEN_CL_EXECUTE_11_RD3 OPEN_CL_EXECUTE_11
  #define OPEN_CL_EXECUTE_13_RD3 OPEN_CL_EXECUTE_13
  #define OPEN_CL_EXECUTE_17_RD3 OPEN_CL_EXECUTE_17
#else
  #define OPEN_CL_EXECUTE_4_RD1  OPEN_CL_EXECUTE_5
  #define OPEN_CL_EXECUTE_5_RD1  OPEN_CL_EXECUTE_6
  #define OPEN_CL_EXECUTE_6_RD1  OPEN_CL_EXECUTE_7
  #define OPEN_CL_EXECUTE_8_RD1  OPEN_CL_EXECUTE_9
  #define OPEN_CL_EXECUTE_9_RD1  OPEN_CL_EXECUTE_10
  #define OPEN_CL_EXECUTE_10_RD1 OPEN_CL_EXECUTE_11
  #define OPEN_CL_EXECUTE_11_RD1 OPEN_CL_EXECUTE_12
  #define OPEN_CL_EXECUTE_6_RD2  OPEN_CL_EXECUTE_8
  #define OPEN_CL_EXECUTE_4_RD3  OPEN_CL_EXECUTE_7
  #define OPEN_CL_EXECUTE_5_RD3  OPEN_CL_EXECUTE_8
  #define OPEN_CL_EXECUTE_6_RD3  OPEN_CL_EXECUTE_9
  #define OPEN_CL_EXECUTE_7_RD3  OPEN_CL_EXECUTE_10
  #define OPEN_CL_EXECUTE_8_RD3  OPEN_CL_EXECUTE_11
  #define OPEN_CL_EXECUTE_9_RD3  OPEN_CL_EXECUTE_12
  #define OPEN_CL_EXECUTE_10_RD3 OPEN_CL_EXECUTE_13
  #define OPEN_CL_EXECUTE_11_RD3 OPEN_CL_EXECUTE_14
  #define OPEN_CL_EXECUTE_13_RD3 OPEN_CL_EXECUTE_16
  #define OPEN_CL_EXECUTE_17_RD3 OPEN_CL_EXECUTE_20
#endif

//#####################################################################################################################################################################################################

  //go through vertices
#define F_V for (SDWORD v=0;v<2*XS*YS*ZS;v++)

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //go through every second vertices
#define F_V_2 for (SDWORD v=0;v<2*XS*YS*ZS;v+=2)

//#####################################################################################################################################################################################################

  //go through particles
#define F_P for (SDWORD p=0;p<PARTICLES;p++)

//#####################################################################################################################################################################################################

  //go through x,y,z=const grid planes
#define F_X for (SDWORD gX=0;gX<XS;gX++)
#define F_Y for (SDWORD gY=0;gY<YS;gY++)
#define F_Z for (SDWORD gZ=0;gZ<ZS;gZ++)

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //go through all grid points
#define F_GRID F_Z F_Y F_X

//#####################################################################################################################################################################################################

  //go through a,b,...=0,1,2
#define F_A for (BYTE a=0;a<3;a++)
#define F_B for (BYTE b=0;b<3;b++)
#define F_C for (BYTE c=0;c<3;c++)

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //go through A=0,.. til 0,2 or 5
#define F_A1 for (BYTE A=0;A<1;A++)
#define F_A3 for (BYTE A=0;A<3;A++)
#define F_A6 for (BYTE A=0;A<6;A++)

//#####################################################################################################################################################################################################

  //go through a,b,...=0,1,2
#define F_A_ "for (unsigned char a=0;a<3;a++)"
#define F_B_ "for (unsigned char b=0;b<3;b++)"
#define F_C_ "for (unsigned char c=0;c<3;c++)"
#define F_D_ "for (unsigned char d=0;d<3;d++)"
#define F_E_ "for (unsigned char e=0;e<3;e++)"
#define F_F_ "for (unsigned char f=0;f<3;f++)"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //go through (a,b)=(0,0),(0,1),(0,2),(1,1),(1,2),(2,2)
#define FS_AB F_A_" for (unsigned char b=a;b<3;b++)"

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //x,y,z
#define X ((gX+1-(XS+1)/2.)*D_X)
#define Y ((gY+1-(YS+1)/2.)*D_Y)
#define Z ((gZ+1-(ZS+1)/2.)*D_Z)

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //x^2,y^2,z^2
#define X2 SQR(X)
#define Y2 SQR(Y)
#define Z2 SQR(Z)

//#####################################################################################################################################################################################################

  //radius
#define R sqrt(R2)

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*radius^2 (Depending on the order of the summands below, the simulation looks differently at the level of the numeric precision, which becomes visible when instabilities occur. So,
    (x,y,z)-permutation invariance is broken. This cannot be cured. However, the level of the numeric precision is irrelevant as long as the simulation does not start to crash.)*/
#define R2 (X2+Y2+Z2)

//#####################################################################################################################################################################################################

  //x shifted in negative or positive x-direction
#define X_N  ((gX+XS/10+1-(XS+1)/2.)*D_X)
#define X_P  ((gX-XS/10+1-(XS+1)/2.)*D_X)
#define X_N2 ((gX+XS/3 +1-(XS+1)/2.)*D_X)
#define X_P2 ((gX-XS/3 +1-(XS+1)/2.)*D_X)

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //x^2 shifted in negative or positive x-direction
#define X2_N  SQR(X_N)
#define X2_P  SQR(X_P)
#define X2_N2 SQR(X_N2)
#define X2_P2 SQR(X_P2)

//#####################################################################################################################################################################################################

  //radius shifted in negative or positive x-direction
#define R_N  sqrt(R2_N)
#define R_P  sqrt(R2_P)
#define R_N2 sqrt(R2_N2)
#define R_P2 sqrt(R2_P2)

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //radius^2 shifted in negative or positive x-direction
#define R2_N  (X2_N +Y2+Z2)
#define R2_P  (X2_P +Y2+Z2)
#define R2_N2 (X2_N2+Y2+Z2)
#define R2_P2 (X2_P2+Y2+Z2)

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //finite differences
const REAL
             #ifdef XS
               D_X    =WIDTH /(XS-1.),
             #endif
             #ifdef YS
               D_Y    =HEIGHT/(YS-1.),
             #endif
             #ifdef ZS
               D_Z    =DEPTH /(ZS-1.),
             #endif
             #if CARRIER==0
               D_T    =REAL(TIME_STEP)/CALCULATIONS_PER_FRAME;
             #elif CARRIER==1
               D_T    =COURANT/sqrt(1/SQR(D_X)+1/SQR(D_Y)+1/SQR(D_Z))/CALCULATIONS_PER_FRAME; //Courant-Friedrichs-Lewy time step (see p.66 of www.mpa-garching.mpg.de/lectures/HYDRO/hydro-3.pdf)
             #else
               D_T    =COURANT*D_X/CALCULATIONS_PER_FRAME;
             #endif
#ifdef XS
#ifndef YS
  const REAL   I_2_D_A=1./(2*D_X),
               I_D_A  =1./    D_X,
               I_D_A_2=1./SQR(D_X);
#else
#ifndef ZS
  const VECTOR I_2_D_A={1./(2*D_X),
                        1./(2*D_Y)},
               I_D_A  ={1./    D_X,
                        1./    D_Y},
               I_D_A_2={1./SQR(D_X),
                        1./SQR(D_Y)};
#else
  const VECTOR I_2_D_A={1./(2*D_X),
                        1./(2*D_Y),
                        1./(2*D_Z)},
               I_D_A  ={1./    D_X,
                        1./    D_Y,
                        1./    D_Z},
               I_D_A_2={1./SQR(D_X),
                        1./SQR(D_Y),
                        1./SQR(D_Z)};
#endif
#endif
#endif

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //OpenCL kernels
cl_kernel setInt,
          setInt64,
          setReal,
          setComplex,
          setVector,
          setCVector,
          multiplyInt,
          multiplyInt64,
          multiplyReal,
          multiplyComplex,
          multiplyVector,
          multiplyCVector,
          plusInt,
          plusInt64,
          plusReal,
          plusComplex,
          plusVector,
          plusCVector,
          setText,
          setRealColor,
          setComplexColor,
          setVectorHeadReal,
          setVectorHeadComplex,
          setFunction1D,
          setReals,
          setComplexes,
          getMaxAbsReal,
          getMaxAbsComplex,
          getMaxLengthReal,
          getMaxLengthComplex,
          getAverageAbs,
          getAverageLength,
          getAverageReal,
          getAverageComplex,
          getAverageVector;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //create OpenCL kernels
void createKernels()
{
  OPEN_CL_CREATE_KERNEL(setInt              ,"setInt")
  OPEN_CL_CREATE_KERNEL(setInt64            ,"setInt64")
  OPEN_CL_CREATE_KERNEL(setReal             ,"setReal")
  OPEN_CL_CREATE_KERNEL(setComplex          ,"setComplex")
  OPEN_CL_CREATE_KERNEL(setVector           ,"setVector")
  OPEN_CL_CREATE_KERNEL(setCVector          ,"setCVector")
  OPEN_CL_CREATE_KERNEL(multiplyInt         ,"multiplyInt")
  OPEN_CL_CREATE_KERNEL(multiplyInt64       ,"multiplyInt64")
  OPEN_CL_CREATE_KERNEL(multiplyReal        ,"multiplyReal")
  OPEN_CL_CREATE_KERNEL(multiplyComplex     ,"multiplyComplex")
  OPEN_CL_CREATE_KERNEL(multiplyVector      ,"multiplyVector")
  OPEN_CL_CREATE_KERNEL(multiplyCVector     ,"multiplyCVector")
  OPEN_CL_CREATE_KERNEL(plusInt             ,"plusInt")
  OPEN_CL_CREATE_KERNEL(plusInt64           ,"plusInt64")
  OPEN_CL_CREATE_KERNEL(plusReal            ,"plusReal")
  OPEN_CL_CREATE_KERNEL(plusComplex         ,"plusComplex")
  OPEN_CL_CREATE_KERNEL(plusVector          ,"plusVector")
  OPEN_CL_CREATE_KERNEL(plusCVector         ,"plusCVector")
  OPEN_CL_CREATE_KERNEL(setText             ,"setText")
  OPEN_CL_CREATE_KERNEL(setRealColor        ,"setRealColor")
  OPEN_CL_CREATE_KERNEL(setComplexColor     ,"setComplexColor")
  OPEN_CL_CREATE_KERNEL(setVectorHeadReal   ,"setVectorHeadReal")
  OPEN_CL_CREATE_KERNEL(setVectorHeadComplex,"setVectorHeadComplex")
  OPEN_CL_CREATE_KERNEL(setFunction1D       ,"setFunction1D")
  OPEN_CL_CREATE_KERNEL(setReals            ,"setReals")
  OPEN_CL_CREATE_KERNEL(setComplexes        ,"setComplexes")
  OPEN_CL_CREATE_KERNEL(getMaxAbsReal       ,"getMaxAbsReal")
  OPEN_CL_CREATE_KERNEL(getMaxAbsComplex    ,"getMaxAbsComplex")
  OPEN_CL_CREATE_KERNEL(getMaxLengthReal    ,"getMaxLengthReal")
  OPEN_CL_CREATE_KERNEL(getMaxLengthComplex ,"getMaxLengthComplex")
  OPEN_CL_CREATE_KERNEL(getAverageAbs       ,"getAverageAbs")
  OPEN_CL_CREATE_KERNEL(getAverageLength    ,"getAverageLength")
  OPEN_CL_CREATE_KERNEL(getAverageReal      ,"getAverageReal")
  OPEN_CL_CREATE_KERNEL(getAverageComplex   ,"getAverageComplex")
  OPEN_CL_CREATE_KERNEL(getAverageVector    ,"getAverageVector")
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //destroy OpenCL kernels
void destroyKernels()
{
  OPEN_CL_DESTROY_KERNEL(getAverageVector)
  OPEN_CL_DESTROY_KERNEL(getAverageComplex)
  OPEN_CL_DESTROY_KERNEL(getAverageReal)
  OPEN_CL_DESTROY_KERNEL(getAverageLength)
  OPEN_CL_DESTROY_KERNEL(getAverageAbs)
  OPEN_CL_DESTROY_KERNEL(getMaxLengthComplex)
  OPEN_CL_DESTROY_KERNEL(getMaxLengthReal)
  OPEN_CL_DESTROY_KERNEL(getMaxAbsComplex)
  OPEN_CL_DESTROY_KERNEL(getMaxAbsReal)
  OPEN_CL_DESTROY_KERNEL(setComplexes)
  OPEN_CL_DESTROY_KERNEL(setReals)
  OPEN_CL_DESTROY_KERNEL(setFunction1D)
  OPEN_CL_DESTROY_KERNEL(setVectorHeadComplex)
  OPEN_CL_DESTROY_KERNEL(setVectorHeadReal)
  OPEN_CL_DESTROY_KERNEL(setRealColor)
  OPEN_CL_DESTROY_KERNEL(setComplexColor)
  OPEN_CL_DESTROY_KERNEL(setText)
  OPEN_CL_DESTROY_KERNEL(plusCVector)
  OPEN_CL_DESTROY_KERNEL(plusVector)
  OPEN_CL_DESTROY_KERNEL(plusComplex)
  OPEN_CL_DESTROY_KERNEL(plusReal)
  OPEN_CL_DESTROY_KERNEL(plusInt64)
  OPEN_CL_DESTROY_KERNEL(plusInt)
  OPEN_CL_DESTROY_KERNEL(multiplyCVector)
  OPEN_CL_DESTROY_KERNEL(multiplyVector)
  OPEN_CL_DESTROY_KERNEL(multiplyComplex)
  OPEN_CL_DESTROY_KERNEL(multiplyReal)
  OPEN_CL_DESTROY_KERNEL(multiplyInt64)
  OPEN_CL_DESTROY_KERNEL(multiplyInt)
  OPEN_CL_DESTROY_KERNEL(setCVector)
  OPEN_CL_DESTROY_KERNEL(setVector)
  OPEN_CL_DESTROY_KERNEL(setComplex)
  OPEN_CL_DESTROY_KERNEL(setReal)
  OPEN_CL_DESTROY_KERNEL(setInt64)
  OPEN_CL_DESTROY_KERNEL(setInt)
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //OpenCL kernel sources
const char *source[]={
    "#pragma OPENCL EXTENSION cl_khr_int64_base_atomics:enable\n",
    "#pragma OPENCL EXTENSION cl_khr_int64_extended_atomics:enable\n",
  #if PRECISION==1
    "#pragma OPENCL EXTENSION cl_khr_fp64:enable\n",
  #endif

    /*lhs=*rhs (vector: only first three components)*/
  "__kernel void setInt(__global "S_INT" *lHS,__global "S_INT" *rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition]=rHS[gPosition];\n"
  OPEN_CL_END,
  "__kernel void setInt64(__global long *lHS,__global long *rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition]=rHS[gPosition];\n"
  OPEN_CL_END,
  "__kernel void setReal(__global "S_REAL" *lHS,__global "S_REAL" *rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition]=rHS[gPosition];\n"
  OPEN_CL_END,
  "__kernel void setComplex(__global "S_COMPLEX" *lHS,__global "S_COMPLEX" *rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition].xy=rHS[gPosition].xy;\n"
  OPEN_CL_END,
  "__kernel void setVector(__global "S_VECTOR" *lHS,__global "S_VECTOR" *rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition].xyz=rHS[gPosition].xyz;\n"
  OPEN_CL_END,
  "__kernel void setCVector(__global "S_C_VECTOR" *lHS,__global "S_C_VECTOR" *rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition].s012=rHS[gPosition].s012;\n"
    "lHS[gPosition].s456=rHS[gPosition].s456;\n"
  OPEN_CL_END,

    /*lhs*=rhs (vector: only first three components)*/
  "__kernel void multiplyInt(__global "S_INT" *lHS,const "S_INT" rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition]*=rHS;\n"
  OPEN_CL_END,
  "__kernel void multiplyInt64(__global long *lHS,const long rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition]*=rHS;\n"
  OPEN_CL_END,
  "__kernel void multiplyReal(__global "S_REAL" *lHS,const "S_REAL" rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition]*=rHS;\n"
  OPEN_CL_END,
  "__kernel void multiplyComplex(__global "S_COMPLEX" *lHS,const "S_REAL" rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition].xy*=rHS;\n"
  OPEN_CL_END,
  "__kernel void multiplyVector(__global "S_VECTOR" *lHS,const "S_REAL" rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition].xyz*=rHS;\n"
  OPEN_CL_END,
  "__kernel void multiplyCVector(__global "S_C_VECTOR" *lHS,const "S_REAL" rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition].s012*=rHS;\n"
    "lHS[gPosition].s456*=rHS;\n"
  OPEN_CL_END,

    /*lhs+=*rhs (vector: only first three components)*/
  "__kernel void plusInt(__global "S_INT" *lHS,__global "S_INT" *rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition]+=rHS[gPosition];\n"
  OPEN_CL_END,
  "__kernel void plusInt64(__global long *lHS,__global long *rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition]+=rHS[gPosition];\n"
  OPEN_CL_END,
  "__kernel void plusReal(__global "S_REAL" *lHS,__global "S_REAL" *rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition]+=rHS[gPosition];\n"
  OPEN_CL_END,
  "__kernel void plusComplex(__global "S_COMPLEX" *lHS,__global "S_COMPLEX" *rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition].xy+=rHS[gPosition].xy;\n"
  OPEN_CL_END,
  "__kernel void plusVector(__global "S_VECTOR" *lHS,__global "S_VECTOR" *rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition].xyz+=rHS[gPosition].xyz;\n"
  OPEN_CL_END,
  "__kernel void plusCVector(__global "S_C_VECTOR" *lHS,__global "S_C_VECTOR" *rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHS[gPosition].s012+=rHS[gPosition].s012;\n"
    "lHS[gPosition].s456+=rHS[gPosition].s456;\n"
  OPEN_CL_END,

    //set text
  "__kernel void setText(__global "S_VECTOR" *text)\n"
  OPEN_CL_BEGIN_1_3D
    "text[gPosition].x=("QUOTE_VALUE(REAL)")gX;\n"
    "text[gPosition].y=("QUOTE_VALUE(REAL)")gY;\n"
    "text[gPosition].z=("QUOTE_VALUE(REAL)")gZ;\n"
  OPEN_CL_END,

    //set real color
  "__kernel void setRealColor(__global float4 *scalarColor,__global "S_REAL" *scalar,const "S_REAL" factor,const "S_REAL" offset,const "S_REAL" factorAlpha)\n"
  OPEN_CL_BEGIN_0_3D
    "float value=factor*(scalar[gPosition]-offset),\n"
    "      modified,modified2,modified3;\n"
    "if (value<0)\n"
    "{\n"
      #if SMOOTHNESS<2
        "modified=min(1.f,-value);\n"
      #else
        #if SCALE==0
          "modified=tanh(-value);"
        #else
          "modified=.5*(1+tanh(log(-value)/4));"
        #endif
      #endif
    "  modified2=modified *modified;\n"
    "  modified3=modified2*modified;\n"
    "  scalarColor[gPosition].x=   modified2;\n"
    "  scalarColor[gPosition].y=.5*modified3;\n"
    "}\n"
    "else\n"
    "{\n"
      #if SMOOTHNESS<2
        "modified=min(1.f,value);\n"
      #else
        #if SCALE==0
          "modified=tanh(value);"
        #else
          "modified=.5*(1+tanh(log(value)/4));"
        #endif
      #endif
    "  modified2=modified *modified;\n"
    "  modified3=modified2*modified;\n"
    "  scalarColor[gPosition].x=.5*modified3;\n"
    "  scalarColor[gPosition].y=   modified2;\n"
    "}\n"
    "scalarColor[gPosition].z=            modified;\n"
    "scalarColor[gPosition].w=factorAlpha*modified3;\n"
  OPEN_CL_END,

    //set complex color
  "__kernel void setComplexColor(__global float4 *scalarColor,__global "S_COMPLEX" *scalar,const "S_REAL" factor,const "S_REAL" offset,const "S_REAL" factorAlpha, const char use_real_part)\n"
    OPEN_CL_BEGIN_0_3D
      "float value=factor*(use_real_part*scalar[gPosition].x+(1-use_real_part)*scalar[gPosition].y-offset),\n"
      "      modified,modified2,modified3;\n"
      "if (value<0)\n"
      "{\n"
        #if SMOOTHNESS<2
          "modified=min(1.f,-value);\n"
        #else
          #if SCALE==0
            "modified=tanh(-value);"
          #else
            "modified=.5*(1+tanh(log(-value)/4));"
          #endif
        #endif
      "  modified2=modified *modified;\n"
      "  modified3=modified2*modified;\n"
      "  scalarColor[gPosition].x=   modified2;\n"
      "  scalarColor[gPosition].y=.5*modified3;\n"
      "}\n"
      "else\n"
      "{\n"
        #if SMOOTHNESS<2
          "modified=min(1.f,value);\n"
        #else
          #if SCALE==0
            "modified=tanh(value);"
          #else
            "modified=.5*(1+tanh(log(value)/4));"
          #endif
        #endif
      "  modified2=modified *modified;\n"
      "  modified3=modified2*modified;\n"
      "  scalarColor[gPosition].x=.5*modified3;\n"
      "  scalarColor[gPosition].y=   modified2;\n"
      "}\n"
      "scalarColor[gPosition].z=            modified;\n"
      "scalarColor[gPosition].w=factorAlpha*modified3;\n"
    OPEN_CL_END,

    //physics to visualization for vector (usually the output argument is at the first position, but here we have to put the input argument first, because we use its dimensions)
  "__kernel void setVectorHeadReal(__global "S_VECTOR" *vector,__global float4 *vertex,const "S_REAL" dX,const "S_REAL" dY,const "S_REAL" dZ,const "S_REAL" length,const "S_INT" slice)\n"
  OPEN_CL_BEGIN_0_3D
    #ifdef XS
    #ifdef YS
    #ifdef ZS
      "float x=length*vector[gPosition].x,\n"
      "	     y=length*vector[gPosition].y,\n"
      "	     z=length*vector[gPosition].z;\n"
      "if (x*x+y*y+z*z<1 || (slice!=0 && get_global_id(1)!=slice))\n"
      "{\n"
      "  x=0;\n"
      "  y=0;\n"
      "  z=0;\n"
      "}\n"
      "vertex[2*gPosition+1].x=(get_global_id(0)+1-("QUOTE_VALUE(XS)"+1)/2.)*dX+x;\n"
      "vertex[2*gPosition+1].y=(get_global_id(1)+1-("QUOTE_VALUE(YS)"+1)/2.)*dY+y;\n"
      "vertex[2*gPosition+1].z=(get_global_id(2)+1-("QUOTE_VALUE(ZS)"+1)/2.)*dZ+z;\n"
    #endif
    #endif
    #endif
  OPEN_CL_END,

    //physics to visualization for vector (usually the output argument is at the first position, but here we have to put the input argument first, because we use its dimensions)
  "__kernel void setVectorHeadComplex(__global "S_C_VECTOR" *vector,__global float4 *vertex,const "S_REAL" dX,const "S_REAL" dY,const "S_REAL" dZ,const "S_REAL" length,const "S_INT" slice,const char use_real_part)\n"
    OPEN_CL_BEGIN_0_3D
      #ifdef XS
      #ifdef YS
      #ifdef ZS
        "float x=length*(use_real_part*vector[gPosition].x+(1-use_real_part)*vector[gPosition].s4),\n"
        "	     y=length*(use_real_part*vector[gPosition].y+(1-use_real_part)*vector[gPosition].s5),\n"
        "	     z=length*(use_real_part*vector[gPosition].z+(1-use_real_part)*vector[gPosition].s6);\n"
        "if (x*x+y*y+z*z<1 || (slice!=0 && get_global_id(1)!=slice))\n"
        "{\n"
        "  x=0;\n"
        "  y=0;\n"
        "  z=0;\n"
        "}\n"
        "vertex[2*gPosition+1].x=(get_global_id(0)+1-("QUOTE_VALUE(XS)"+1)/2.)*dX+x;\n"
        "vertex[2*gPosition+1].y=(get_global_id(1)+1-("QUOTE_VALUE(YS)"+1)/2.)*dY+y;\n"
        "vertex[2*gPosition+1].z=(get_global_id(2)+1-("QUOTE_VALUE(ZS)"+1)/2.)*dZ+z;\n"
      #endif
      #endif
      #endif
    OPEN_CL_END,

    //physics to visualization for 1D-function
  "__kernel void setFunction1D(__global float4 *vertex,__global "S_REAL" *function,const "S_REAL" factor)\n"
  OPEN_CL_BEGIN_0_1D
    "vertex[gPosition].z=factor*function[gPosition];\n"
  OPEN_CL_END,

    /*lhs=*rhs (vector: only first three components)*/
  "__kernel void setReals(__global "S_REAL" *lHSX,__global "S_REAL" *lHSY,__global "S_REAL" *lHSZ,__global "S_VECTOR" *rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHSX[gPosition]=rHS[gPosition].x;\n"
    "lHSY[gPosition]=rHS[gPosition].y;\n"
    "lHSZ[gPosition]=rHS[gPosition].z;\n"
  OPEN_CL_END,

    /*lhs=*rhs (vector: only first three components)*/
  "__kernel void setComplexes(__global "S_REAL_OR_COMPLEX" *lHSX,__global "S_REAL_OR_COMPLEX" *lHSY,__global "S_REAL_OR_COMPLEX" *lHSZ,__global "S_RC_VECTOR" *rHS)\n"
  OPEN_CL_BEGIN_0_3D
    "lHSX[gPosition]=rHS[gPosition]"CX";\n"
    "lHSY[gPosition]=rHS[gPosition]"CY";\n"
    "lHSZ[gPosition]=rHS[gPosition]"CZ";\n"
  OPEN_CL_END,

    /*get max absolute value on grid for real field
        scalar    =scanned field
        resolution=scan every resolution-th grid point only in each dimension
        offset    =offset the scalar field is first reduced by
        max       =return value*/
  "__kernel void getMaxAbsReal(__global "S_REAL" *scalar,const "S_INT" resolution,const "S_REAL" offset,__global long *max)\n"
  OPEN_CL_BEGIN_0_3D
    "if (get_global_id(0)%resolution==0 && get_global_id(1)%resolution==0 && get_global_id(2)%resolution==0)\n"
    "  atom_max("
                 #if SYSTEM==0
                   "(__global int*)" //unclear why required
                 #endif
                 "(&max[0]),fabs(scalar[gPosition]-offset)*"QUOTE_VALUE(FACTOR_REAL_INT)");\n"
  OPEN_CL_END,

    /*get max absolute value on grid for complex field (the return value is always real, computed depending on the choice of use_real_part)
        scalar    =scanned field
        resolution=scan every resolution-th grid point only in each dimension
        offset    =offset the considered part (real or imaginary) of the scalar field is first reduced by
        use_real_part=use the real part (alternatively imaginary part is used)?
        max       =return value*/
  "__kernel void getMaxAbsComplex(__global "S_COMPLEX" *scalar,const "S_INT" resolution,const "S_REAL" offset,const char use_real_part,__global long *max)\n"
  OPEN_CL_BEGIN_0_3D
    "if (get_global_id(0)%resolution==0 && get_global_id(1)%resolution==0 && get_global_id(2)%resolution==0)\n"
    "  atom_max("
                  #if SYSTEM==0
                    "(__global int*)" //unclear why required
                  #endif
                  "(&max[0]),fabs(use_real_part*scalar[gPosition].x+(1-use_real_part)*scalar[gPosition].y-offset)*"QUOTE_VALUE(FACTOR_REAL_INT)");\n"
  OPEN_CL_END,

    /*get max length on grid for real vector
        vector    =scanned field
        resolution=scan every resolution-th grid point only in each dimension
        max       =return value*/
  "__kernel void getMaxLengthReal(__global "S_VECTOR" *vector,const "S_INT" resolution,__global long *max)\n"
  OPEN_CL_BEGIN_0_3D
    "if (get_global_id(0)%resolution==0 && get_global_id(1)%resolution==0 && get_global_id(2)%resolution==0)\n"
    "  atom_max("
                #if SYSTEM==0
                  "(__global int*)" //unclear why required
                #endif
                "(&max[0]),sqrt(vector[gPosition].x*vector[gPosition].x+vector[gPosition].y*vector[gPosition].y+vector[gPosition].z*vector[gPosition].z)*"QUOTE_VALUE(FACTOR_REAL_INT)");\n"
  OPEN_CL_END,

    /*get max length on grid for part of complex vector (the return value is always real, computed depending on the choice of use_real_part)
        vector    =scanned field
        resolution=scan every resolution-th grid point only in each dimension
        use_real_part=use the real part (alternatively imaginary part is used)?
        max       =return value*/
    "__kernel void getMaxLengthComplex(__global "S_C_VECTOR" *vector,const "S_INT" resolution,const char use_real_part,__global long *max)\n"
    OPEN_CL_BEGIN_0_3D
      "if (get_global_id(0)%resolution==0 && get_global_id(1)%resolution==0 && get_global_id(2)%resolution==0)\n"
      "  atom_max("
                  #if SYSTEM==0
                    "(__global int*)" //unclear why required
                  #endif
                  "(&max[0]),sqrt(    use_real_part *(vector[gPosition].x *vector[gPosition].x +vector[gPosition].y *vector[gPosition].y +vector[gPosition].z *vector[gPosition].z )\n"
                  "               +(1-use_real_part)*(vector[gPosition].s4*vector[gPosition].s4+vector[gPosition].s5*vector[gPosition].s5+vector[gPosition].s6*vector[gPosition].s6))*"QUOTE_VALUE(FACTOR_REAL_INT)");\n"
    OPEN_CL_END,

    /*get average absolute value on grid
        scalar    =scanned field
        resolution=scan every resolution-th grid point only in each dimension
        offset    =offset the scalar field is first reduced by
        average   =return value*/
  "__kernel void getAverageAbs(__global "S_REAL" *scalar,const "S_INT" resolution,const "S_REAL" offset,__global long *average)\n"
  OPEN_CL_BEGIN_0_3D
    "if (get_global_id(0)%resolution==0 && get_global_id(1)%resolution==0 && get_global_id(2)%resolution==0)\n"
    "  atomic_add(&average[0],fabs(scalar[gPosition]-offset)*"QUOTE_VALUE(FACTOR_REAL_INT)");\n"
  OPEN_CL_END,

    /*get average length on grid
        vector    =scanned field
        resolution=scan every resolution-th grid point only in each dimension
        average   =return value*/
  "__kernel void getAverageLength(__global "S_VECTOR" *vector,const "S_INT" resolution,__global long *average)\n"
  OPEN_CL_BEGIN_0_3D
    "if (get_global_id(0)%resolution==0 && get_global_id(1)%resolution==0 && get_global_id(2)%resolution==0)\n"
    "  atomic_add(&average[0],sqrt(vector[gPosition].x*vector[gPosition].x+vector[gPosition].y*vector[gPosition].y+vector[gPosition].z*vector[gPosition].z)*"QUOTE_VALUE(FACTOR_REAL_INT)");\n"
  OPEN_CL_END,

    /*get average real value on grid
        scalar    =scanned field
        resolution=scan every resolution-th grid point only in each dimension
        average   =return value*/
  "__kernel void getAverageReal(__global "S_REAL" *scalar,const "S_INT" resolution,__global long *average)\n"
  OPEN_CL_BEGIN_0_3D
    "if (get_global_id(0)%resolution==0 && get_global_id(1)%resolution==0 && get_global_id(2)%resolution==0)\n"
    "  atomic_add(&average[0],scalar[gPosition]*"QUOTE_VALUE(FACTOR_REAL_INT)");\n"
  OPEN_CL_END,

    /*get average complex value on grid (the return value is always real, computed depending on the choice of use_real_part)
        scalar       =scanned field
        resolution   =scan every resolution-th grid point only in each dimension
        use_real_part=use the real part (alternatively imaginary part is used)?
        average      =return value*/
    "__kernel void getAverageComplex(__global "S_COMPLEX" *scalar,const "S_INT" resolution,const char use_real_part,__global long *average)\n"
    OPEN_CL_BEGIN_0_3D
      "if (get_global_id(0)%resolution==0 && get_global_id(1)%resolution==0 && get_global_id(2)%resolution==0)\n"
      "  atomic_add(&average[0],(use_real_part*scalar[gPosition].x+(1-use_real_part)*scalar[gPosition].y)*"QUOTE_VALUE(FACTOR_REAL_INT)");\n"
    OPEN_CL_END,

    /*get average vector value on grid
        vector    =scanned field
        resolution=scan every resolution-th grid point only in each dimension
        average   =return value*/
  "__kernel void getAverageVector(__global "S_VECTOR" *vector,const "S_INT" resolution,__global long *averageX,__global long *averageY,__global long *averageZ)\n"
  OPEN_CL_BEGIN_0_3D
    "if (get_global_id(0)%resolution==0 && get_global_id(1)%resolution==0 && get_global_id(2)%resolution==0)\n"
    "{\n"
    "  atomic_add(&averageX[0],vector[gPosition].x*"QUOTE_VALUE(FACTOR_REAL_INT)");\n"
    "  atomic_add(&averageY[0],vector[gPosition].y*"QUOTE_VALUE(FACTOR_REAL_INT)");\n"
    "  atomic_add(&averageZ[0],vector[gPosition].z*"QUOTE_VALUE(FACTOR_REAL_INT)");\n"
    "}\n"
  OPEN_CL_END,

  /*multiply two complex numbers
      a=first  complex number
      b=second complex number*/
  "inline "S_COMPLEX" multiply("S_COMPLEX" a,"S_COMPLEX" b)"
  "{\n"  
    /*(a_r+i*a_i)*(b_r+i*b_i)=    a_r*b_r-a_i*b_i
                              +i*(a_r*b_i+a_i*b_r)*/
  "  return ("S_COMPLEX")(a.x*b.x-a.y*b.y,\n"
  "                       a.x*b.y+a.y*b.x);\n"
  "}\n",

  /*divide two complex numbers
      a=first  complex number
      b=second complex number*/
  "inline "S_COMPLEX" divide("S_COMPLEX" a,"S_COMPLEX" b)"
  "{\n"
    /*We use
        (a_r+i*a_i)/(b_r+i*b_i)=c_r+i*c_i
      such that
        a_r+i*a_i=(b_r+i*b_i)*(c_r+i*c_i)
                 =    b_r*c_r-b_i*c_i
                  +i*(b_r*c_i+b_i*c_r)
      or
        a_r=b_r*c_r-b_i*c_i
      and
        a_i=b_r*c_i+b_i*c_r
      Hence, if b_r!=0, we have
        c_r=(a_r+b_i*c_i)/b_r
      and thus
        a_i=b_r*c_i+b_i*(a_r+b_i*c_i)/b_r=b_i*a_r/b_r+c_i*(b_r+b_i^2/b_r)
      such that
        c_i=(a_i-b_i*a_r/b_r)/(b_r+b_i^2/b_r)
           =(a_i*b_r-a_r*b_i)/(b_r^2+b_i^2)                                   (1)
      and
        c_r=c_i*b_i/b_r+a_r/b_r
           =[(a_i*b_r-a_r*b_i)*b_i/b_r+a_r/b_r*(b_r^2+b_i^2)]/(b_r^2+b_i^2)
           =[ a_i*b_r         *b_i/b_r+a_r/b_r* b_r^2       ]/(b_r^2+b_i^2)
           =(a_i*b_i+a_r*b_r)/(b_r^2+b_i^2)                                   (2)
      If instead b_i!=0, then
        c_r=(a_i-b_r*c_i)/b_i
      and thus
        a_r=b_r*(a_i-b_r*c_i)/b_i-b_i*c_i=b_r*a_i/b_i-c_i*(b_r^2/b_i+b_i)
      such that
        c_i=-(a_r-b_r*a_i/b_i)/(b_r^2/b_i+b_i)
           =(a_i*b_r-a_r*b_i)/(b_r^2+b_i^2)                                   (3)
      and
        c_r=-c_i*b_r/b_i+a_i/b_i
           =[-(a_i*b_r-a_r*b_i)*b_r/b_i+a_i/b_i*(b_r^2+b_i^2)]/(b_r^2+b_i^2)
           =[-(       -a_r*b_i)*b_r/b_i+a_i/b_i*(     +b_i^2)]/(b_r^2+b_i^2)
           =(a_r*b_r+a_i*b_i)/(b_r^2+b_i^2)                                   (4)
      As (1+2) fit to (3+4), we can use (3+4).*/
  "  "S_REAL" denominator=b.x*b.x+b.y*b.y;\n"
  "  return ("S_COMPLEX")((a.x*b.x+a.y*b.y)/denominator,\n"
  "                       (a.y*b.x-a.x*b.y)/denominator);\n"
  "}\n"
};

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //main function
int main(int argc, char *argv[])
{
    //initialize random number generator
  srand(time(NULL));

    //console interaction
  console(argc,argv);

    //initialize OpenGL
  initOpenGL(argc,argv);

    //intialize OpenCL
  initOpenCL(argc,argv);

    //initialize physics
  initPhysics();

    //initialize glasses
  initGlasses();

    //activate the interface
  glutMainLoop();
}

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //initialize OpenGL
void initOpenGL(int argc,char *argv[])
{
    //initialize frame counter
  frames=0;

    //initialize the GLUT library
  glutInit(&argc,argv);

    /*display mode
        GLUT_RGBA  =RGBA(activated per default, even if it is not mentioned below explicitly)
        GLUT_DOUBLE=double buffer
        GLUT_DEPTH =depth buffer*/
  glutInitDisplayMode(GLUT_RGBA|GLUT_DOUBLE|GLUT_DEPTH);

    //position
  glutInitWindowPosition(initialPositionX,initialPositionY);

    //dimensions
  if (initialWidth==0)
  {
    initialWidth =glutGet(GLUT_SCREEN_WIDTH);
    initialHeight=glutGet(GLUT_SCREEN_HEIGHT);
  }
  glutInitWindowSize(initialWidth,initialHeight);

    //create window
  glutCreateWindow(NAME);

    //initialize OpenGL extensions
  glewInit();

     //fullscreen
  if (!windowed)
  {
    char resolution[10];
    sprintf(resolution,"%ix%i",glutGet(GLUT_SCREEN_WIDTH),glutGet(GLUT_SCREEN_HEIGHT));
    glutGameModeString(resolution);
    glutEnterGameMode();
  }

    //keyboard
  initKeyboard();
  glutKeyboardFunc(keyboardNormal);
  glutSpecialFunc (keyboardSpecial);

    //mouse
  initMouse();
  glutMouseFunc        (mouse);
  glutMotionFunc       (mouseMotion);
  glutPassiveMotionFunc(mousePassiveMotion);

    //reshape function
  glutReshapeFunc(reshape);

    //idle function
  glutIdleFunc(idle);

    //rendering function
  glutDisplayFunc(render);

    //initialize observer
  initObserver();

    //enable depth testing
  glEnable(GL_DEPTH_TEST);

    //blending function
  glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

    //make points close to the observer larger than distant ones
  GLfloat attenuation[3],minimum,maximum;
  minimum       =.1,
  maximum       =100;
  attenuation[0]=0;
  attenuation[1]=0;
  #if EQUATION==0
    attenuation[2]=.0000002;
  #else
    attenuation[2]=.000000025;
  #endif
  glPointParameterfv(GL_POINT_DISTANCE_ATTENUATION,attenuation);
  glPointParameterfv(GL_POINT_SIZE_MIN,&minimum);
  glPointParameterfv(GL_POINT_SIZE_MAX,&maximum);

    //enable point smoothing (required only for older systems and without speed impact for newer ones)
  glEnable(GL_POINT_SMOOTH);

    //set line width
  glLineWidth(2.);

    //create 3D-texture for volume shader
  glGenTextures(1,&volumeTexture);

    //set last visualized slice of scalar fields and only visualized slice of vector fields
  sliceLever=1;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //initialize OpenCL
void initOpenCL(int argc,char *argv[])
{
    //CPU
  {
    N
      WHITE
        cout<<" CPU:";N
      GRAY
        cout<<"   Cores = "<<omp_get_num_procs();N
      DEFAULT
    N
  }

    //GPU
  {
      //use first platform (platforms are NVidia,AMD,...)
    cl_platform_id platform;
    char           platformName[100],version[100];
    clGetPlatformIDs(1,&platform,NULL);
    clGetPlatformInfo(platform,CL_PLATFORM_NAME   ,sizeof(platformName),platformName,NULL);
    clGetPlatformInfo(platform,CL_PLATFORM_VERSION,sizeof(version     ),version     ,NULL);

      //use GPU (not CPU,...)
    cl_uint gPUs;
    clGetDeviceIDs(platform,CL_DEVICE_TYPE_GPU,0,NULL,&gPUs);
    gPU=new cl_device_id[gPUs];
    clGetDeviceIDs(platform,CL_DEVICE_TYPE_GPU,gPUs,gPU,NULL);

      //create OpenCL
    cl_context_properties properties[]={CL_CONTEXT_PLATFORM,(cl_context_properties)platform, //specifies the platform to use
                                        CL_GL_CONTEXT_KHR  ,(cl_context_properties)glXGetCurrentContext(),
                                        CL_GLX_DISPLAY_KHR ,(cl_context_properties)glXGetCurrentDisplay(),
                                        0
                                       };
    openCL=clCreateContext(properties,1,&gPU[GPU],NULL,NULL,NULL);

      //create command queue
    cl_queue_properties propoperties[]={CL_QUEUE_PROPERTIES,0,0};
    openCLCommands=clCreateCommandQueueWithProperties(openCL,gPU[GPU],propoperties,NULL);

      //info output
    GRAY
      char gPUName[100];
      cl_ulong memory;
      cl_uint  clockRate,processors,dimensions,doublePrecision;
      size_t   threadsPerGroup;
      clGetDeviceInfo(gPU[GPU],CL_DEVICE_NAME                         ,sizeof(gPUName ), gPUName        ,NULL);
      clGetDeviceInfo(gPU[GPU],CL_DEVICE_GLOBAL_MEM_SIZE              ,sizeof(cl_ulong),&memory         ,NULL);
      clGetDeviceInfo(gPU[GPU],CL_DEVICE_MAX_CLOCK_FREQUENCY          ,sizeof(cl_uint ),&clockRate      ,NULL);
      clGetDeviceInfo(gPU[GPU],CL_DEVICE_MAX_COMPUTE_UNITS            ,sizeof(cl_uint ),&processors     ,NULL);
      clGetDeviceInfo(gPU[GPU],CL_DEVICE_MAX_WORK_ITEM_DIMENSIONS     ,sizeof(cl_uint ),&dimensions     ,NULL);
      clGetDeviceInfo(gPU[GPU],CL_DEVICE_MAX_WORK_GROUP_SIZE          ,sizeof(size_t  ),&threadsPerGroup,NULL);
      clGetDeviceInfo(gPU[GPU],CL_DEVICE_PREFERRED_VECTOR_WIDTH_DOUBLE,sizeof(cl_uint ),&doublePrecision,NULL);
      size_t *groupSize=new size_t[dimensions];
        clGetDeviceInfo(gPU[GPU],CL_DEVICE_MAX_WORK_ITEM_SIZES,dimensions*sizeof(size_t),groupSize,NULL);
        WHITE
          cout<<" GPU = "<<gPUName<<":";N
        GRAY
        cout<<"   Platform        = "<<platformName      <<", "<<version<<" ("<<gPUs<<" GPUs)";N
        cout<<"   Memory          = "<<memory/(1024*1024)<<" Mb";N
        cout<<"   Clock rate      = "<<clockRate         <<" Mhz";N
        cout<<"   Multiprocessors = "<<processors        <<" (each with its own cores)";N
        if (strcmp(gPUName,"GeForce GTX 970")==0)
          cout<<"   Processors      = 1664"<<endl;
        cout<<"   Group           = "<<groupSize[0];
        for (DWORD c=1;c<dimensions;c++) cout<<" x "<<groupSize[c];N
        cout<<"   Threads         = "<<threadsPerGroup   <<" per group";N
        if (doublePrecision) cout<<"   Double precision support"<<endl;
        else
        {
          RED
            cout<<"   No double precision support"<<endl;
          GRAY
        }
        N
      delete(groupSize);
    DEFAULT
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //initialize glasses
void initGlasses()
{
  #if GLASSES
      //initialize glasses
    WHITE
      cout<<" NVidia 3D Vision output:";N
    DARK_GRAY
      glasses=nvstusb_init(NULL); N
    DEFAULT

      //set vertical refresh rate
    nvstusb_set_rate(glasses,FREQUENCY);
  #endif
}

//#####################################################################################################################################################################################################

  //initialize keyboard
void initKeyboard()
{
    //keys
  keyF1    =false;
  keyF2    =false;
  keySpace =true;
  keyReturn=true;
  keyUp    =true;
  keyg     =false;
  keyt     =false;
  keys     =true;
  keyi     =false;
  key3     =false;

    //set alpha values of infos
  helpAlpha=keyF1;
  infoAlpha=keyF2;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //initialize mouse
void initMouse()
{
    //buttons
  mouseLeft  =false;
  mouseMiddle=false;
  mouseRight =false;

    //position
  mousePosition[0]=0;
  mousePosition[1]=0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //initialize observer
void initObserver()
{
    //set projection matrix
  glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(FOV,float(initialWidth)/initialHeight,CLIPPING[0],CLIPPING[1]);

    //set modelview matrix
  glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(OBSERVER_POSITION[0],OBSERVER_POSITION[1],OBSERVER_POSITION[2]);
    glRotatef(-90+OBSERVER_ROTATION,1,0,0);

    //remaining observer updates
  remainingUpdates=0;
}

//#####################################################################################################################################################################################################

  //initialize physics
void initPhysics()
{
    //info output
  WHITE
    cout<<" Physics:";N
  GRAY
    if (PRECISION==0) cout<<"   Single precision"<<endl;
    else              cout<<"   Double precision"<<endl;
    switch(INTEGRATOR)
    {
      case 0:
        cout<<"   Forward Euler time-integrator"<<endl;
      break;
      case 1:
        cout<<"   4th order Runge Kutta time-integrator"<<endl;
      break;
      case 2:
        cout<<"   Backward Euler time-integrator"<<endl;
      break;
    }
    switch(SPATIAL_ORDER)
    {
      case 0:
        cout<<"   2nd order space-integrator"<<endl;
      break;
      case 1:
        cout<<"   4th order space-integrator"<<endl;
      break;
    }
    switch(DISSIPATION)
    {
      case 0:
        cout<<"   No numerical dissipation"<<endl;
      break;
      case 1:
        cout<<"   Kreiss-Oliger dissipation"<<endl;
      break;
    }
    char dT[10];
    sprintf(dT,"%.1f",D_T);
    #if CARRIER>=1
      cout<<"   Courant number         = "<<COURANT;N
    #endif
    cout<<"   Time step size         = "<<dT;N
    #if CARRIER!=1
      cout<<"   Particles              = "<<PARTICLES;N
    #endif
    #if CARRIER>=1
      #if YS==0
        cout<<"   Grid dimensions        = "<<XS;N
      #elif ZS==0
        cout<<"   Grid dimensions        = "<<XS<<" x "<<YS<<" = "<<XS*YS;N
      #else
        cout<<"   Grid dimensions        = "<<XS<<" x "<<YS<<" x "<<ZS<<" = "<<XS*YS*ZS;N
      #endif
    #endif
    cout<<"   Calculations per frame = "<<CALCULATIONS_PER_FRAME;N
    N
  DEFAULT

    //initialize calculation counter
  calculations=0;

    //get basic physical variable kernel source code
  DWORD variableKernels;
  const char **variableSource=tVariables::source(variableKernels);

  static vector<string> translations;
  for (DWORD k=0;k<variableKernels;k++)
  {
    if (k==SHOWN_KERNEL) cout<<variableSource[k]<<endl;

    string translation=string(variableSource[k]);
    #ifndef USE_IMAGINARY_PART
      translation=removeMarkers(translation);
    #else
      translation=operatorsToFunctions(string(variableSource[k]));
    #endif

    translations.push_back(translation);
    variableSource[k]=translations.back().c_str();

    if (k==SHOWN_KERNEL) 
    {
      cout<<endl<<"########################################################################################################################################################################################################"<<endl<<endl;;
      cout<<variableSource[k]<<endl;
      exit(0);
    }
  }

  //create total kernel source code
  DWORD kernels     =sizeof(source)/8,
        totalKernels=kernels+variableKernels;
  const char **totalSource=new const char*[totalKernels];
  for (DWORD k=0;k<kernels        ;k++) totalSource[k        ]=source        [k];
  for (DWORD k=0;k<variableKernels;k++) totalSource[kernels+k]=variableSource[k];

    //load source code
  openCLProgram=clCreateProgramWithSource(openCL,totalKernels,totalSource,NULL,NULL);
  clBuildProgram(openCLProgram,0,NULL,"-cl-fast-relaxed-math",NULL,NULL); //-cl-fast-relaxed-math=no nans, no infinities and no invalid arguments for sqrt,...
  delete(totalSource);

    //create kernels
  createKernels();

    //GPU builder output
  #if GPU_BUILDER
    WHITE
      char output[100000];
      clGetProgramBuildInfo(openCLProgram,gPU[GPU],CL_PROGRAM_BUILD_LOG,sizeof(output),output,NULL);
      cout<<" GPU Builder output:";N
    DARK_GRAY
      cout<<output;N
    DEFAULT
    cl_build_status status;
    clGetProgramBuildInfo(openCLProgram,gPU[GPU],CL_PROGRAM_BUILD_STATUS,sizeof(status),&status,NULL);
    if (status==CL_BUILD_ERROR)
    {
      finishOpenCL();
      finishOpenGL();
      exit(0);
    }
  #endif

    //CPU
  {
      //text
    #if TEXT
      #pragma omp parallel for
      F_GRID
      {
        text[gZ][gY][gX].x=-999999; //-999999 will not be displayed
        text[gZ][gY][gX].y=-999999;
        text[gZ][gY][gX].z=-999999;
        text[gZ][gY][gX].w=-999999;
      }
    #endif

      //colors
    #if SCALARS_VIA_GPU
      #pragma omp parallel for
      F_GRID
      {
        scalarColor[gZ][gY][gX].x=0;
        scalarColor[gZ][gY][gX].y=0;
        scalarColor[gZ][gY][gX].z=0;
        scalarColor[gZ][gY][gX].w=1;
      }
    #endif

      //arrow colors and vertices
    #if ARROWS
        //colors
      #pragma omp parallel for
      F_V
      {
        for (BYTE c=0;c<COLORS;c++)
        {
          vectorColor[c][v].x=0;
          vectorColor[c][v].y=0;
          vectorColor[c][v].z=0;
          vectorColor[c][v].w=1;
        }
      }

        //vertices
      #pragma omp parallel for
      F_GRID
      {
        vectorVertex[2*(gX+(gY+gZ*YS)*XS)  ].x=(gX+1-(XS+1)/2.)*D_X;
        vectorVertex[2*(gX+(gY+gZ*YS)*XS)  ].y=(gY+1-(YS+1)/2.)*D_Y;
        vectorVertex[2*(gX+(gY+gZ*YS)*XS)  ].z=(gZ+1-(ZS+1)/2.)*D_Z;
        vectorVertex[2*(gX+(gY+gZ*YS)*XS)  ].w=1;
        vectorVertex[2*(gX+(gY+gZ*YS)*XS)+1]  =vectorVertex[2*(gX+(gY+gZ*YS)*XS)];
      }
    #endif

      //1D-function vertices
    #if FUNCTION_1D
      #pragma omp parallel for
      F_X
      {
        functionVertex[gX].x=(gX+1-(XS+1)/2.)*D_X;
        functionVertex[gX].y=0;
        functionVertex[gX].z=0;
        functionVertex[gX].w=1;
      }
    #endif
  }

    //GPU
  #if TEXT
    OPEN_CL_ALLOCATE(VECTOR   ,text       ,,3,XS*YS*ZS)
  #endif
  #if	SCALARS_VIA_GPU
    OPEN_CL_ALLOCATE(cl_float4,scalarColor,,3,XS*YS*ZS)
  #endif
  #if ARROWS
    for (BYTE c=0;c<COLORS;c++) OPEN_CL_ALLOCATE(cl_float4,vectorColor ,[c],1,2*XS*YS*ZS)
                                OPEN_CL_ALLOCATE(cl_float4,vectorVertex,   ,1,2*XS*YS*ZS)
  #endif
  #if FUNCTION_1D
    OPEN_CL_ALLOCATE(cl_float4,functionVertex,,1,XS)
  #endif

    //enable OpenCL access
  #if TEXT
    OPEN_GL_2_OPEN_CL(text,)
  #endif

    //allocate and enable OpenCL access for kernel return values
  OPEN_CL_ALLOCATE(long,returnLong,,1,1)
  OPEN_GL_2_OPEN_CL(returnLong,)

    //start physics output
  #if PHYSICS
    WHITE
      cout<<" Physics output:";N
    DEFAULT
  #endif

    //show equation
  #if CARRIER==0
    #if EQUATION==0
      COUT_H("Newtonian gravitation (Carrier=0, Equation=0)")
    #else
      COUT_H("Hydrogen (Carrier=0, Equation=1)")
    #endif
  #elif CARRIER==1
    #if EQUATION==_0
      COUT_H("Scalar wave equation (Carrier=1, Equation=_0)")
    #elif EQUATION==_1
      COUT_H("Maxwell's equation (Carrier=1, Equation=_1)")
    #elif EQUATION==_2
      COUT_H("Einstein's equation (Carrier=1, Equation=_2)")
    #elif EQUATION==_01
      COUT_H("Electromaterial equation (Carrier=1, Equation=_01)")
    #elif EQUATION==_12_EM
      COUT_H("Einstein-Maxwell equation (Carrier=1, Equation=_12_EM)")
    #elif EQUATION==_12
      COUT_H("Electrogravitational equation (Carrier=1, Equation=_12)")
    #elif EQUATION==_012_KG
      COUT_H("Klein-Gordon-like equation (Carrier=1, Equation=_012_KG)")
    #elif EQUATION==_012_C_KG
      COUT_H("Complex Klein-Gordon-like equation (Carrier=1, Equation=_012_C_KG)")
    #elif EQUATION==_012
      COUT_H("World equation (Carrier=1, Equation=_012)")
    #elif EQUATION==_C_012
      COUT_H("Complex world equation (Carrier=1, Equation=_C_012)")
    #elif EQUATION==_3
      COUT_H("Weak interaction equation (Carrier=1, Equation=_3)")
    #elif EQUATION==_4
      COUT_H("Nonrelativistic hydrodynamics (Carrier=1, Equation=_4)")
    #elif EQUATION==_5
      COUT_H("Real Klein-Gordon equation (Carrier=1, Equation=_5)")
    #else
      COUT_H("Multi-particle Klein-Gordon equation with EM-field (Carrier=1, Equation=_51)")
    #endif
  #else
    #if EQUATION==0
      COUT_H("1D neoclassical quantum mechanics (Carrier=2, Equation=0)")
    #else
      COUT_H("Harmonic dicing (Carrier=2, Equation=1)")
    #endif
  #endif

    //create basic physical variables
  variables=new tVariables;
  initVariables();

    //Runge Kutta
  #if INTEGRATOR==1
      //create Runge-Kutta physical variables
    k13=new tVariables;
    k24=new tVariables;
    sum=new tVariables;

      //enable OpenCL access to Runge-Kutta physical variables
    k13->openGL2OpenCL();
    k24->openGL2OpenCL();
    sum->openGL2OpenCL();
  #endif

    //set the alpha value of selected field text
  fieldAlpha=1;
}

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //exit program
void leave()
{
  finishPhysics();
  finishOpenCL();
  finishOpenGL();
  exit(0);
}

//#####################################################################################################################################################################################################

  //finish physics
void finishPhysics()
{
    //Runge Kutta
  #if INTEGRATOR==1
      //disable OpenCL access to Runge-Kutta physical variables
    sum->openCL2OpenGL();
    k24->openCL2OpenGL();
    k13->openCL2OpenGL();

      //destroy Runge-Kutta physical variables
    delete(sum);
    delete(k24);
    delete(k13);
  #endif

    //disable OpenCL access and deallocate for kernel return values
  OPEN_CL_2_OPEN_GL(returnLong,)
  OPEN_CL_DEALLOCATE(returnLong,);

    //disable OpenCL access
  #if TEXT
    OPEN_CL_2_OPEN_GL(text,)
  #endif

    //deallocate arrays
  #if FUNCTION_1D
    OPEN_CL_DEALLOCATE(functionVertex,);
  #endif
  #if ARROWS
                                    OPEN_CL_DEALLOCATE(vectorVertex,);
    for (SBYTE c=COLORS-1;c>=0;c--)	OPEN_CL_DEALLOCATE(vectorColor ,[c]);
  #endif
  #if SCALARS_VIA_GPU
    OPEN_CL_DEALLOCATE(scalarColor,);
  #endif
  #if TEXT
    OPEN_CL_DEALLOCATE(text,);
  #endif

    //destroy basic physical variables
  finishVariables();
  delete(variables);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //finish OpenCL
void finishOpenCL()
{
    //destroy GPU identifier
  delete(gPU);

    //destroy kernels
  destroyKernels();

    //deallocate OpenCL core
  clReleaseCommandQueue(openCLCommands);
  clReleaseContext(openCL);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //finish OpenGL
void finishOpenGL()
{
    //destroy 3D-texture for volume shader
  glDeleteTextures(1,&volumeTexture);
}

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //display help text in console
void help()
{
  N
    WHITE
      cout<<" Usage:";N
    GRAY
      cout<<"   exe [OPTIONS]";N
      N
    WHITE
      cout<<" Options:";N
    GRAY
      cout<<"   --help              display this help"<<endl
          <<"   -w                  window mode (maximized window)"<<endl
          <<"   -w width height     window mode with specified dimensions"<<endl
          <<"   -w x y width height window mode with specified position and dimensions";N
      N
    WHITE
      cout<<" Controls:";N
    GRAY
      cout<<"   Press F1 when program is running to access control help";N
    DEFAULT
  N

  exit(0);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*console interaction
      argc=number of command line arguments
      argv=          command line arguments*/
void console(int argc,char *argv[])
{
    //header
  N
  BLUE
    cout<<" "<<NAME<<endl
        <<endl
        <<" Author  = Reiner Birkl"<<endl
        <<" Version = "<<VERSION;N N
  DEFAULT

    //fullscreen is default
  windowed     =false;
  initialWidth =0; //0=maximized
  initialHeight=0;

    //options
  if (argc>=2)
  {
    if (argc==2 && strcmp(argv[1],"--help")==0) help();
    if (argc==2 && strcmp(argv[1],"-w"    )==0) windowed=true; else
    if (argc==4 && strcmp(argv[1],"-w"    )==0)
    {
      if (!str2Int(argv[2],initialWidth) || !str2Int(argv[3],initialHeight))
      {
        N
        RED
          cout<<" Error: width and height must be numerical values.";N
        DEFAULT
        N

        exit(0);
      }
      windowed=true;
    } else
    if (argc==6 && strcmp(argv[1],"-w"    )==0)
    {
      if (!str2Int(argv[2],initialPositionX) || !str2Int(argv[3],initialPositionY) || !str2Int(argv[4],initialWidth) || !str2Int(argv[5],initialHeight))
      {
        N
        RED
          cout<<" Error: x, y, width and height must be numerical values.";N
        DEFAULT
        N

        exit(0);
      }
      windowed=true;
    }
    else
    {
      N
      RED
        cout<<" Error: Illegal options, use"<<endl
            <<"          exe --help"<<endl
            <<"        for help.";N
      DEFAULT
      N

      exit(0);
    }
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //visualize info
void visualizeInfo()
{
    /*visualize help text
        ACTIVATED=is the key activated?
          -1=not applicable
          0 =false
          1 =true
        KEY      =help key
        TEXT     =help text*/
  #define HELP_TEXT(ACTIVATED,KEY,TEXT)\
  {\
    float color[3];\
    if (ACTIVATED==-1)\
    {\
      color[0]=1;\
      color[1]=1;\
      color[2]=1;\
    }\
    else if (ACTIVATED==0)\
    {\
      color[0]=1;\
      color[1]=0;\
      color[2]=0;\
    }\
    else\
    {\
      color[0]=0;\
      color[1]=1;\
      color[2]=0;\
    }\
    screenText(glutGet(GLUT_WINDOW_WIDTH)-370,35+y,KEY ,0,GLUT_BITMAP_HELVETICA_18,color[0],color[1],color[2],.7*helpAlpha);\
    screenText(glutGet(GLUT_WINDOW_WIDTH)-245,35+y,"-" ,0,GLUT_BITMAP_HELVETICA_18,1,1,1                     ,.1*helpAlpha);\
    screenText(glutGet(GLUT_WINDOW_WIDTH)-225,35+y,TEXT,0,GLUT_BITMAP_HELVETICA_18,.5,.5,1                   ,.7*helpAlpha);\
    y+=25;\
  }

    /*visualize info text
        LABEL =label text
        FORMAT=format for number
        NUMBER=number*/
  #define INFO_TEXT(LABEL,FORMAT,NUMBER)\
  {\
    char text[10];\
    sprintf(text,FORMAT,NUMBER);\
    screenText(20 ,35+y,LABEL,0,GLUT_BITMAP_HELVETICA_18,1,1,1,.1*infoAlpha);\
    screenText(130,35+y,text ,0,GLUT_BITMAP_HELVETICA_18,.5,.5,1,.3*infoAlpha);\
    y+=25;\
  }

    //help
  if (helpAlpha>.01)
  {
    WORD y=0;
    if (keyReturn)
    {
      HELP_TEXT(keyF1    ,"F1"          ,"toggle this help")
      HELP_TEXT(keyF2    ,"F2"          ,"toggle info")
      y+=20;
      HELP_TEXT(-1       ,"esc"         ,"exit")
      y+=20;
      HELP_TEXT(keySpace ,"space"       ,"toggle integrator")
    }
    HELP_TEXT  (keyReturn,"return"      ,"toggle visualization")
    if (keyReturn)
    {
      #if CARRIER==1
        y+=20;
        HELP_TEXT(keyUp  ,"up"          ,"toggle field factors")
        HELP_TEXT(-1     ,"down"        ,"current field info")
        HELP_TEXT(-1     ,"left"        ,"last field")
        HELP_TEXT(-1     ,"right"       ,"next field")
      #endif
      y+=20;
      HELP_TEXT(-1       ,"o"           ,"original observer")
      HELP_TEXT(-1       ,"f"           ,"front observer")
      #if CARRIER==1
        y+=20;
        HELP_TEXT(keyg   ,"g"           ,"toggle grid")
        #if TEXT
          HELP_TEXT(keyt ,"t"           ,"toggle grid text")
        #endif
        y+=20;
        HELP_TEXT(keys   ,"s"           ,"toggle volumetric shader")
        #ifdef USE_IMAGINARY_PART
          HELP_TEXT(keyi   ,"i"           ,"toggle imaginary part")
        #endif
        #if EQUATION==_01 || EQUATION==_012 || EQUATION==_C_012
          y+=20;
          HELP_TEXT(-1   ,"0"           ,"perturb")
        #endif
      #endif
      #if GLASSES
        HELP_TEXT(key3   ,"3"           ,"toggle glasses")
      #endif
      y+=20;
      HELP_TEXT(-1       ,"mouse left"  ,"rotate physics")
      HELP_TEXT(-1       ,"mouse right" ,"translate physics")
      #if CARRIER==1
        HELP_TEXT(-1     ,"mouse middle","slice field")
      #endif
    }
  }

    //info
  if (infoAlpha>.01 && keyReturn)
  {
      //compute frames per second
    float        time      =T;
    static float fPS       =0;
    static DWORD lastFrames=0;
    static float lastTime  =time;
    if (time-lastTime>100)
    {
      fPS       =(frames-lastFrames)*1000/float(time-lastTime);
      lastFrames=frames;
      lastTime  =time;
    }

      //visualize info
    WORD y=0;
    INFO_TEXT("Frame"      ,"%d"    ,frames)
    INFO_TEXT("Real time"  ,"%.1f s",float(time)/1000)
    y+=20;
    INFO_TEXT("FPS"        ,"%.2f"  ,fPS)
    y+=20;
    INFO_TEXT("Calculation","%d"    ,calculations)
    INFO_TEXT("Sim time"   ,"%.1f"  ,calculations*D_T)
  }

    //visualize field info
  visualizeFieldInfo();

    //update alpha values
  static bool first=true;
  static long lastTime;
  if (first) first=false;
  else
  {
    if (!keyF1) helpAlpha *=                pow(.8*   helpAlpha ,(T-lastTime)/100.);
    else        helpAlpha  =1-(1-helpAlpha)*pow(.8*(1-helpAlpha),(T-lastTime)/100.);
    if (!keyF2) infoAlpha *=                pow(.8*   infoAlpha ,(T-lastTime)/100.);
    else        infoAlpha  =1-(1-infoAlpha)*pow(.8*(1-infoAlpha),(T-lastTime)/100.);
                fieldAlpha*=								pow(.9999*fieldAlpha,(T-lastTime)/100.);
  }
  lastTime=T;
}

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  /*transform a string to an integer
      str2Int=is the string a numerical value?*/
bool str2Int(char *string,WORD &integer)
{
    //determine number of characters
  BYTE digits=0;
  while (string[digits]!=0) digits++;

    //are all characters digits?
  for (BYTE c=0;c<digits;c++) if ((WORD)string[c]<48 || (WORD)string[c]>57) return false;

    //create integer
  integer=0;
  for (BYTE c=0;c<digits;c++) integer+=((WORD)string[c]-48)*pow(10,digits-1-c);

  return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*set console color
      which=color
        -1=default
         0=black
         1=red
         2=green
         3=orange
         4=dark blue
         5=magenta
         6=cyan
         7=gray
         8=dark gray
         9=light red
        10=light green
        11=yellow
        12=blue
        13=pink
        14=light cyan
        15=white*/
void consoleColor(SBYTE which)
{
    //reset console color
  if (which!=-1) consoleColor(-1);

    //set console color
  switch(which)
  {
    case -1:
      write(0,"\033[0m",4);
    break;

    case 0:
      write(0,"\033[30m",5);
    break;
    case 1:
      write(0,"\033[31m",5);
    break;
    case 2:
      write(0,"\033[32m",5);
    break;
    case 3:
      write(0,"\033[33m",5);
    break;
    case 4:
      write(0,"\033[34m",5);
    break;
    case 5:
      write(0,"\033[35m",5);
    break;
    case 6:
      write(0,"\033[36m",5);
    break;
    case 7:
      write(0,"\033[37m",5);
    break;

    case 8:
      write(0,"\033[30;1m",7);
    break;
    case 9:
      write(0,"\033[31;1m",7);
    break;
    case 10:
      write(0,"\033[32;1m",7);
    break;
    case 11:
      write(0,"\033[33;1m",7);
    break;
    case 12:
      write(0,"\033[34;1m",7);
    break;
    case 13:
      write(0,"\033[35;1m",7);
    break;
    case 14:
      write(0,"\033[36;1m",7);
    break;
    case 15:
      write(0,"\033[37;1m",7);
    break;
  }
}

//#####################################################################################################################################################################################################

  /*transform Cartesian world coordinates to screen coordinates
      world =world  coordinates
      screen=screen coordinates*/
void world2Screen(float world[3],float screen[3])
{
  float modelview[4][4];
  glGetFloatv(GL_MODELVIEW_MATRIX,(GLfloat*)modelview);
  screen[0]=modelview[0][0]*world[0]+modelview[1][0]*world[1]+modelview[2][0]*world[2];
  screen[1]=modelview[0][1]*world[0]+modelview[1][1]*world[1]+modelview[2][1]*world[2];
  screen[2]=modelview[0][2]*world[0]+modelview[1][2]*world[1]+modelview[2][2]*world[2];
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*transform Cartesian screen coordinates to world coordinates
      screen=screen coordinates
      world =world  coordinates*/
void screen2World(float screen[3],float world[3])
{
  float modelview[4][4];
  glGetFloatv(GL_MODELVIEW_MATRIX,(GLfloat*)modelview);
  world[0]=modelview[0][0]*screen[0]+modelview[0][1]*screen[1]+modelview[0][2]*screen[2];
  world[1]=modelview[1][0]*screen[0]+modelview[1][1]*screen[1]+modelview[1][2]*screen[2];
  world[2]=modelview[2][0]*screen[0]+modelview[2][1]*screen[1]+modelview[2][2]*screen[2];
}

//#####################################################################################################################################################################################################

  /*set the destination for a smooth observer update
      destination=observer destination
        0=original orientation and position
        1=front view*/
void setObserver(BYTE destination)
{
    //save modelview matrix
  glGetFloatv(GL_MODELVIEW_MATRIX,(GLfloat*)modelviewStart);

      //set destination modelview matrix
    if (destination==0)
    {
      glLoadIdentity();
      glTranslatef(OBSERVER_POSITION[0],OBSERVER_POSITION[1],OBSERVER_POSITION[2]);
      glRotatef(-90+OBSERVER_ROTATION,1,0,0);
    }
    else
    {
      glLoadIdentity();
      glTranslatef(modelviewStart[3][0],modelviewStart[3][1],modelviewStart[3][2]);
      glRotatef(-90,1,0,0);
    }
    glGetFloatv(GL_MODELVIEW_MATRIX,(GLfloat*)modelviewDestination);

    //load modelview matrix
  glLoadMatrixf((GLfloat*)modelviewStart);

    //remaining observer updates
  remainingUpdates=400;

    //update progress
  progress=0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //update observer
void updateObserver()
{
  static bool first=true;
  static long lastTime;
  if (first) first=false;
  else if (remainingUpdates>0)
  {
      //compute modelview matrix
    float modelview[4][4];
    progress=1-(1-progress)*pow(.5*(1-progress),(T-lastTime)/500.);
    for (BYTE r=0;r<4;r++)
    for (BYTE c=0;c<4;c++) modelview[r][c]=(1-progress)*modelviewStart[r][c]+progress*modelviewDestination[r][c];

      //orthogonalize sub-3x3 matrix of modelview matrix using Gram-Schmidt
    float matrix[3][3],iLength;
    F_A matrix[a][0]=modelview[a][0];
    iLength=1/sqrt(SQR(matrix[0][0])+SQR(matrix[1][0])+SQR(matrix[2][0]));
    F_A matrix[a][0]*=iLength;
    F_A matrix[a][1]= modelview[a][1]
                     -(matrix[0][0]*modelview[0][1]+matrix[1][0]*modelview[1][1]+matrix[2][0]*modelview[2][1])*matrix[a][0];
    iLength=1/sqrt(SQR(matrix[0][1])+SQR(matrix[1][1])+SQR(matrix[2][1]));
    F_A matrix[a][1]*=iLength;
    F_A matrix[a][2]= modelview[a][2]
                     -(matrix[0][0]*modelview[0][2]+matrix[1][0]*modelview[1][2]+matrix[2][0]*modelview[2][2])*matrix[a][0]
                     -(matrix[0][1]*modelview[0][2]+matrix[1][1]*modelview[1][2]+matrix[2][1]*modelview[2][2])*matrix[a][1];
    iLength=1/sqrt(SQR(matrix[0][2])+SQR(matrix[1][2])+SQR(matrix[2][2]));
    F_A matrix[a][2]*=iLength;
    F_A F_B modelview[a][b]=matrix[a][b];

      //set modelview matrix
    glLoadMatrixf((GLfloat*)modelview);

      //remaining observer updates
    remainingUpdates--;
  }
  lastTime=T;
}

//#####################################################################################################################################################################################################

  //begin screen visualization
void beginScreen()
{
    //set projection matrix
  glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0,glutGet(GLUT_WINDOW_WIDTH),0,glutGet(GLUT_WINDOW_HEIGHT));
    glScalef(1,-1,1);
    glTranslatef(0,-glutGet(GLUT_WINDOW_HEIGHT),0);

    //set modelview matrix
  glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    //disable depth testing
  glDisable(GL_DEPTH_TEST);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //end screen visualization
void endScreen()
{
    //restore render state
  glEnable(GL_DEPTH_TEST);
    glPopMatrix();
  glMatrixMode(GL_PROJECTION);
    glPopMatrix();
  glMatrixMode(GL_MODELVIEW);
}

//#####################################################################################################################################################################################################

  /*begin stereo visualization
      eye
        -1=left
         0=no stereo
         1=right*/
void beginStereo(SBYTE eye)
{
  #if GLASSES
    if (eye!=0)
    {
        //save matrices
      glPushMatrix();
        glMatrixMode(GL_PROJECTION);
      glPushMatrix();
        glMatrixMode(GL_MODELVIEW);

          //set matrices
        glMatrixMode(GL_PROJECTION);
          float aspect=float(initialWidth)/initialHeight,
                shift =-eye*EYE_DISTANCE/2,
                factor1=CLIPPING[0]*tan(FOV/2*M_PI/180),
                factor2=CLIPPING[0]/FOCUS;
          glLoadIdentity();
          glFrustum(-aspect*factor1+shift*factor2,
                     aspect*factor1+shift*factor2,-factor1,factor1,CLIPPING[0],CLIPPING[1]);
        glMatrixMode(GL_MODELVIEW);
          float modelview[4][4];
          glGetFloatv(GL_MODELVIEW_MATRIX,(GLfloat*)modelview);
          glTranslatef(shift*modelview[0][0],shift*modelview[1][0],shift*modelview[2][0]);
    }
  #endif
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*end stereo visualization
      eye
        -1=left
         0=no stereo
         1=right*/
void endStereo(SBYTE eye)
{
  #if GLASSES
    if (eye!=0)
    {
        //load matrices
      glMatrixMode(GL_PROJECTION);
        glPopMatrix();
      glMatrixMode(GL_MODELVIEW);
        glPopMatrix();

        //show result on front buffer
      nvstusb_swap(glasses,(nvstusb_eye)((eye+1)/2),glutSwapBuffers);
    }
    else
  #endif
  glutSwapBuffers();
}

//#####################################################################################################################################################################################################

  /*load shader
      source=source code
      result=(shader) program*/
GLuint loadShader(const char *source)
{
    //create program
  GLuint program=glCreateProgram();

    //create shader
  GLuint shader=glCreateShader(GL_FRAGMENT_SHADER);

    //attach shader to program
  glAttachShader(program,shader);

    //load source code
  glShaderSource(shader,1,&source,NULL);

    //compile shader
  glCompileShader(shader);

    //print compilation info
  char *info;
  int   infoLength;
  glGetShaderiv(shader,GL_INFO_LOG_LENGTH,&infoLength);
  if (infoLength>1)
  {
    info=new char[infoLength];
      int writtenLength;
      glGetShaderInfoLog(shader,infoLength,&writtenLength,info);
      cout<<info<<endl;
    delete info;
    leave();
  }

    //link shader
  glLinkProgram(program);

    //print linking info
  glGetProgramiv(program,GL_INFO_LOG_LENGTH,&infoLength);
  if (infoLength>1)
  {
    info=new char[infoLength];
      int writtenLength;
      glGetProgramInfoLog(program,infoLength,&writtenLength,info);
      cout<<info<<endl;
    delete info;
    leave();
  }

    //return (shader) program
  return program;
}

//#####################################################################################################################################################################################################

  /*compute bounding box of grid such that the bounding is given in screen coordinates
      width,height,depth=dimensions of grid around which the bounding box is to be computed
      boundingBoxWorld  =bounding box in world coordinates (dimensions 8x3)*/
void boundingBox(float width,float height,float depth,float boundingBoxWorld[8][3])
{
    //determine the eight corners of the grid in world coordinates
  float gridWorld[8][3];
  for (BYTE p=0;p<8;p++)
  {
    gridWorld[p][0]=(1-2*( p   %2))*width /2;
    gridWorld[p][1]=(1-2*((p/2)%2))*height/2;
    gridWorld[p][2]=(1-2*((p/4)%2))*depth /2;
  }

    //transform from world to screen coordinates
  float gridScreen[8][3];
  for (BYTE p=0;p<8;p++) world2Screen(gridWorld[p],gridScreen[p]);

    //compute the bounding box of the obtained eight points in screen coordinates
  float boundingBoxScreen[8][3];
  for (BYTE p=0;p<8;p++) for (BYTE c=0;c<3;c++) boundingBoxScreen[p][c]=gridScreen[0][c];
  for (BYTE p=1;p<8;p++)
  {
    /*4   *   *   *   *   *   7
         *                 *
      *    *             *    *
             2 * * * * 6
      *      *         *      *
             *         *
      *      *         *      *
             0 * * * * 1
      *    *             *    *
         *                 *
      3   *   *   *   *   *   5*/

    boundingBoxScreen[0][0]=min(boundingBoxScreen[0][0],gridScreen[p][0]);
    boundingBoxScreen[0][1]=min(boundingBoxScreen[0][1],gridScreen[p][1]);
    boundingBoxScreen[0][2]=min(boundingBoxScreen[0][2],gridScreen[p][2]);
    boundingBoxScreen[1][0]=max(boundingBoxScreen[1][0],gridScreen[p][0]);
    boundingBoxScreen[1][1]=min(boundingBoxScreen[1][1],gridScreen[p][1]);
    boundingBoxScreen[1][2]=min(boundingBoxScreen[1][2],gridScreen[p][2]);
    boundingBoxScreen[2][0]=min(boundingBoxScreen[2][0],gridScreen[p][0]);
    boundingBoxScreen[2][1]=max(boundingBoxScreen[2][1],gridScreen[p][1]);
    boundingBoxScreen[2][2]=min(boundingBoxScreen[2][2],gridScreen[p][2]);
    boundingBoxScreen[3][0]=min(boundingBoxScreen[3][0],gridScreen[p][0]);
    boundingBoxScreen[3][1]=min(boundingBoxScreen[3][1],gridScreen[p][1]);
    boundingBoxScreen[3][2]=max(boundingBoxScreen[3][2],gridScreen[p][2]);
    boundingBoxScreen[4][0]=min(boundingBoxScreen[4][0],gridScreen[p][0]);
    boundingBoxScreen[4][1]=max(boundingBoxScreen[4][1],gridScreen[p][1]);
    boundingBoxScreen[4][2]=max(boundingBoxScreen[4][2],gridScreen[p][2]);
    boundingBoxScreen[5][0]=max(boundingBoxScreen[5][0],gridScreen[p][0]);
    boundingBoxScreen[5][1]=min(boundingBoxScreen[5][1],gridScreen[p][1]);
    boundingBoxScreen[5][2]=max(boundingBoxScreen[5][2],gridScreen[p][2]);
    boundingBoxScreen[6][0]=max(boundingBoxScreen[6][0],gridScreen[p][0]);
    boundingBoxScreen[6][1]=max(boundingBoxScreen[6][1],gridScreen[p][1]);
    boundingBoxScreen[6][2]=min(boundingBoxScreen[6][2],gridScreen[p][2]);
    boundingBoxScreen[7][0]=max(boundingBoxScreen[7][0],gridScreen[p][0]);
    boundingBoxScreen[7][1]=max(boundingBoxScreen[7][1],gridScreen[p][1]);
    boundingBoxScreen[7][2]=max(boundingBoxScreen[7][2],gridScreen[p][2]);
  }

    //transform from screen to world coordinates
  for (BYTE p=0;p<8;p++) screen2World(boundingBoxScreen[p],boundingBoxWorld[p]);
}

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  /*visualize 2D-screen text
      mode
        0=put the text at x
        1=center the screen text horizontally?
        2=continue after last text*/
void screenText(SWORD x,SWORD y,const char *text,BYTE mode,void *font,float red,float green,float blue,float alpha)
{
    //begin screen visualization
  beginScreen();

      //enable blending
    glEnable(GL_BLEND);

      //determine used x-position
    static SWORD usedX;
    if (mode==0) usedX=x; else
    if (mode==1) usedX=glutGet(GLUT_WINDOW_WIDTH)/2-glutBitmapLength(font,(BYTE*)text)/2;

      //visualize text
    glColor4f(red,green,blue,.34*alpha);
    static SBYTE jitter[3][2]={{0,0},{1,0},{0,1}};
    for (BYTE j=0;j<3;j++)
    {
      glRasterPos2f(usedX+jitter[j][0],y+jitter[j][1]);
      glutBitmapString(font,(BYTE*)text);
    }

      //update used x-position
    usedX+=glutBitmapLength(font,(BYTE*)text);

      //disable blending
    glDisable(GL_BLEND);

    //end screen visualization
  endScreen();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //visualize 3D-scene text
void sceneText(float x,float y,float z,const char *text,float size,float red,float green,float blue,float alpha)
{
    //save modelview matrix
  glPushMatrix();

      //set color
    glColor4f(red,green,blue,alpha);

      //set position
    glTranslatef(x,y,z);

      //set orientation
    float modelview[4][4];
    glGetFloatv(GL_MODELVIEW_MATRIX,(GLfloat*)modelview);
      modelview[0][0]=1;
      modelview[0][1]=0;
      modelview[0][2]=0;
      modelview[1][0]=0;
      modelview[1][1]=1;
      modelview[1][2]=0;
      modelview[2][0]=0;
      modelview[2][1]=0;
      modelview[2][2]=1;
    glLoadMatrixf((GLfloat*)modelview);

      //set scale
    glScalef(size,size,size);

      /*Let us abbreviate h:=glutStrokeHeight(GLUT_STROKE_ROMAN). Then the letters a,c,e,i,... have the height h/2, because the remaining height 2*h/4 is consumed by the upper part of the letters
        b,d,f,h,... and the lower part of the letters g,j,p,q,.... Hence, changing (x,y,z) from the bottom of letters a,c,e,i,... to their centers means translating -h/4 in y-direction*/
    glTranslatef(-glutStrokeLength(GLUT_STROKE_ROMAN,(BYTE*)text)/2,-glutStrokeHeight(GLUT_STROKE_ROMAN)/4,0);

      //visualize text
    glutStrokeString(GLUT_STROKE_ROMAN,(BYTE*)text);

    //load modelview matrix
  glPopMatrix();
}

//#####################################################################################################################################################################################################

  /*set arrow color
      which=which color array (0,1,...)*/
void colorArrow(BYTE which,float tailRed,float tailGreen,float tailBlue,float tailAlpha,float headRed,float headGreen,float headBlue,float headAlpha)
{
  #if ARROWS
      //CPU
    #pragma omp parallel for
    F_V_2
    {
      vectorColor[which][v  ].x=tailRed;
      vectorColor[which][v  ].y=tailGreen;
      vectorColor[which][v  ].z=tailBlue;
      vectorColor[which][v  ].w=tailAlpha;
      vectorColor[which][v+1].x=headRed;
      vectorColor[which][v+1].y=headGreen;
      vectorColor[which][v+1].z=headBlue;
      vectorColor[which][v+1].w=headAlpha;
    }

      //GPU
    CPU_2_GPU(cl_float4,vectorColor,[which])
  #endif
}

//#####################################################################################################################################################################################################

  /*get part of number
      number=the considered number*/
template<typename TYPE>
inline TYPE getPart(complex<TYPE> number)
{
  if (keyi) return number.imag();
  else      return number.real();
}
template<typename TYPE>
inline TYPE getPart(TYPE number)
{
  return number;
}

//#####################################################################################################################################################################################################

  /*visualize volume
      TYPE         =type of field in {REAL,COMPLEX}
      field        =                scalar field
      field__OpenCL=OpenCL array of scalar field
      offset       =offset the scalar field is first reduced by
      factor       =factor the scalar field is afterwards multiplied with
      BH           =use black hole volume shader?*/
template <typename TYPE>
void volume(TYPE *field,cl_mem field__OpenCL,REAL offset,REAL factor,bool BH)
{
  #ifdef XS
  #ifdef YS
  #ifdef ZS
      //load shader
    static bool first=true;
    static GLuint volume,volumeDSG,volumeBH;
    if (first)
    {
      first=false;
      volume   =loadShader(SOURCE_VOLUME);
      volumeDSG=loadShader(SOURCE_VOLUME_DSG);
      volumeBH =loadShader(SOURCE_VOLUME_BH);
    }

      //compute bounding box
    float boundingBoxWorld[8][3];
    boundingBox(WIDTH,HEIGHT,DEPTH,boundingBoxWorld);

      //compute texture coordinate and vertex array (that way, we do not use glTexCoord3D(...) and glVertex4f(...) calls, but further optimizations are not required, because this is no bottleneck)
    static float texCoord[SLICES*4*3],
                 vertex  [SLICES*4*3];
    DWORD slices=sliceLever*SLICES;
    #pragma omp parallel for
    for (int s=0;s<slices;s++)
    {
      DWORD index=s*4*3;
      float factor1=s/(SLICES-1.),
            factor2=1-factor1;
      texCoord[index   ]=0;
      texCoord[index+1 ]=0;
      texCoord[index+2 ]=factor1;
      texCoord[index+3 ]=1;
      texCoord[index+4 ]=0;
      texCoord[index+5 ]=factor1;
      texCoord[index+6 ]=1;
      texCoord[index+7 ]=1;
      texCoord[index+8 ]=factor1;
      texCoord[index+9 ]=0;
      texCoord[index+10]=1;
      texCoord[index+11]=factor1;
      vertex  [index   ]=factor1*boundingBoxWorld[3][0]+factor2*boundingBoxWorld[0][0];
      vertex  [index+1 ]=factor1*boundingBoxWorld[3][1]+factor2*boundingBoxWorld[0][1];
      vertex  [index+2 ]=factor1*boundingBoxWorld[3][2]+factor2*boundingBoxWorld[0][2];
      vertex  [index+3 ]=factor1*boundingBoxWorld[5][0]+factor2*boundingBoxWorld[1][0];
      vertex  [index+4 ]=factor1*boundingBoxWorld[5][1]+factor2*boundingBoxWorld[1][1];
      vertex  [index+5 ]=factor1*boundingBoxWorld[5][2]+factor2*boundingBoxWorld[1][2];
      vertex  [index+6 ]=factor1*boundingBoxWorld[7][0]+factor2*boundingBoxWorld[6][0];
      vertex  [index+7 ]=factor1*boundingBoxWorld[7][1]+factor2*boundingBoxWorld[6][1];
      vertex  [index+8 ]=factor1*boundingBoxWorld[7][2]+factor2*boundingBoxWorld[6][2];
      vertex  [index+9 ]=factor1*boundingBoxWorld[4][0]+factor2*boundingBoxWorld[2][0];
      vertex  [index+10]=factor1*boundingBoxWorld[4][1]+factor2*boundingBoxWorld[2][1];
      vertex  [index+11]=factor1*boundingBoxWorld[4][2]+factor2*boundingBoxWorld[2][2];
    }

      //bind texture
    glBindTexture(GL_TEXTURE_3D,volumeTexture);

      //use no mipmaps, which increases performance enourmously
    glTexParameteri(GL_TEXTURE_3D,GL_TEXTURE_MIN_FILTER,GL_LINEAR); //default=GL_NEAREST_MIPMAP_LINEAR

      //smooth scalar field
    #if SMOOTHNESS==0
      glTexParameteri(GL_TEXTURE_3D,GL_TEXTURE_MAG_FILTER,GL_NEAREST); //default=GL_LINEAR
    #else
      glTexParameteri(GL_TEXTURE_3D,GL_TEXTURE_MAG_FILTER,GL_LINEAR ); //default=GL_LINEAR
    #endif

      //clamping is required, and using the automatic way here is much faster than a manual implementation in the shader (border means that zero and not the outermost texel color is taken)
    glTexParameteri(GL_TEXTURE_3D,GL_TEXTURE_WRAP_R,GL_CLAMP_TO_BORDER); //default=GL_REPEAT
    glTexParameteri(GL_TEXTURE_3D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_BORDER); //default=GL_REPEAT
    glTexParameteri(GL_TEXTURE_3D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_BORDER); //default=GL_REPEAT

    #if SCALARS_VIA_GPU
        //set scalar color
      const REAL factorAlpha=.5*300/SLICES;
      OPEN_GL_2_OPEN_CL(scalarColor,)
        if constexpr (std::is_same_v<TYPE,REAL>)
        {
          OPEN_CL_EXECUTE_5(setRealColor,scalarColor__OpenCL,,field__OpenCL,,factor,,offset,,factorAlpha,)
        }
        else
        {
          const char use_real_part=!keyi;
          OPEN_CL_EXECUTE_6(setComplexColor,scalarColor__OpenCL,,field__OpenCL,,factor,,offset,,factorAlpha,,use_real_part,)
        }
      OPEN_CL_2_OPEN_GL(scalarColor,)

        //create 3D-texture
      glBindBuffer(GL_PIXEL_UNPACK_BUFFER,scalarColor__OpenGL);
        glTexImage3D(GL_TEXTURE_3D,0,GL_RGBA,XS,YS,ZS,0,GL_RGBA,GL_FLOAT,NULL);
      glBindBuffer(GL_PIXEL_UNPACK_BUFFER,0);
    #else
        //force all OpenCL commands to be finished
      clFinish(openCLCommands); //required to prevent a flickering of scalar fields (if different major GPU hardware generations are used simulataneously), but makes the visualization somewhat slower

        //put field into 3D-texture
      static BYTE data[XS*YS*ZS*4]; //blue is used to compute normal vectors and must thus be a monotonously rising function of the absolute field value
      const  BYTE factorAlpha=128*300/SLICES;
      #pragma omp parallel for
      F_GRID
      {
        DWORD indexScalar=(gZ*YS+gY)*XS+gX,
              indexVector=indexScalar*4;
        float value      =factor*(getPart(field[indexScalar]-offset)),
              modified,modified2,modified3;
        if (value<0)
        {
          #if SMOOTHNESS<2
            modified=min(1.f,-value);
          #else
            #if SCALE==0
              modified=tanh(-value);
            #else
              modified=.5*(1+tanh(log(-value)/4));
            #endif
          #endif
          modified2=SQR(modified),
          modified3=modified2*modified;
          data[indexVector  ]=255*modified2;
          data[indexVector+1]=128*modified3;
        }
        else
        {
          #if SMOOTHNESS<2
            modified=min(1.f,value);
          #else
            #if SCALE==0
              modified=tanh(value);
            #else
              modified=.5*(1+tanh(log(value)/4));
            #endif
          #endif
          modified2=SQR(modified),
          modified3=modified2*modified;
          data[indexVector  ]=128*modified3;
          data[indexVector+1]=255*modified2;
        }
        data[indexVector+2]=255        *modified;
        data[indexVector+3]=factorAlpha*modified3;
      }
      glTexImage3D(GL_TEXTURE_3D,0,GL_RGBA,XS,YS,ZS,0,GL_RGBA,GL_UNSIGNED_BYTE,&data[0]); //3D-texture uses fast 8-bit floats, unless GL_RGBA32F_ARB is used instead of first GL_RGBA, which is much slower*/
    #endif

      //use volume shader
    GLuint program;
    if (!BH) if (!keys) program=volume;
             else       program=volumeDSG;
    else                program=volumeBH;
    glUseProgram(program);

        //set global shader variables
      glUniform3f(glGetUniformLocation(program,"boundingBoxRelative0"),boundingBoxWorld[0][0]/WIDTH,boundingBoxWorld[0][1]/HEIGHT,boundingBoxWorld[0][2]/DEPTH);
      glUniform3f(glGetUniformLocation(program,"boundingBoxRelative1"),boundingBoxWorld[1][0]/WIDTH,boundingBoxWorld[1][1]/HEIGHT,boundingBoxWorld[1][2]/DEPTH);
      glUniform3f(glGetUniformLocation(program,"boundingBoxRelative2"),boundingBoxWorld[2][0]/WIDTH,boundingBoxWorld[2][1]/HEIGHT,boundingBoxWorld[2][2]/DEPTH);
      glUniform3f(glGetUniformLocation(program,"boundingBoxRelative3"),boundingBoxWorld[3][0]/WIDTH,boundingBoxWorld[3][1]/HEIGHT,boundingBoxWorld[3][2]/DEPTH);
      if (keys)
      {
          //normalized vector in upwards screen direction
        float up[3];
        up[0]=-boundingBoxWorld[1][0]-boundingBoxWorld[3][0];
        up[1]=-boundingBoxWorld[1][1]-boundingBoxWorld[3][1];
        up[2]=-boundingBoxWorld[1][2]-boundingBoxWorld[3][2];
        float length =sqrt(SQR(up[0])+SQR(up[1])+SQR(up[2]));
        for (BYTE c=0;c<3;c++) up[c]/=length;
        glUniform3f(glGetUniformLocation(program,"up"),up[0],up[1],up[2]);

          //normalized vector in upwards and outer screen direction
        float upOut[3];
        upOut[0]=-boundingBoxWorld[0][0]-boundingBoxWorld[1][0];
        upOut[1]=-boundingBoxWorld[0][1]-boundingBoxWorld[1][1];
        upOut[2]=-boundingBoxWorld[0][2]-boundingBoxWorld[1][2];
        length =sqrt(SQR(upOut[0])+SQR(upOut[1])+SQR(upOut[2]));
        for (BYTE c=0;c<3;c++) upOut[c]/=length;
        glUniform3f(glGetUniformLocation(program,"upOut"),upOut[0],upOut[1],upOut[2]);
      }

        //begin visualization (disable depth test and mask for speed)
      if (!(keyg || keyt || BH)) glDisable(GL_DEPTH_TEST);
      glDepthMask(GL_FALSE);
      glEnable(GL_BLEND);
      glEnable(GL_TEXTURE_3D);

        //set texture coordinate and vertex array
      glTexCoordPointer(3,GL_FLOAT,0,&texCoord);
      glVertexPointer  (3,GL_FLOAT,0,&vertex);

        //visualize transparent planes in bounding box
      glEnableClientState(GL_TEXTURE_COORD_ARRAY);
      glEnableClientState(GL_VERTEX_ARRAY);
        glDrawArrays(GL_QUADS,0,slices*4);
      glDisableClientState(GL_VERTEX_ARRAY);
      glDisableClientState(GL_TEXTURE_COORD_ARRAY);

        //end visualization
      glDisable(GL_TEXTURE_3D);
      glDisable(GL_BLEND);
      glDepthMask(GL_TRUE);
      if (!(keyg || keyt || BH)) glEnable(GL_DEPTH_TEST);

      //unuse volume shader
    glUseProgram(0);
  #endif
  #endif
  #endif
}

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

/*process keyboard
      key  =key code
      (x,y)=mouse position when key pressed*/
void keyboard(WORD key,int x, int y)
{
  switch(key)
  {
      //help
    case 10001: //F1
      keyF1=!keyF1;
    break;

      //info
    case 10002: //F2
      keyF2=!keyF2;
    break;

      //exit
    case 27:
      leave();
    break;

      //toggle integrator
    case ' ':
      keySpace=!keySpace;
    break;

      //toggle visualization
    case 13:
      keyReturn=!keyReturn;

      if (keyReturn)
      {
          //minimize alpha values if we activate visualization without info or help being displayed in upper corners of screen
        if (!keyF1) helpAlpha=0;
        if (!keyF2) infoAlpha=0;

          //demand initial resolution, as the field might have changed strongly when not visualized
        initialResolution=true;
      }
    break;

      //current field info
    case 10101: //up
      #if CARRIER>=1
        keyUp=!keyUp;

          //demand initial resolution, as the field might have changed strongly when automatic field factor computation was deactivated
        if (keyUp) initialResolution=true;
      #endif
    break;

      //current field info
    case 10103: //down
      #if CARRIER>=1
        fieldAlpha=1;
      #endif
    break;

      //last field
    case 10100: //left
      #if CARRIER==1
        switchFields(-1);
      #endif
    break;

      //next field
    case 10102: //right
      #if CARRIER==1
        switchFields(1);
      #endif
    break;

      //reset observer
    case 'o':
      setObserver(0);
    break;

      //front view
    case 'f':
      setObserver(1);
    break;

      //toggle grid visualization
    case 'g':
      keyg=!keyg;
    break;

      //toggle grid text visualization
    case 't':
      keyt=!keyt;
    break;

      //toggle volumetric shader
    case 's':
      keys=!keys;
    break;

      //toggle imaginary part
    case 'i':
      keyi=!keyi;
    break;

    //perturb
    case '0':
      #if CARRIER==1 && (EQUATION==_01 || EQUATION==_012 || EQUATION==_C_012)
        perturbation();
      #endif
    break;

      //toggle glasses
    case '3':
      key3=!key3;
    break;
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*process mouse
      button=changed button
      state =change
      (x,y) =mouse position*/
void mouse(int button,int state,int x,int y)
{
    //treat pressed mouse buttons
  switch(button)
  {
    case GLUT_LEFT_BUTTON:
      if (state==GLUT_DOWN) mouseLeft=true;
      else                  mouseLeft=false;
    break;
    case GLUT_MIDDLE_BUTTON:
      if (state==GLUT_DOWN) mouseMiddle=true;
      else                  mouseMiddle=false;
    break;
    case GLUT_RIGHT_BUTTON:
      if (state==GLUT_DOWN) mouseRight=true;
      else                  mouseRight=false;
    break;
  }

    //treat mouse motion
  if (mouseLeft)
  {
    float modelview[4][4];
    glGetFloatv(GL_MODELVIEW_MATRIX,(GLfloat*)modelview);
    glRotatef(OBSERVER_VELOCITY_ANGULAR*(x-mousePosition[0]),modelview[0][1],modelview[1][1],modelview[2][1]);
    glRotatef(OBSERVER_VELOCITY_ANGULAR*(y-mousePosition[1]),modelview[0][0],modelview[1][0],modelview[2][0]);
  } else
  if (mouseRight)
  {
    float modelview[4][4],
          dX=-OBSERVER_VELOCITY_LINEAR*(x-mousePosition[0]),
          dY=-OBSERVER_VELOCITY_LINEAR*(y-mousePosition[1]);
    glGetFloatv(GL_MODELVIEW_MATRIX,(GLfloat*)modelview);
    glTranslatef(dX*modelview[0][0]+dY*modelview[0][2],
                 dX*modelview[1][0]+dY*modelview[1][2],
                 dX*modelview[2][0]+dY*modelview[2][2]);
  }
  #if CARRIER==1
    else if (mouseMiddle)
    {
        //shift last visualized slice of scalar fields and only visualized slice of vector fields
      sliceLever+=.01*(y-mousePosition[1]);
      if (sliceLever<0) sliceLever=0;
      if (sliceLever>1) sliceLever=1;
    }
  #endif

    //store mouse position
  mousePosition[0]=x;
  mousePosition[1]=y;

    //remaining observer updates
  if (mouseLeft || mouseRight) remainingUpdates=0;
}

//#####################################################################################################################################################################################################

  /*windows reshape function
      width,height=new window dimensions*/
void reshape(int width,int height)
{
    //set projection matrix
  static bool first=true;
  if (first)
  {
    first=false;
    glMatrixMode(GL_PROJECTION);
      glLoadIdentity();
      gluPerspective(FOV,float(width)/height,CLIPPING[0],CLIPPING[1]);
    glMatrixMode(GL_MODELVIEW);
  }

    //set viewport
  glViewport(0,0,width,height);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //idle function
void idle()
{
    //update observer
  updateObserver();

    //block physics initially to display the initial configuration
  static bool first=true;
  if (first) first=false;
  else
  {
      //physics
    if (keySpace)
    {
        //update physical variables
      COUT_H("LOOP BELOW -------------------------------------------------------")
      for (WORD i=0;i<CALCULATIONS_PER_FRAME;i++)
      #if INTEGRATOR==0 || INTEGRATOR==2
          //forward and backward Euler
        #if INTEGRATOR==0
          COUT_HN("Forward Euler")
        #else
          COUT_HN("Backward Euler")
        #endif
        variables->timeDerivative(variables,variables);
      #else
          //Runge-Kutta 4th order
        rungeKutta();
      #endif
      P_N

        //damping
      if (DAMPING!=1) *variables*=DAMPING;

        //update calculation counter
      calculations+=CALCULATIONS_PER_FRAME;
    }

      //faint model rotation
    #if CARRIER==0
      if (!mouseLeft && !mouseMiddle && !mouseRight && keyReturn) glRotatef(-.03-.3*keySpace-.1*(GLASSES && key3 && !keySpace)/*stereo activated*/,0,0,1);
    #endif
  }

    //render
  render();
}

//#####################################################################################################################################################################################################

  //OpenGL rendering function
void render()
{
    //order benchmark reset
  static bool reset       =true,
              oldKeyReturn=true;
  if (   (keyReturn || oldKeyReturn)/*frame will be visualized*/
      || !keySpace                  /*integrator deactivated  */) reset=true;

    //go through eyes
  bool stereo=GLASSES && key3 && !keySpace && keyReturn;
  for (SBYTE eye=-stereo;eye<=stereo;eye+=1+stereo)
  {
      //begin stereo visualization
    beginStereo(eye);

        //render OpenGL (we use oldKeyReturn, which is keyReturn delayed by one frame, to draw both to the back and front buffer)
      if (      keyReturn/*visualization activated*/
          || oldKeyReturn/*visualization activated last frame*/) for (BYTE f=0;f<2-keyReturn; f++) /*back and front buffer*/ {normalRender(stereo); if (f==0 && !keyReturn) glutSwapBuffers();}
      else 																													 																													minimalRender(reset);

      //end stereo visualization
    endStereo(eye);
  }
  oldKeyReturn=keyReturn;
}

//#####################################################################################################################################################################################################

  /*render normally
      stereo=is stereo activated?*/
void normalRender(bool stereo)
{
    //clear color buffer
  background(false);
  glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

      //compute ancillary quantities for reduced grid dimensions
    #if CARRIER==1 || TEXT
      float i2GX,i2GY,i2GZ;
      WORD  planesXM1,planesYM1,planesZM1;
      if (keyg || keyt)
      {
        planesXM1=10;
        planesYM1=10;
        planesZM1=5;
        while (planesXM1>1 && XS%planesXM1>0) planesXM1--;
        while (planesYM1>1 && YS%planesYM1>0) planesYM1--;
        while (planesZM1>1 && ZS%planesZM1>0) planesZM1--;
        i2GX=XS/planesXM1;
        i2GY=YS/planesYM1;
        i2GZ=ZS/planesZM1;
      }
    #endif

      //visualize grid
    #if CARRIER==1
      if (keyg)
      {
        gridColor();
        glLineWidth(1.);
        glBegin(GL_LINES);
          for (SDWORD iX=0;iX<=planesXM1;iX++)
          {
            DWORD gX=iX*i2GX;
            if (gX>=XS) gX=XS-1;
            for (SDWORD iY=0;iY<=planesYM1;iY++)
            {
              DWORD gY=iY*i2GY;
              if (gY>=YS) gY=YS-1;
              glVertex3f((gX+1-(XS+1)/2.)*D_X,(gY+1-(YS+1)/2.)*D_Y,(0   +1-(ZS+1)/2.)*D_Z);
              glVertex3f((gX+1-(XS+1)/2.)*D_X,(gY+1-(YS+1)/2.)*D_Y,(ZS-1+1-(ZS+1)/2.)*D_Z);
            }
          }
          for (SDWORD iX=0;iX<=planesXM1;iX++)
          {
            DWORD gX=iX*i2GX;
            if (gX>=XS) gX=XS-1;
            for (SDWORD iZ=0;iZ<=planesZM1;iZ++)
            {
              DWORD gZ=iZ*i2GZ;
              if (iZ==planesZM1) gZ=ZS-1;
              glVertex3f((gX+1-(XS+1)/2.)*D_X,(0   +1-(YS+1)/2.)*D_Y,(gZ+1-(ZS+1)/2.)*D_Z);
              glVertex3f((gX+1-(XS+1)/2.)*D_X,(YS-1+1-(YS+1)/2.)*D_Y,(gZ+1-(ZS+1)/2.)*D_Z);
            }
          }
          for (SDWORD iY=0;iY<=planesYM1;iY++)
          {
            DWORD gY=iY*i2GY;
            if (gY>=YS) gY=YS-1;
            for (SDWORD iZ=0;iZ<=planesZM1;iZ++)
            {
              DWORD gZ=iZ*i2GZ;
              if (iZ==planesZM1) gZ=ZS-1;
              glVertex3f((0   +1-(XS+1)/2.)*D_X,(gY+1-(YS+1)/2.)*D_Y,(gZ+1-(ZS+1)/2.)*D_Z);
              glVertex3f((XS-1+1-(XS+1)/2.)*D_X,(gY+1-(YS+1)/2.)*D_Y,(gZ+1-(ZS+1)/2.)*D_Z);
            }
          }
        glEnd();
        glLineWidth(2.);
      }
    #endif

      //visualize grid text
    #if TEXT
      if (keyt)
      {
          //get text values
        OPEN_CL_EXECUTE_1(setText,text__OpenCL,)

          //copy from GPU to CPU
        GPU_2_CPU_OPEN_CL(VECTOR,text,)

          //visualize
        float scale=.2;
        static char text[40],number[8];
        for (SDWORD iX=0;iX<=planesXM1;iX++)
        {
          DWORD gX=iX*i2GX;
          if (gX>=XS) gX=XS-1;
          for (SDWORD iY=0;iY<=planesYM1;iY++)
          {
            DWORD gY=iY*i2GY;
            if (gY>=YS) gY=YS-1;
            for (SDWORD iZ=0;iZ<=planesZM1;iZ++)
            {
              DWORD gZ=iZ*i2GZ;
              if (iZ==planesZM1) gZ=ZS-1;
              sprintf(text,"");
              BYTE counter=(::text[gZ][gY][gX].x!=-999999)+(::text[gZ][gY][gX].y!=-999999)+(::text[gZ][gY][gX].z!=-999999)+(::text[gZ][gY][gX].w!=-999999);
              if (counter>1) strcat(text,"(");
                bool first=true;
                if (::text[gZ][gY][gX].x!=-999999) {                              first=false; sprintf(number,"%.3g",::text[gZ][gY][gX].x); strcat(text,number);}
                if (::text[gZ][gY][gX].y!=-999999) {if (!first) strcat(text,","); first=false; sprintf(number,"%.3g",::text[gZ][gY][gX].y); strcat(text,number);}
                if (::text[gZ][gY][gX].z!=-999999) {if (!first) strcat(text,","); first=false; sprintf(number,"%.3g",::text[gZ][gY][gX].z); strcat(text,number);}
                if (::text[gZ][gY][gX].w!=-999999) {if (!first) strcat(text,",");              sprintf(number,"%.3g",::text[gZ][gY][gX].w); strcat(text,number);}
              if (counter>1) strcat(text,")");
              if (counter>0) sceneText((gX+1-.5*(XS+1))*D_X,(gY+1-.5*(YS+1))*D_Y,(gZ+1-.5*(ZS+1))*D_Z,text,scale/counter,.25,.25,.5,1);
            }
          }
        }
      }
    #endif

      //visualize physical variables
    visualizeVariables();

      //visualize info();
    if (!stereo) visualizeInfo();

    //update frame counter
  if (!stereo) frames++;
  else
  {
    static bool eye=0;
    if (eye==1) frames++;
    eye=!eye;
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*render as few as possible to boost the performance of OpenCL
      reset=reset benchmark?*/
void minimalRender(bool &reset)
{
    //maximize alpha value
  infoAlpha=1;

    //begin screen visualization
  beginScreen();

      //visualize quad
    background(true);
    glBegin(GL_QUADS);
      glVertex2f(10 ,10);
      glVertex2f(220,10);
      glVertex2f(220,120);
      glVertex2f(10 ,120);
    glEnd();

    //end screen visualization
  endScreen();

    //force all OpenGL and OpenCL commands to be finished
  glFinish();
  clFinish(openCLCommands);

    //reset benchmark
  static DWORD beginCalculations;
  static float beginTime;
  if (reset)
  {
    beginCalculations=calculations;
    beginTime        =T;
  }

    //visualize info
  WORD y=0;
  INFO_TEXT("Calculation","%d"  ,calculations)
  INFO_TEXT("Sim time"   ,"%.1f",calculations*D_T)
  y+=20;
  if (keySpace && !reset) INFO_TEXT("Benchmark"  ,"%.1f ms",(T-beginTime)/float(calculations-beginCalculations))
  reset=false;
}

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //random double number in the interval [left,right], including the interval boundaries
double random(double left,double right)
{
    //rand() returns a random integer out of {0,...,RAND_MAX}
  return left+(double)(rand())/RAND_MAX*(right-left);
}

//#####################################################################################################################################################################################################

  /*Random radius between innerR and outerR. The probability distribution function is chosen in a way, such that combining this function with the two below results in a constant Cartesian probability
    distribution.*/
double randomR(double innerR,double outerR)
{
  return pow(random(double(CUB(innerR)),double(CUB(outerR))),1./3);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //random theta angle (from 0 to pi); first companian of randomR
double randomTheta()
{
  return asin(random(double(-1),double(1)))+M_PI/2;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //random phi angle (from 0 to 2*pi); second companion of randomR
double randomPhi()
{
  return random(double(0),2*M_PI);
}

//#####################################################################################################################################################################################################

  //determines random spherical coords, using randomR, randomTheta, and randomPhi, and returns the corresponing x-coordinate
double randomX(double innerR,double outerR)
{
  spherical[0]=randomR(innerR,outerR);
  spherical[1]=randomTheta();
  spherical[2]=randomPhi();

  return spherical[0]*sin(spherical[1])*cos(spherical[2]);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //this function should be called right after randomX and it returns the corresponding y-coordinate
double randomY()
{
  return spherical[0]*sin(spherical[1])*sin(spherical[2]);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //this function should be called right after randomY and it returns the corresponding z-coordinate
double randomZ()
{
  return spherical[0]*cos(spherical[1]);
}

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //round to the number of given digits
double round(double number,int digits)
{
  if (number==INFINITY) return INFINITY;
  double power=pow(10,int(log(number)/log(10))-digits);
  return long(number/power)*power;
}

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //periodically restrict the given number to [0,size-1]
inline DWORD r(SDWORD number,SDWORD size)
{
  if (number< 0   ) return number+size; else
  if (number>=size) return number-size;
  else              return number;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*change selected field
      dField=field index change*/
void switchFields(SBYTE dField)
{
    //switch selected field
  #ifdef VISUALIZED_FIELDS
    if (dField<0 && selectedField>0 || dField>0 && selectedField<VISUALIZED_FIELDS-1)
    {
      selectedField=(BYTE(selectedField+dField))%VISUALIZED_FIELDS;
      initialResolution=true;
    }
  #endif

    //set field colors
  fieldColors();

    //set alpha value of field text
  fieldAlpha=1;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //Runge-Kutta 4th order
void rungeKutta()
{
  /*The 4th order Runge-Kutta method is (ignoring strict syntax)

      //compute k1,k2,k3,k4
    variables->timeDerivative(k1,          variables);
    variables->timeDerivative(k2,.5*D_T*k1+variables);
    variables->timeDerivative(k3,.5*D_T*k2+variables);
    variables->timeDerivative(k4,   D_T*k3+variables);

      //compute sum=D_T*(k1+2*k2+2*k3+k4)/6
    sum=(k1+2*(k2+k3)+k4)*D_T/6.;

      //compute physical variables
    variables+=sum;

  and below we use a highly optimized form:*/

    //compute k1
  COUT_HN("Runge-Kutta k1")
  variables->timeDerivative(sum/*=k1*/,variables);
    *sum/*=k1*/*=.5;

    //compute k2
  *k13               =*sum/*=.5*k1*/;
  *k13/*=.5*    k1*/*=D_T;
  *k13/*=.5*D_T*k1*/+=*variables;
  directComputations(k13,false);
  COUT_HN("Runge-Kutta k13")
  variables->timeDerivative(k24/*=k2*/,k13/*=.5*D_T*k1+variables*/);
    *sum/*=.5*k1*/+=*k24/*=k2*/;

    //compute k3
  *k24/*=       k2*/*=.5*D_T;
  *k24/*=.5*D_T*k2*/+=*variables;
  directComputations(k24,false);
  COUT_HN("Runge-Kutta k24")
  variables->timeDerivative(k13/*=k3*/,k24/*=.5*D_T*k2+variables*/);
    *sum/*=.5*k1+k2   */+=*k13/*=k3*/;
    *sum/*=.5*k1+k2+k3*/*=2;

    //compute k4
  *k13/*=    k3*/*=D_T;
  *k13/*=D_T*k3*/+=*variables;
  directComputations(k13,false);
  COUT_HN("Runge-Kutta k13")
  variables->timeDerivative(k24/*=k4*/,k13/*=D_T*k3+variables*/);
    *sum/*=k1+2*(k2+k3)*/+=*k24/*=k4*/;

    /*compute sum=D_T*(k1+2*(k2+k3)+k4)/6 (already started above to reduce the number of k... physical variables)*/
  *sum/*=k1+2*(k2+k3)+k4*/*=D_T/6.;

    //compute physical variables
  *variables+=*sum;
  directComputations(variables,false);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //compute exponential function and remember the number of usages in the variable exponentials
#define EXP(FACTOR,EXPONENT) (gX==0 && gY==0 && gZ==0?exponential(FACTOR,EXPONENT):FACTOR*exp(EXPONENT))
REAL exponential(REAL factor,REAL exponent)
{
  if (factor!=0) exponentials++;
  return factor*exp(exponent);
}

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //initialize basic variables
void initVariables()
{
    //initial configuration
  COUT_HN("Initial configuration")
  initialConfiguration();

    //set selected field
  selectedField=INITIAL_SELECTED_FIELD;

    //demand initial resolution
  initialResolution=true;

    //initial field colors
  #if CARRIER==1
    fieldColors();
  #endif

    //copy to GPU
  #ifdef BASIC_VARIABLE_0_NAME
    #ifdef BASIC_VARIABLE_0_FOR
      BASIC_VARIABLE_0_FOR
    #endif
      CPU_2_GPU(
                 #if BASIC_VARIABLE_0_TYPE==N_INT
                  INT,
                 #elif BASIC_VARIABLE_0_TYPE==N_INT_64
                  long,
                #elif BASIC_VARIABLE_0_TYPE==N_REAL
                  REAL,
                #elif BASIC_VARIABLE_0_TYPE==N_COMPLEX
                  COMPLEX,
                #elif BASIC_VARIABLE_0_TYPE==N_VECTOR
                  VECTOR,
                #else
                  C_VECTOR,
                #endif
                variables->BASIC_VARIABLE_0_NAME,
                #ifdef BASIC_VARIABLE_0_BRACKETS
                  BASIC_VARIABLE_0_BRACKETS
                #endif
               )
  #endif
  #ifdef BASIC_VARIABLE_1_NAME
    #ifdef BASIC_VARIABLE_1_FOR
      BASIC_VARIABLE_1_FOR
    #endif
      CPU_2_GPU(
                 #if BASIC_VARIABLE_1_TYPE==N_INT
                  INT,
                 #elif BASIC_VARIABLE_1_TYPE==N_INT_64
                  long,
                #elif BASIC_VARIABLE_1_TYPE==N_REAL
                  REAL,
                #elif BASIC_VARIABLE_1_TYPE==N_COMPLEX
                  COMPLEX,
                #elif BASIC_VARIABLE_1_TYPE==N_VECTOR
                  VECTOR,
                #else
                  C_VECTOR,
                #endif
                variables->BASIC_VARIABLE_1_NAME,
                #ifdef BASIC_VARIABLE_1_BRACKETS
                  BASIC_VARIABLE_1_BRACKETS
                #endif
               )
  #endif
  #ifdef BASIC_VARIABLE_2_NAME
    #ifdef BASIC_VARIABLE_2_FOR
      BASIC_VARIABLE_2_FOR
    #endif
      CPU_2_GPU(
                 #if BASIC_VARIABLE_2_TYPE==N_INT
                  INT,
                 #elif BASIC_VARIABLE_2_TYPE==N_INT_64
                  long,
                #elif BASIC_VARIABLE_2_TYPE==N_REAL
                  REAL,
                #elif BASIC_VARIABLE_2_TYPE==N_COMPLEX
                  COMPLEX,
                #elif BASIC_VARIABLE_2_TYPE==N_VECTOR
                  VECTOR,
                #else
                  C_VECTOR,
                #endif
                variables->BASIC_VARIABLE_2_NAME,
                #ifdef BASIC_VARIABLE_2_BRACKETS
                  BASIC_VARIABLE_2_BRACKETS
                #endif
               )
  #endif
  #ifdef BASIC_VARIABLE_3_NAME
    #ifdef BASIC_VARIABLE_3_FOR
      BASIC_VARIABLE_3_FOR
    #endif
      CPU_2_GPU(
                 #if BASIC_VARIABLE_3_TYPE==N_INT
                  INT,
                 #elif BASIC_VARIABLE_3_TYPE==N_INT_64
                  long,
                #elif BASIC_VARIABLE_3_TYPE==N_REAL
                  REAL,
                #elif BASIC_VARIABLE_3_TYPE==N_COMPLEX
                  COMPLEX,
                #elif BASIC_VARIABLE_3_TYPE==N_VECTOR
                  VECTOR,
                #else
                  C_VECTOR,
                #endif
                variables->BASIC_VARIABLE_3_NAME,
                #ifdef BASIC_VARIABLE_3_BRACKETS
                  BASIC_VARIABLE_3_BRACKETS
                #endif
               )
  #endif
  #ifdef BASIC_VARIABLE_4_NAME
    #ifdef BASIC_VARIABLE_4_FOR
      BASIC_VARIABLE_4_FOR
    #endif
      CPU_2_GPU(
                 #if BASIC_VARIABLE_4_TYPE==N_INT
                  INT,
                 #elif BASIC_VARIABLE_4_TYPE==N_INT_64
                  long,
                #elif BASIC_VARIABLE_4_TYPE==N_REAL
                  REAL,
                #elif BASIC_VARIABLE_4_TYPE==N_COMPLEX
                  COMPLEX,
                #elif BASIC_VARIABLE_4_TYPE==N_VECTOR
                  VECTOR,
                #else
                  C_VECTOR,
                #endif
                variables->BASIC_VARIABLE_4_NAME,
                #ifdef BASIC_VARIABLE_4_BRACKETS
                  BASIC_VARIABLE_4_BRACKETS
                #endif
               )
  #endif
  #ifdef BASIC_VARIABLE_5_NAME
    #ifdef BASIC_VARIABLE_5_FOR
      BASIC_VARIABLE_5_FOR
    #endif
      CPU_2_GPU(
                 #if BASIC_VARIABLE_5_TYPE==N_INT
                  INT,
                 #elif BASIC_VARIABLE_5_TYPE==N_INT_64
                  long,
                #elif BASIC_VARIABLE_5_TYPE==N_REAL
                  REAL,
                #elif BASIC_VARIABLE_5_TYPE==N_COMPLEX
                  COMPLEX,
                #elif BASIC_VARIABLE_5_TYPE==N_VECTOR
                  VECTOR,
                #else
                  C_VECTOR,
                #endif
                variables->BASIC_VARIABLE_5_NAME,
                #ifdef BASIC_VARIABLE_5_BRACKETS
                  BASIC_VARIABLE_5_BRACKETS
                #endif
               )
  #endif
  #ifdef BASIC_VARIABLE_6_NAME
    #ifdef BASIC_VARIABLE_6_FOR
      BASIC_VARIABLE_6_FOR
    #endif
      CPU_2_GPU(
                 #if BASIC_VARIABLE_6_TYPE==N_INT
                  INT,
                 #elif BASIC_VARIABLE_6_TYPE==N_INT_64
                  long,
                #elif BASIC_VARIABLE_6_TYPE==N_REAL
                  REAL,
                #elif BASIC_VARIABLE_6_TYPE==N_COMPLEX
                  COMPLEX,
                #elif BASIC_VARIABLE_6_TYPE==N_VECTOR
                  VECTOR,
                #else
                  C_VECTOR,
                #endif
                variables->BASIC_VARIABLE_6_NAME,
                #ifdef BASIC_VARIABLE_6_BRACKETS
                  BASIC_VARIABLE_6_BRACKETS
                #endif
               )
  #endif
  #ifdef BASIC_VARIABLE_7_NAME
    #ifdef BASIC_VARIABLE_7_FOR
      BASIC_VARIABLE_7_FOR
    #endif
      CPU_2_GPU(
                 #if BASIC_VARIABLE_7_TYPE==N_INT
                  INT,
                 #elif BASIC_VARIABLE_7_TYPE==N_INT_64
                  long,
                #elif BASIC_VARIABLE_7_TYPE==N_REAL
                  REAL,
                #elif BASIC_VARIABLE_7_TYPE==N_COMPLEX
                  COMPLEX,
                #elif BASIC_VARIABLE_7_TYPE==N_VECTOR
                  VECTOR,
                #else
                  C_VECTOR,
                #endif
                variables->BASIC_VARIABLE_7_NAME,
                #ifdef BASIC_VARIABLE_7_BRACKETS
                  BASIC_VARIABLE_7_BRACKETS
                #endif
               )
  #endif
  #ifdef BASIC_VARIABLE_8_NAME
    #ifdef BASIC_VARIABLE_8_FOR
      BASIC_VARIABLE_8_FOR
    #endif
      CPU_2_GPU(
                 #if BASIC_VARIABLE_8_TYPE==N_INT
                  INT,
                 #elif BASIC_VARIABLE_8_TYPE==N_INT_64
                  long,
                #elif BASIC_VARIABLE_8_TYPE==N_REAL
                  REAL,
                #elif BASIC_VARIABLE_8_TYPE==N_COMPLEX
                  COMPLEX,
                #elif BASIC_VARIABLE_8_TYPE==N_VECTOR
                  VECTOR,
                #else
                  C_VECTOR,
                #endif
                variables->BASIC_VARIABLE_8_NAME,
                #ifdef BASIC_VARIABLE_8_BRACKETS
                  BASIC_VARIABLE_8_BRACKETS
                #endif
               )
  #endif
  #ifdef BASIC_VARIABLE_9_NAME
    #ifdef BASIC_VARIABLE_9_FOR
      BASIC_VARIABLE_9_FOR
    #endif
      CPU_2_GPU(
                 #if BASIC_VARIABLE_9_TYPE==N_INT
                  INT,
                 #elif BASIC_VARIABLE_9_TYPE==N_INT_64
                  long,
                #elif BASIC_VARIABLE_9_TYPE==N_REAL
                  REAL,
                #elif BASIC_VARIABLE_9_TYPE==N_COMPLEX
                  COMPLEX,
                #elif BASIC_VARIABLE_9_TYPE==N_VECTOR
                  VECTOR,
                #else
                  C_VECTOR,
                #endif
                variables->BASIC_VARIABLE_9_NAME,
                #ifdef BASIC_VARIABLE_9_BRACKETS
                  BASIC_VARIABLE_9_BRACKETS
                #endif
               )
  #endif
  #ifdef BASIC_VARIABLE_10_NAME
    #ifdef BASIC_VARIABLE_10_FOR
      BASIC_VARIABLE_10_FOR
    #endif
      CPU_2_GPU(
                 #if BASIC_VARIABLE_10_TYPE==N_INT
                  INT,
                 #elif BASIC_VARIABLE_10_TYPE==N_INT_64
                  long,
                #elif BASIC_VARIABLE_10_TYPE==N_REAL
                  REAL,
                #elif BASIC_VARIABLE_10_TYPE==N_COMPLEX
                  COMPLEX,
                #elif BASIC_VARIABLE_10_TYPE==N_VECTOR
                  VECTOR,
                #else
                  C_VECTOR,
                #endif
                variables->BASIC_VARIABLE_10_NAME,
                #ifdef BASIC_VARIABLE_10_BRACKETS
                  BASIC_VARIABLE_10_BRACKETS
                #endif
               )
  #endif
  #ifdef BASIC_VARIABLE_11_NAME
    #ifdef BASIC_VARIABLE_11_FOR
      BASIC_VARIABLE_11_FOR
    #endif
      CPU_2_GPU(
                 #if BASIC_VARIABLE_11_TYPE==N_INT
                  INT,
                 #elif BASIC_VARIABLE_11_TYPE==N_INT_64
                  long,
                #elif BASIC_VARIABLE_11_TYPE==N_REAL
                  REAL,
                #elif BASIC_VARIABLE_11_TYPE==N_COMPLEX
                  COMPLEX,
                #elif BASIC_VARIABLE_11_TYPE==N_VECTOR
                  VECTOR,
                #else
                  C_VECTOR,
                #endif
                variables->BASIC_VARIABLE_11_NAME,
                #ifdef BASIC_VARIABLE_11_BRACKETS
                  BASIC_VARIABLE_11_BRACKETS
                #endif
               )
  #endif
  #ifdef BASIC_VARIABLE_12_NAME
    MISSING //Cause a compiler error if more basic variables are used than taken into account here. In that case, simply add another case like the above ones.
  #endif

    //allocate ancillary fields
  #ifdef ANCILLARY_FIELD_0_NAME
    #ifdef ANCILLARY_FIELD_0_FOR
      ANCILLARY_FIELD_0_FOR
    #endif
      OPEN_CL_ALLOCATE(ANCILLARY_FIELD_0_TYPE,ANCILLARY_FIELD_0_NAME,
                       #ifdef ANCILLARY_FIELD_0_BRACKETS
                         ANCILLARY_FIELD_0_BRACKETS
                       #endif
                       ,ANCILLARY_FIELD_0_DIMENSIONS,ANCILLARY_FIELD_0_SIZE)
  #endif
  #ifdef ANCILLARY_FIELD_1_NAME
    #ifdef ANCILLARY_FIELD_1_FOR
      ANCILLARY_FIELD_1_FOR
    #endif
      OPEN_CL_ALLOCATE(ANCILLARY_FIELD_1_TYPE,ANCILLARY_FIELD_1_NAME,
                       #ifdef ANCILLARY_FIELD_1_BRACKETS
                         ANCILLARY_FIELD_1_BRACKETS
                       #endif
                       ,ANCILLARY_FIELD_1_DIMENSIONS,ANCILLARY_FIELD_1_SIZE)
  #endif
  #ifdef ANCILLARY_FIELD_2_NAME
    #ifdef ANCILLARY_FIELD_2_FOR
      ANCILLARY_FIELD_2_FOR
    #endif
      OPEN_CL_ALLOCATE(ANCILLARY_FIELD_2_TYPE,ANCILLARY_FIELD_2_NAME,
                        #ifdef ANCILLARY_FIELD_2_BRACKETS
                         ANCILLARY_FIELD_2_BRACKETS
                       #endif
                       ,ANCILLARY_FIELD_2_DIMENSIONS,ANCILLARY_FIELD_2_SIZE)
  #endif
  #ifdef ANCILLARY_FIELD_3_NAME
    #ifdef ANCILLARY_FIELD_3_FOR
      ANCILLARY_FIELD_3_FOR
    #endif
      OPEN_CL_ALLOCATE(ANCILLARY_FIELD_3_TYPE,ANCILLARY_FIELD_3_NAME,
                       #ifdef ANCILLARY_FIELD_3_BRACKETS
                         ANCILLARY_FIELD_3_BRACKETS
                       #endif
                       ,ANCILLARY_FIELD_3_DIMENSIONS,ANCILLARY_FIELD_3_SIZE)
  #endif
  #ifdef ANCILLARY_FIELD_4_NAME
    #ifdef ANCILLARY_FIELD_4_FOR
      ANCILLARY_FIELD_4_FOR
    #endif
      OPEN_CL_ALLOCATE(ANCILLARY_FIELD_4_TYPE,ANCILLARY_FIELD_4_NAME,
                       #ifdef ANCILLARY_FIELD_4_BRACKETS
                         ANCILLARY_FIELD_4_BRACKETS
                       #endif
                       ,ANCILLARY_FIELD_4_DIMENSIONS,ANCILLARY_FIELD_4_SIZE)
  #endif
  #ifdef ANCILLARY_FIELD_5_NAME
    #ifdef ANCILLARY_FIELD_5_FOR
      ANCILLARY_FIELD_5_FOR
    #endif
      OPEN_CL_ALLOCATE(ANCILLARY_FIELD_5_TYPE,ANCILLARY_FIELD_5_NAME,
                       #ifdef ANCILLARY_FIELD_5_BRACKETS
                         ANCILLARY_FIELD_5_BRACKETS
                       #endif
                       ,ANCILLARY_FIELD_5_DIMENSIONS,ANCILLARY_FIELD_5_SIZE)
  #endif
  #ifdef ANCILLARY_FIELD_6_NAME
    #ifdef ANCILLARY_FIELD_6_FOR
      ANCILLARY_FIELD_6_FOR
    #endif
      OPEN_CL_ALLOCATE(ANCILLARY_FIELD_6_TYPE,ANCILLARY_FIELD_6_NAME,
                       #ifdef ANCILLARY_FIELD_6_BRACKETS
                         ANCILLARY_FIELD_6_BRACKETS
                       #endif
                       ,ANCILLARY_FIELD_6_DIMENSIONS,ANCILLARY_FIELD_6_SIZE)
  #endif
  #ifdef ANCILLARY_FIELD_7_NAME
    #ifdef ANCILLARY_FIELD_7_FOR
      ANCILLARY_FIELD_7_FOR
    #endif
      OPEN_CL_ALLOCATE(ANCILLARY_FIELD_7_TYPE,ANCILLARY_FIELD_7_NAME,
                       #ifdef ANCILLARY_FIELD_7_BRACKETS
                         ANCILLARY_FIELD_7_BRACKETS
                       #endif
                       ,ANCILLARY_FIELD_7_DIMENSIONS,ANCILLARY_FIELD_7_SIZE)
  #endif
  #ifdef ANCILLARY_FIELD_8_NAME
    #ifdef ANCILLARY_FIELD_8_FOR
      ANCILLARY_FIELD_8_FOR
    #endif
      OPEN_CL_ALLOCATE(ANCILLARY_FIELD_8_TYPE,ANCILLARY_FIELD_8_NAME,
                       #ifdef ANCILLARY_FIELD_8_BRACKETS
                         ANCILLARY_FIELD_8_BRACKETS
                       #endif
                       ,ANCILLARY_FIELD_8_DIMENSIONS,ANCILLARY_FIELD_8_SIZE)
  #endif
  #ifdef ANCILLARY_FIELD_9_NAME
    #ifdef ANCILLARY_FIELD_9_FOR
      ANCILLARY_FIELD_9_FOR
    #endif
      OPEN_CL_ALLOCATE(ANCILLARY_FIELD_9_TYPE,ANCILLARY_FIELD_9_NAME,
                       #ifdef ANCILLARY_FIELD_9_BRACKETS
                         ANCILLARY_FIELD_9_BRACKETS
                       #endif
                       ,ANCILLARY_FIELD_9_DIMENSIONS,ANCILLARY_FIELD_9_SIZE)
  #endif
  #ifdef ANCILLARY_FIELD_10_NAME
    MISSING //Cause a compiler error if more ancillary fields are used than taken into account here. In that case, simply add another case like the above ones.
  #endif

    //enable OpenCL access of basic fields
  #ifdef BASIC_VARIABLE_0_NAME
    #ifdef BASIC_VARIABLE_0_FOR
      BASIC_VARIABLE_0_FOR
    #endif
      OPEN_GL_2_OPEN_CL(variables->BASIC_VARIABLE_0_NAME,
                        #ifdef BASIC_VARIABLE_0_BRACKETS
                          BASIC_VARIABLE_0_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_1_NAME
    #ifdef BASIC_VARIABLE_1_FOR
      BASIC_VARIABLE_1_FOR
    #endif
      OPEN_GL_2_OPEN_CL(variables->BASIC_VARIABLE_1_NAME,
                        #ifdef BASIC_VARIABLE_1_BRACKETS
                          BASIC_VARIABLE_1_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_2_NAME
    #ifdef BASIC_VARIABLE_2_FOR
      BASIC_VARIABLE_2_FOR
    #endif
      OPEN_GL_2_OPEN_CL(variables->BASIC_VARIABLE_2_NAME,
                        #ifdef BASIC_VARIABLE_2_BRACKETS
                          BASIC_VARIABLE_2_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_3_NAME
    #ifdef BASIC_VARIABLE_3_FOR
      BASIC_VARIABLE_3_FOR
    #endif
      OPEN_GL_2_OPEN_CL(variables->BASIC_VARIABLE_3_NAME,
                        #ifdef BASIC_VARIABLE_3_BRACKETS
                          BASIC_VARIABLE_3_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_4_NAME
    #ifdef BASIC_VARIABLE_4_FOR
      BASIC_VARIABLE_4_FOR
    #endif
      OPEN_GL_2_OPEN_CL(variables->BASIC_VARIABLE_4_NAME,
                        #ifdef BASIC_VARIABLE_4_BRACKETS
                          BASIC_VARIABLE_4_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_5_NAME
    #ifdef BASIC_VARIABLE_5_FOR
      BASIC_VARIABLE_5_FOR
    #endif
      OPEN_GL_2_OPEN_CL(variables->BASIC_VARIABLE_5_NAME,
                        #ifdef BASIC_VARIABLE_5_BRACKETS
                          BASIC_VARIABLE_5_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_6_NAME
    #ifdef BASIC_VARIABLE_6_FOR
      BASIC_VARIABLE_6_FOR
    #endif
      OPEN_GL_2_OPEN_CL(variables->BASIC_VARIABLE_6_NAME,
                        #ifdef BASIC_VARIABLE_6_BRACKETS
                          BASIC_VARIABLE_6_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_7_NAME
    #ifdef BASIC_VARIABLE_7_FOR
      BASIC_VARIABLE_7_FOR
    #endif
      OPEN_GL_2_OPEN_CL(variables->BASIC_VARIABLE_7_NAME,
                        #ifdef BASIC_VARIABLE_7_BRACKETS
                          BASIC_VARIABLE_7_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_8_NAME
    #ifdef BASIC_VARIABLE_8_FOR
      BASIC_VARIABLE_8_FOR
    #endif
      OPEN_GL_2_OPEN_CL(variables->BASIC_VARIABLE_8_NAME,
                        #ifdef BASIC_VARIABLE_8_BRACKETS
                          BASIC_VARIABLE_8_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_9_NAME
    #ifdef BASIC_VARIABLE_9_FOR
      BASIC_VARIABLE_9_FOR
    #endif
      OPEN_GL_2_OPEN_CL(variables->BASIC_VARIABLE_9_NAME,
                        #ifdef BASIC_VARIABLE_9_BRACKETS
                          BASIC_VARIABLE_9_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_10_NAME
    #ifdef BASIC_VARIABLE_10_FOR
      BASIC_VARIABLE_10_FOR
    #endif
      OPEN_GL_2_OPEN_CL(variables->BASIC_VARIABLE_10_NAME,
                        #ifdef BASIC_VARIABLE_10_BRACKETS
                          BASIC_VARIABLE_10_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_11_NAME
    #ifdef BASIC_VARIABLE_11_FOR
      BASIC_VARIABLE_11_FOR
    #endif
      OPEN_GL_2_OPEN_CL(variables->BASIC_VARIABLE_11_NAME,
                        #ifdef BASIC_VARIABLE_11_BRACKETS
                          BASIC_VARIABLE_11_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_12_NAME
    MISSING //Cause a compiler error if more basic variables are used than taken into account here. In that case, simply add another case like the above ones.
  #endif

    //enable OpenCL access of ancillary fields
  #ifdef ANCILLARY_FIELD_0_NAME
    #ifdef ANCILLARY_FIELD_0_FOR
      ANCILLARY_FIELD_0_FOR
    #endif
      OPEN_GL_2_OPEN_CL(ANCILLARY_FIELD_0_NAME,
                        #ifdef ANCILLARY_FIELD_0_BRACKETS
                          ANCILLARY_FIELD_0_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_1_NAME
    #ifdef ANCILLARY_FIELD_1_FOR
      ANCILLARY_FIELD_1_FOR
    #endif
      OPEN_GL_2_OPEN_CL(ANCILLARY_FIELD_1_NAME,
                        #ifdef ANCILLARY_FIELD_1_BRACKETS
                          ANCILLARY_FIELD_1_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_2_NAME
    #ifdef ANCILLARY_FIELD_2_FOR
      ANCILLARY_FIELD_2_FOR
    #endif
      OPEN_GL_2_OPEN_CL(ANCILLARY_FIELD_2_NAME,
                        #ifdef ANCILLARY_FIELD_2_BRACKETS
                          ANCILLARY_FIELD_2_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_3_NAME
    #ifdef ANCILLARY_FIELD_3_FOR
      ANCILLARY_FIELD_3_FOR
    #endif
      OPEN_GL_2_OPEN_CL(ANCILLARY_FIELD_3_NAME,
                        #ifdef ANCILLARY_FIELD_3_BRACKETS
                          ANCILLARY_FIELD_3_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_4_NAME
    #ifdef ANCILLARY_FIELD_4_FOR
      ANCILLARY_FIELD_4_FOR
    #endif
      OPEN_GL_2_OPEN_CL(ANCILLARY_FIELD_4_NAME,
                        #ifdef ANCILLARY_FIELD_4_BRACKETS
                          ANCILLARY_FIELD_4_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_5_NAME
    #ifdef ANCILLARY_FIELD_5_FOR
      ANCILLARY_FIELD_5_FOR
    #endif
      OPEN_GL_2_OPEN_CL(ANCILLARY_FIELD_5_NAME,
                        #ifdef ANCILLARY_FIELD_5_BRACKETS
                          ANCILLARY_FIELD_5_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_6_NAME
    #ifdef ANCILLARY_FIELD_6_FOR
      ANCILLARY_FIELD_6_FOR
    #endif
      OPEN_GL_2_OPEN_CL(ANCILLARY_FIELD_6_NAME,
                        #ifdef ANCILLARY_FIELD_6_BRACKETS
                          ANCILLARY_FIELD_6_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_7_NAME
    #ifdef ANCILLARY_FIELD_7_FOR
      ANCILLARY_FIELD_7_FOR
    #endif
      OPEN_GL_2_OPEN_CL(ANCILLARY_FIELD_7_NAME,
                        #ifdef ANCILLARY_FIELD_7_BRACKETS
                          ANCILLARY_FIELD_7_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_8_NAME
    #ifdef ANCILLARY_FIELD_8_FOR
      ANCILLARY_FIELD_8_FOR
    #endif
      OPEN_GL_2_OPEN_CL(ANCILLARY_FIELD_8_NAME,
                        #ifdef ANCILLARY_FIELD_8_BRACKETS
                          ANCILLARY_FIELD_8_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_9_NAME
    #ifdef ANCILLARY_FIELD_9_FOR
      ANCILLARY_FIELD_9_FOR
    #endif
      OPEN_GL_2_OPEN_CL(ANCILLARY_FIELD_9_NAME,
                        #ifdef ANCILLARY_FIELD_9_BRACKETS
                          ANCILLARY_FIELD_9_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_10_NAME
    MISSING //Cause a compiler error if more ancillary fields are used than taken into account here. In that case, simply add another case like the above ones.
  #endif

    //create OpenCL kernels
  #ifdef KERNEL_0
    OPEN_CL_CREATE_KERNEL(KERNEL_0,QUOTE_VALUE(KERNEL_0))
  #endif
  #ifdef KERNEL_1
    OPEN_CL_CREATE_KERNEL(KERNEL_1,QUOTE_VALUE(KERNEL_1))
  #endif
  #ifdef KERNEL_2
    OPEN_CL_CREATE_KERNEL(KERNEL_2,QUOTE_VALUE(KERNEL_2))
  #endif
  #ifdef KERNEL_3
    OPEN_CL_CREATE_KERNEL(KERNEL_3,QUOTE_VALUE(KERNEL_3))
  #endif
  #ifdef KERNEL_4
    OPEN_CL_CREATE_KERNEL(KERNEL_4,QUOTE_VALUE(KERNEL_4))
  #endif
  #ifdef KERNEL_5
    OPEN_CL_CREATE_KERNEL(KERNEL_5,QUOTE_VALUE(KERNEL_5))
  #endif
  #ifdef KERNEL_6
    OPEN_CL_CREATE_KERNEL(KERNEL_6,QUOTE_VALUE(KERNEL_6))
  #endif
  #ifdef KERNEL_7
    OPEN_CL_CREATE_KERNEL(KERNEL_7,QUOTE_VALUE(KERNEL_7))
  #endif
  #ifdef KERNEL_8
    OPEN_CL_CREATE_KERNEL(KERNEL_8,QUOTE_VALUE(KERNEL_8))
  #endif
  #ifdef KERNEL_9
    OPEN_CL_CREATE_KERNEL(KERNEL_9,QUOTE_VALUE(KERNEL_9))
  #endif
  #ifdef KERNEL_10
    OPEN_CL_CREATE_KERNEL(KERNEL_10,QUOTE_VALUE(KERNEL_10))
  #endif
  #ifdef KERNEL_11
    OPEN_CL_CREATE_KERNEL(KERNEL_11,QUOTE_VALUE(KERNEL_11))
  #endif
  #ifdef KERNEL_12
    OPEN_CL_CREATE_KERNEL(KERNEL_12,QUOTE_VALUE(KERNEL_12))
  #endif
  #ifdef KERNEL_13
    OPEN_CL_CREATE_KERNEL(KERNEL_13,QUOTE_VALUE(KERNEL_13))
  #endif
  #ifdef KERNEL_14
    OPEN_CL_CREATE_KERNEL(KERNEL_14,QUOTE_VALUE(KERNEL_14))
  #endif
  #ifdef KERNEL_15
    OPEN_CL_CREATE_KERNEL(KERNEL_15,QUOTE_VALUE(KERNEL_15))
  #endif
  #ifdef KERNEL_16
    OPEN_CL_CREATE_KERNEL(KERNEL_16,QUOTE_VALUE(KERNEL_16))
  #endif
  #ifdef KERNEL_17
    OPEN_CL_CREATE_KERNEL(KERNEL_17,QUOTE_VALUE(KERNEL_17))
  #endif
  #ifdef KERNEL_18
    OPEN_CL_CREATE_KERNEL(KERNEL_18,QUOTE_VALUE(KERNEL_18))
  #endif
  #ifdef KERNEL_19
    OPEN_CL_CREATE_KERNEL(KERNEL_19,QUOTE_VALUE(KERNEL_19))
  #endif
  #ifdef KERNEL_20
    OPEN_CL_CREATE_KERNEL(KERNEL_20,QUOTE_VALUE(KERNEL_20))
  #endif
  #ifdef KERNEL_21
    OPEN_CL_CREATE_KERNEL(KERNEL_21,QUOTE_VALUE(KERNEL_21))
  #endif
  #ifdef KERNEL_22
    OPEN_CL_CREATE_KERNEL(KERNEL_22,QUOTE_VALUE(KERNEL_22))
  #endif
  #ifdef KERNEL_23
    MISSING //Cause a compiler error if more kernels are used than taken into account here. In that case, simply add another case like the above ones.
  #endif

    //initial constraints
  initialConstraints();

    //initial computations
  initialComputations();

    //initial direct computations
  directComputations(variables,false);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //finish basic variables
void finishVariables()
{
    //destroy OpenCL kernels
  #ifdef KERNEL_23
    MISSING //Cause a compiler error if more kernels are used than taken into account here. In that case, simply add another case like the below ones.
  #endif
  #ifdef KERNEL_22
    OPEN_CL_DESTROY_KERNEL(KERNEL_22)
  #endif
  #ifdef KERNEL_21
    OPEN_CL_DESTROY_KERNEL(KERNEL_21)
  #endif
  #ifdef KERNEL_20
    OPEN_CL_DESTROY_KERNEL(KERNEL_20)
  #endif
  #ifdef KERNEL_19
    OPEN_CL_DESTROY_KERNEL(KERNEL_19)
  #endif
  #ifdef KERNEL_18
    OPEN_CL_DESTROY_KERNEL(KERNEL_18)
  #endif
  #ifdef KERNEL_17
    OPEN_CL_DESTROY_KERNEL(KERNEL_17)
  #endif
  #ifdef KERNEL_16
    OPEN_CL_DESTROY_KERNEL(KERNEL_16)
  #endif
  #ifdef KERNEL_15
    OPEN_CL_DESTROY_KERNEL(KERNEL_15)
  #endif
  #ifdef KERNEL_14
    OPEN_CL_DESTROY_KERNEL(KERNEL_14)
  #endif
  #ifdef KERNEL_13
    OPEN_CL_DESTROY_KERNEL(KERNEL_13)
  #endif
  #ifdef KERNEL_12
    OPEN_CL_DESTROY_KERNEL(KERNEL_12)
  #endif
  #ifdef KERNEL_11
    OPEN_CL_DESTROY_KERNEL(KERNEL_11)
  #endif
  #ifdef KERNEL_10
    OPEN_CL_DESTROY_KERNEL(KERNEL_10)
  #endif
  #ifdef KERNEL_9
    OPEN_CL_DESTROY_KERNEL(KERNEL_9)
  #endif
  #ifdef KERNEL_8
    OPEN_CL_DESTROY_KERNEL(KERNEL_8)
  #endif
  #ifdef KERNEL_7
    OPEN_CL_DESTROY_KERNEL(KERNEL_7)
  #endif
  #ifdef KERNEL_6
    OPEN_CL_DESTROY_KERNEL(KERNEL_6)
  #endif
  #ifdef KERNEL_5
    OPEN_CL_DESTROY_KERNEL(KERNEL_5)
  #endif
  #ifdef KERNEL_4
    OPEN_CL_DESTROY_KERNEL(KERNEL_4)
  #endif
  #ifdef KERNEL_3
    OPEN_CL_DESTROY_KERNEL(KERNEL_3)
  #endif
  #ifdef KERNEL_2
    OPEN_CL_DESTROY_KERNEL(KERNEL_2)
  #endif
  #ifdef KERNEL_1
    OPEN_CL_DESTROY_KERNEL(KERNEL_1)
  #endif
  #ifdef KERNEL_0
    OPEN_CL_DESTROY_KERNEL(KERNEL_0)
  #endif

    //disable OpenCL access of ancillary fields
  #ifdef ANCILLARY_FIELD_10_NAME
    MISSING //Cause a compiler error if more ancillary fields are used than taken into account here. In that case, simply add another case like the below ones.
  #endif
  #ifdef ANCILLARY_FIELD_9_NAME
    #ifdef ANCILLARY_FIELD_9_FOR
      ANCILLARY_FIELD_9_FOR
    #endif
      OPEN_CL_2_OPEN_GL(ANCILLARY_FIELD_9_NAME,
                        #ifdef ANCILLARY_FIELD_9_BRACKETS
                          ANCILLARY_FIELD_9_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_8_NAME
    #ifdef ANCILLARY_FIELD_8_FOR
      ANCILLARY_FIELD_8_FOR
    #endif
      OPEN_CL_2_OPEN_GL(ANCILLARY_FIELD_8_NAME,
                        #ifdef ANCILLARY_FIELD_8_BRACKETS
                          ANCILLARY_FIELD_8_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_7_NAME
    #ifdef ANCILLARY_FIELD_7_FOR
      ANCILLARY_FIELD_7_FOR
    #endif
      OPEN_CL_2_OPEN_GL(ANCILLARY_FIELD_7_NAME,
                        #ifdef ANCILLARY_FIELD_7_BRACKETS
                          ANCILLARY_FIELD_7_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_6_NAME
    #ifdef ANCILLARY_FIELD_6_FOR
      ANCILLARY_FIELD_6_FOR
    #endif
      OPEN_CL_2_OPEN_GL(ANCILLARY_FIELD_6_NAME,
                        #ifdef ANCILLARY_FIELD_6_BRACKETS
                          ANCILLARY_FIELD_6_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_5_NAME
    #ifdef ANCILLARY_FIELD_5_FOR
      ANCILLARY_FIELD_5_FOR
    #endif
      OPEN_CL_2_OPEN_GL(ANCILLARY_FIELD_5_NAME,
                        #ifdef ANCILLARY_FIELD_5_BRACKETS
                          ANCILLARY_FIELD_5_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_4_NAME
    #ifdef ANCILLARY_FIELD_4_FOR
      ANCILLARY_FIELD_4_FOR
    #endif
      OPEN_CL_2_OPEN_GL(ANCILLARY_FIELD_4_NAME,
                        #ifdef ANCILLARY_FIELD_4_BRACKETS
                          ANCILLARY_FIELD_4_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_3_NAME
    #ifdef ANCILLARY_FIELD_3_FOR
      ANCILLARY_FIELD_3_FOR
    #endif
      OPEN_CL_2_OPEN_GL(ANCILLARY_FIELD_3_NAME,
                        #ifdef ANCILLARY_FIELD_3_BRACKETS
                          ANCILLARY_FIELD_3_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_2_NAME
    #ifdef ANCILLARY_FIELD_2_FOR
      ANCILLARY_FIELD_2_FOR
    #endif
      OPEN_CL_2_OPEN_GL(ANCILLARY_FIELD_2_NAME,
                        #ifdef ANCILLARY_FIELD_2_BRACKETS
                          ANCILLARY_FIELD_2_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_1_NAME
    #ifdef ANCILLARY_FIELD_1_FOR
      ANCILLARY_FIELD_1_FOR
    #endif
      OPEN_CL_2_OPEN_GL(ANCILLARY_FIELD_1_NAME,
                        #ifdef ANCILLARY_FIELD_1_BRACKETS
                          ANCILLARY_FIELD_1_BRACKETS
                        #endif
                       )
  #endif
  #ifdef ANCILLARY_FIELD_0_NAME
    #ifdef ANCILLARY_FIELD_0_FOR
      ANCILLARY_FIELD_0_FOR
    #endif
      OPEN_CL_2_OPEN_GL(ANCILLARY_FIELD_0_NAME,
                        #ifdef ANCILLARY_FIELD_0_BRACKETS
                          ANCILLARY_FIELD_0_BRACKETS
                        #endif
                       )
  #endif

    //disable OpenCL access of basic fields
  #ifdef BASIC_VARIABLE_12_NAME
    MISSING //Cause a compiler error if more basic variables are used than taken into account here. In that case, simply add another case like the below ones.
  #endif
  #ifdef BASIC_VARIABLE_11_NAME
    #ifdef BASIC_VARIABLE_11_FOR
      BASIC_VARIABLE_11_FOR
    #endif
      OPEN_CL_2_OPEN_GL(variables->BASIC_VARIABLE_11_NAME,
                        #ifdef BASIC_VARIABLE_11_BRACKETS
                          BASIC_VARIABLE_11_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_10_NAME
    #ifdef BASIC_VARIABLE_10_FOR
      BASIC_VARIABLE_10_FOR
    #endif
      OPEN_CL_2_OPEN_GL(variables->BASIC_VARIABLE_10_NAME,
                        #ifdef BASIC_VARIABLE_10_BRACKETS
                          BASIC_VARIABLE_10_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_9_NAME
    #ifdef BASIC_VARIABLE_9_FOR
      BASIC_VARIABLE_9_FOR
    #endif
      OPEN_CL_2_OPEN_GL(variables->BASIC_VARIABLE_9_NAME,
                        #ifdef BASIC_VARIABLE_9_BRACKETS
                          BASIC_VARIABLE_9_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_8_NAME
    #ifdef BASIC_VARIABLE_8_FOR
      BASIC_VARIABLE_8_FOR
    #endif
      OPEN_CL_2_OPEN_GL(variables->BASIC_VARIABLE_8_NAME,
                        #ifdef BASIC_VARIABLE_8_BRACKETS
                          BASIC_VARIABLE_8_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_7_NAME
    #ifdef BASIC_VARIABLE_7_FOR
      BASIC_VARIABLE_7_FOR
    #endif
      OPEN_CL_2_OPEN_GL(variables->BASIC_VARIABLE_7_NAME,
                        #ifdef BASIC_VARIABLE_7_BRACKETS
                          BASIC_VARIABLE_7_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_6_NAME
    #ifdef BASIC_VARIABLE_6_FOR
      BASIC_VARIABLE_6_FOR
    #endif
      OPEN_CL_2_OPEN_GL(variables->BASIC_VARIABLE_6_NAME,
                        #ifdef BASIC_VARIABLE_6_BRACKETS
                          BASIC_VARIABLE_6_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_5_NAME
    #ifdef BASIC_VARIABLE_5_FOR
      BASIC_VARIABLE_5_FOR
    #endif
      OPEN_CL_2_OPEN_GL(variables->BASIC_VARIABLE_5_NAME,
                        #ifdef BASIC_VARIABLE_5_BRACKETS
                          BASIC_VARIABLE_5_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_4_NAME
    #ifdef BASIC_VARIABLE_4_FOR
      BASIC_VARIABLE_4_FOR
    #endif
      OPEN_CL_2_OPEN_GL(variables->BASIC_VARIABLE_4_NAME,
                        #ifdef BASIC_VARIABLE_4_BRACKETS
                          BASIC_VARIABLE_4_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_3_NAME
    #ifdef BASIC_VARIABLE_3_FOR
      BASIC_VARIABLE_3_FOR
    #endif
      OPEN_CL_2_OPEN_GL(variables->BASIC_VARIABLE_3_NAME,
                        #ifdef BASIC_VARIABLE_3_BRACKETS
                          BASIC_VARIABLE_3_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_2_NAME
    #ifdef BASIC_VARIABLE_2_FOR
      BASIC_VARIABLE_2_FOR
    #endif
      OPEN_CL_2_OPEN_GL(variables->BASIC_VARIABLE_2_NAME,
                        #ifdef BASIC_VARIABLE_2_BRACKETS
                          BASIC_VARIABLE_2_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_1_NAME
    #ifdef BASIC_VARIABLE_1_FOR
      BASIC_VARIABLE_1_FOR
    #endif
      OPEN_CL_2_OPEN_GL(variables->BASIC_VARIABLE_1_NAME,
                        #ifdef BASIC_VARIABLE_1_BRACKETS
                          BASIC_VARIABLE_1_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_0_NAME
    #ifdef BASIC_VARIABLE_0_FOR
      BASIC_VARIABLE_0_FOR
    #endif
      OPEN_CL_2_OPEN_GL(variables->BASIC_VARIABLE_0_NAME,
                        #ifdef BASIC_VARIABLE_0_BRACKETS
                          BASIC_VARIABLE_0_BRACKETS
                        #endif
                       )
  #endif

    //deallocate ancillary fields
  #ifdef ANCILLARY_FIELD_10_NAME
    MISSING //Cause a compiler error if more ancillary fields are used than taken into account here. In that case, simply add another case like the below ones.
  #endif
  #ifdef ANCILLARY_FIELD_9_NAME
    #ifdef ANCILLARY_FIELD_9_FOR
      ANCILLARY_FIELD_9_FOR
    #endif
      OPEN_CL_DEALLOCATE(ANCILLARY_FIELD_9_NAME,
                         #ifdef ANCILLARY_FIELD_9_BRACKETS
                           ANCILLARY_FIELD_9_BRACKETS
                         #endif
                        )
  #endif
  #ifdef ANCILLARY_FIELD_8_NAME
    #ifdef ANCILLARY_FIELD_8_FOR
      ANCILLARY_FIELD_8_FOR
    #endif
      OPEN_CL_DEALLOCATE(ANCILLARY_FIELD_8_NAME,
                         #ifdef ANCILLARY_FIELD_8_BRACKETS
                           ANCILLARY_FIELD_8_BRACKETS
                         #endif
                        )
  #endif
  #ifdef ANCILLARY_FIELD_7_NAME
    #ifdef ANCILLARY_FIELD_7_FOR
      ANCILLARY_FIELD_7_FOR
    #endif
      OPEN_CL_DEALLOCATE(ANCILLARY_FIELD_7_NAME,
                         #ifdef ANCILLARY_FIELD_7_BRACKETS
                           ANCILLARY_FIELD_7_BRACKETS
                         #endif
                        )
  #endif
  #ifdef ANCILLARY_FIELD_6_NAME
    #ifdef ANCILLARY_FIELD_6_FOR
      ANCILLARY_FIELD_6_FOR
    #endif
      OPEN_CL_DEALLOCATE(ANCILLARY_FIELD_6_NAME,
                         #ifdef ANCILLARY_FIELD_6_BRACKETS
                           ANCILLARY_FIELD_6_BRACKETS
                         #endif
                        )
  #endif
  #ifdef ANCILLARY_FIELD_5_NAME
    #ifdef ANCILLARY_FIELD_5_FOR
      ANCILLARY_FIELD_5_FOR
    #endif
      OPEN_CL_DEALLOCATE(ANCILLARY_FIELD_5_NAME,
                         #ifdef ANCILLARY_FIELD_5_BRACKETS
                           ANCILLARY_FIELD_5_BRACKETS
                         #endif
                        )
  #endif
  #ifdef ANCILLARY_FIELD_4_NAME
    #ifdef ANCILLARY_FIELD_4_FOR
      ANCILLARY_FIELD_4_FOR
    #endif
      OPEN_CL_DEALLOCATE(ANCILLARY_FIELD_4_NAME,
                         #ifdef ANCILLARY_FIELD_4_BRACKETS
                           ANCILLARY_FIELD_4_BRACKETS
                         #endif
                        )
  #endif
  #ifdef ANCILLARY_FIELD_3_NAME
    #ifdef ANCILLARY_FIELD_3_FOR
      ANCILLARY_FIELD_3_FOR
    #endif
      OPEN_CL_DEALLOCATE(ANCILLARY_FIELD_3_NAME,
                         #ifdef ANCILLARY_FIELD_3_BRACKETS
                           ANCILLARY_FIELD_3_BRACKETS
                         #endif
                        )
  #endif
  #ifdef ANCILLARY_FIELD_2_NAME
    #ifdef ANCILLARY_FIELD_2_FOR
      ANCILLARY_FIELD_2_FOR
    #endif
      OPEN_CL_DEALLOCATE(ANCILLARY_FIELD_2_NAME,
                         #ifdef ANCILLARY_FIELD_2_BRACKETS
                           ANCILLARY_FIELD_2_BRACKETS
                         #endif
                        )
  #endif
  #ifdef ANCILLARY_FIELD_1_NAME
    #ifdef ANCILLARY_FIELD_1_FOR
      ANCILLARY_FIELD_1_FOR
    #endif
      OPEN_CL_DEALLOCATE(ANCILLARY_FIELD_1_NAME,
                         #ifdef ANCILLARY_FIELD_1_BRACKETS
                           ANCILLARY_FIELD_1_BRACKETS
                         #endif
                        )
  #endif
  #ifdef ANCILLARY_FIELD_0_NAME
    #ifdef ANCILLARY_FIELD_0_FOR
      ANCILLARY_FIELD_0_FOR
    #endif
      OPEN_CL_DEALLOCATE(ANCILLARY_FIELD_0_NAME,
                         #ifdef ANCILLARY_FIELD_0_BRACKETS
                           ANCILLARY_FIELD_0_BRACKETS
                         #endif
                        )
  #endif
}

//#####################################################################################################################################################################################################

  //basic physical variables constructor
tVariables::tVariables()
{
    //create basic physical variables
  #ifdef BASIC_VARIABLE_0_NAME
    #ifdef BASIC_VARIABLE_0_FOR
      BASIC_VARIABLE_0_FOR
    #endif
      OPEN_CL_ALLOCATE(
                       #if BASIC_VARIABLE_0_TYPE==N_INT
                         INT,
                       #elif BASIC_VARIABLE_0_TYPE==N_INT_64
                         long,
                       #elif BASIC_VARIABLE_0_TYPE==N_REAL
                         REAL,
                       #elif BASIC_VARIABLE_0_TYPE==N_COMPLEX
                         COMPLEX,
                       #elif BASIC_VARIABLE_0_TYPE==N_VECTOR
                         VECTOR,
                       #else
                         C_VECTOR,
                       #endif
                       BASIC_VARIABLE_0_NAME,
                       #ifdef BASIC_VARIABLE_0_BRACKETS
                         BASIC_VARIABLE_0_BRACKETS
                       #endif
                       ,BASIC_VARIABLE_0_DIMENSIONS ,BASIC_VARIABLE_0_SIZE)
  #endif
  #ifdef BASIC_VARIABLE_1_NAME
    #ifdef BASIC_VARIABLE_1_FOR
      BASIC_VARIABLE_1_FOR
    #endif
      OPEN_CL_ALLOCATE(
                       #if BASIC_VARIABLE_1_TYPE==N_INT
                         INT,
                       #elif BASIC_VARIABLE_1_TYPE==N_INT_64
                         long,
                       #elif BASIC_VARIABLE_1_TYPE==N_REAL
                         REAL,
                       #elif BASIC_VARIABLE_1_TYPE==N_COMPLEX
                         COMPLEX,
                       #elif BASIC_VARIABLE_1_TYPE==N_VECTOR
                         VECTOR,
                       #else
                         C_VECTOR,
                       #endif
                       BASIC_VARIABLE_1_NAME,
                       #ifdef BASIC_VARIABLE_1_BRACKETS
                         BASIC_VARIABLE_1_BRACKETS
                       #endif
                       ,BASIC_VARIABLE_1_DIMENSIONS ,BASIC_VARIABLE_1_SIZE)
  #endif
  #ifdef BASIC_VARIABLE_2_NAME
    #ifdef BASIC_VARIABLE_2_FOR
      BASIC_VARIABLE_2_FOR
    #endif
      OPEN_CL_ALLOCATE(
                       #if BASIC_VARIABLE_2_TYPE==N_INT
                         INT,
                       #elif BASIC_VARIABLE_2_TYPE==N_INT_64
                         long,
                       #elif BASIC_VARIABLE_2_TYPE==N_REAL
                         REAL,
                       #elif BASIC_VARIABLE_2_TYPE==N_COMPLEX
                         COMPLEX,
                       #elif BASIC_VARIABLE_2_TYPE==N_VECTOR
                         VECTOR,
                       #else
                         C_VECTOR,
                       #endif
                       BASIC_VARIABLE_2_NAME,
                       #ifdef BASIC_VARIABLE_2_BRACKETS
                         BASIC_VARIABLE_2_BRACKETS
                       #endif
                       ,BASIC_VARIABLE_2_DIMENSIONS ,BASIC_VARIABLE_2_SIZE)
  #endif
  #ifdef BASIC_VARIABLE_3_NAME
    #ifdef BASIC_VARIABLE_3_FOR
      BASIC_VARIABLE_3_FOR
    #endif
      OPEN_CL_ALLOCATE(
                       #if BASIC_VARIABLE_3_TYPE==N_INT
                         INT,
                       #elif BASIC_VARIABLE_3_TYPE==N_INT_64
                         long,
                       #elif BASIC_VARIABLE_3_TYPE==N_REAL
                         REAL,
                       #elif BASIC_VARIABLE_3_TYPE==N_COMPLEX
                         COMPLEX,
                       #elif BASIC_VARIABLE_3_TYPE==N_VECTOR
                         VECTOR,
                       #else
                         C_VECTOR,
                       #endif
                       BASIC_VARIABLE_3_NAME,
                       #ifdef BASIC_VARIABLE_3_BRACKETS
                         BASIC_VARIABLE_3_BRACKETS
                       #endif
                       ,BASIC_VARIABLE_3_DIMENSIONS ,BASIC_VARIABLE_3_SIZE)
  #endif
  #ifdef BASIC_VARIABLE_4_NAME
    #ifdef BASIC_VARIABLE_4_FOR
      BASIC_VARIABLE_4_FOR
    #endif
      OPEN_CL_ALLOCATE(
                       #if BASIC_VARIABLE_4_TYPE==N_INT
                         INT,
                       #elif BASIC_VARIABLE_4_TYPE==N_INT_64
                         long,
                       #elif BASIC_VARIABLE_4_TYPE==N_REAL
                         REAL,
                       #elif BASIC_VARIABLE_4_TYPE==N_COMPLEX
                         COMPLEX,
                       #elif BASIC_VARIABLE_4_TYPE==N_VECTOR
                         VECTOR,
                       #else
                         C_VECTOR,
                       #endif
                       BASIC_VARIABLE_4_NAME,
                       #ifdef BASIC_VARIABLE_4_BRACKETS
                         BASIC_VARIABLE_4_BRACKETS
                       #endif
                       ,BASIC_VARIABLE_4_DIMENSIONS ,BASIC_VARIABLE_4_SIZE)
  #endif
  #ifdef BASIC_VARIABLE_5_NAME
    #ifdef BASIC_VARIABLE_5_FOR
      BASIC_VARIABLE_5_FOR
    #endif
      OPEN_CL_ALLOCATE(
                       #if BASIC_VARIABLE_5_TYPE==N_INT
                         INT,
                       #elif BASIC_VARIABLE_5_TYPE==N_INT_64
                         long,
                       #elif BASIC_VARIABLE_5_TYPE==N_REAL
                         REAL,
                       #elif BASIC_VARIABLE_5_TYPE==N_COMPLEX
                         COMPLEX,
                       #elif BASIC_VARIABLE_5_TYPE==N_VECTOR
                         VECTOR,
                       #else
                         C_VECTOR,
                       #endif
                       BASIC_VARIABLE_5_NAME,
                       #ifdef BASIC_VARIABLE_5_BRACKETS
                         BASIC_VARIABLE_5_BRACKETS
                       #endif
                       ,BASIC_VARIABLE_5_DIMENSIONS ,BASIC_VARIABLE_5_SIZE)
  #endif
  #ifdef BASIC_VARIABLE_6_NAME
    #ifdef BASIC_VARIABLE_6_FOR
      BASIC_VARIABLE_6_FOR
    #endif
      OPEN_CL_ALLOCATE(
                       #if BASIC_VARIABLE_6_TYPE==N_INT
                         INT,
                       #elif BASIC_VARIABLE_6_TYPE==N_INT_64
                         long,
                       #elif BASIC_VARIABLE_6_TYPE==N_REAL
                         REAL,
                       #elif BASIC_VARIABLE_6_TYPE==N_COMPLEX
                         COMPLEX,
                       #elif BASIC_VARIABLE_6_TYPE==N_VECTOR
                         VECTOR,
                       #else
                         C_VECTOR,
                       #endif
                       BASIC_VARIABLE_6_NAME,
                       #ifdef BASIC_VARIABLE_6_BRACKETS
                         BASIC_VARIABLE_6_BRACKETS
                       #endif
                       ,BASIC_VARIABLE_6_DIMENSIONS ,BASIC_VARIABLE_6_SIZE)
  #endif
  #ifdef BASIC_VARIABLE_7_NAME
    #ifdef BASIC_VARIABLE_7_FOR
      BASIC_VARIABLE_7_FOR
    #endif
      OPEN_CL_ALLOCATE(
                       #if BASIC_VARIABLE_7_TYPE==N_INT
                         INT,
                       #elif BASIC_VARIABLE_7_TYPE==N_INT_64
                         long,
                       #elif BASIC_VARIABLE_7_TYPE==N_REAL
                         REAL,
                       #elif BASIC_VARIABLE_7_TYPE==N_COMPLEX
                         COMPLEX,
                       #elif BASIC_VARIABLE_7_TYPE==N_VECTOR
                         VECTOR,
                       #else
                         C_VECTOR,
                       #endif
                       BASIC_VARIABLE_7_NAME,
                       #ifdef BASIC_VARIABLE_7_BRACKETS
                         BASIC_VARIABLE_7_BRACKETS
                       #endif
                       ,BASIC_VARIABLE_7_DIMENSIONS ,BASIC_VARIABLE_7_SIZE)
  #endif
  #ifdef BASIC_VARIABLE_8_NAME
    #ifdef BASIC_VARIABLE_8_FOR
      BASIC_VARIABLE_8_FOR
    #endif
      OPEN_CL_ALLOCATE(
                       #if BASIC_VARIABLE_8_TYPE==N_INT
                         INT,
                       #elif BASIC_VARIABLE_8_TYPE==N_INT_64
                         long,
                       #elif BASIC_VARIABLE_8_TYPE==N_REAL
                         REAL,
                       #elif BASIC_VARIABLE_8_TYPE==N_COMPLEX
                         COMPLEX,
                       #elif BASIC_VARIABLE_8_TYPE==N_VECTOR
                         VECTOR,
                       #else
                         C_VECTOR,
                       #endif
                       BASIC_VARIABLE_8_NAME,
                       #ifdef BASIC_VARIABLE_8_BRACKETS
                         BASIC_VARIABLE_8_BRACKETS
                       #endif
                       ,BASIC_VARIABLE_8_DIMENSIONS ,BASIC_VARIABLE_8_SIZE)
  #endif
  #ifdef BASIC_VARIABLE_9_NAME
    #ifdef BASIC_VARIABLE_9_FOR
      BASIC_VARIABLE_9_FOR
    #endif
      OPEN_CL_ALLOCATE(
                       #if BASIC_VARIABLE_9_TYPE==N_INT
                         INT,
                       #elif BASIC_VARIABLE_9_TYPE==N_INT_64
                         long,
                       #elif BASIC_VARIABLE_9_TYPE==N_REAL
                         REAL,
                       #elif BASIC_VARIABLE_9_TYPE==N_COMPLEX
                         COMPLEX,
                       #elif BASIC_VARIABLE_9_TYPE==N_VECTOR
                         VECTOR,
                       #else
                         C_VECTOR,
                       #endif
                       BASIC_VARIABLE_9_NAME,
                       #ifdef BASIC_VARIABLE_9_BRACKETS
                         BASIC_VARIABLE_9_BRACKETS
                       #endif
                       ,BASIC_VARIABLE_9_DIMENSIONS ,BASIC_VARIABLE_9_SIZE)
  #endif
  #ifdef BASIC_VARIABLE_10_NAME
    #ifdef BASIC_VARIABLE_10_FOR
      BASIC_VARIABLE_10_FOR
    #endif
      OPEN_CL_ALLOCATE(
                       #if BASIC_VARIABLE_10_TYPE==N_INT
                         INT,
                       #elif BASIC_VARIABLE_10_TYPE==N_INT_64
                         long,
                       #elif BASIC_VARIABLE_10_TYPE==N_REAL
                         REAL,
                       #elif BASIC_VARIABLE_10_TYPE==N_COMPLEX
                         COMPLEX,
                       #elif BASIC_VARIABLE_10_TYPE==N_VECTOR
                         VECTOR,
                       #else
                         C_VECTOR,
                       #endif
                       BASIC_VARIABLE_10_NAME,
                       #ifdef BASIC_VARIABLE_10_BRACKETS
                         BASIC_VARIABLE_10_BRACKETS
                       #endif
                       ,BASIC_VARIABLE_10_DIMENSIONS,BASIC_VARIABLE_10_SIZE)
  #endif
  #ifdef BASIC_VARIABLE_11_NAME
    #ifdef BASIC_VARIABLE_11_FOR
      BASIC_VARIABLE_11_FOR
    #endif
      OPEN_CL_ALLOCATE(
                       #if BASIC_VARIABLE_11_TYPE==N_INT
                         INT,
                       #elif BASIC_VARIABLE_11_TYPE==N_INT_64
                         long,
                       #elif BASIC_VARIABLE_11_TYPE==N_REAL
                         REAL,
                       #elif BASIC_VARIABLE_11_TYPE==N_COMPLEX
                         COMPLEX,
                       #elif BASIC_VARIABLE_11_TYPE==N_VECTOR
                         VECTOR,
                       #else
                         C_VECTOR,
                       #endif
                       BASIC_VARIABLE_11_NAME,
                       #ifdef BASIC_VARIABLE_11_BRACKETS
                         BASIC_VARIABLE_11_BRACKETS
                       #endif
                       ,BASIC_VARIABLE_11_DIMENSIONS,BASIC_VARIABLE_11_SIZE)
  #endif
  #ifdef BASIC_VARIABLE_12_NAME
    MISSING //Cause a compiler error if more basic variables are used than taken into account here. In that case, simply add another case like the above ones.
  #endif
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //basic physical variables destructor
tVariables::~tVariables()
{
    //destroy basic physical variables
  #ifdef BASIC_VARIABLE_12_NAME
    MISSING //Cause a compiler error if more basic variables are used than taken into account here. In that case, simply add another case like the below ones.
  #endif
  #ifdef BASIC_VARIABLE_11_NAME
    #ifdef BASIC_VARIABLE_11_FOR
      BASIC_VARIABLE_11_FOR
    #endif
      OPEN_CL_DEALLOCATE(BASIC_VARIABLE_11_NAME,
                         #ifdef BASIC_VARIABLE_11_BRACKETS
                           BASIC_VARIABLE_11_BRACKETS
                         #endif
                        )
  #endif
  #ifdef BASIC_VARIABLE_10_NAME
    #ifdef BASIC_VARIABLE_10_FOR
      BASIC_VARIABLE_10_FOR
    #endif
      OPEN_CL_DEALLOCATE(BASIC_VARIABLE_10_NAME,
                         #ifdef BASIC_VARIABLE_10_BRACKETS
                           BASIC_VARIABLE_10_BRACKETS
                         #endif
                        )
  #endif
  #ifdef BASIC_VARIABLE_9_NAME
    #ifdef BASIC_VARIABLE_9_FOR
      BASIC_VARIABLE_9_FOR
    #endif
      OPEN_CL_DEALLOCATE(BASIC_VARIABLE_9_NAME,
                         #ifdef BASIC_VARIABLE_9_BRACKETS
                           BASIC_VARIABLE_9_BRACKETS
                         #endif
                        )
  #endif
  #ifdef BASIC_VARIABLE_8_NAME
    #ifdef BASIC_VARIABLE_8_FOR
      BASIC_VARIABLE_8_FOR
    #endif
      OPEN_CL_DEALLOCATE(BASIC_VARIABLE_8_NAME,
                         #ifdef BASIC_VARIABLE_8_BRACKETS
                           BASIC_VARIABLE_8_BRACKETS
                         #endif
                        )
  #endif
  #ifdef BASIC_VARIABLE_7_NAME
    #ifdef BASIC_VARIABLE_7_FOR
      BASIC_VARIABLE_7_FOR
    #endif
      OPEN_CL_DEALLOCATE(BASIC_VARIABLE_7_NAME,
                         #ifdef BASIC_VARIABLE_7_BRACKETS
                           BASIC_VARIABLE_7_BRACKETS
                         #endif
                        )
  #endif
  #ifdef BASIC_VARIABLE_6_NAME
    #ifdef BASIC_VARIABLE_6_FOR
      BASIC_VARIABLE_6_FOR
    #endif
      OPEN_CL_DEALLOCATE(BASIC_VARIABLE_6_NAME,
                         #ifdef BASIC_VARIABLE_6_BRACKETS
                           BASIC_VARIABLE_6_BRACKETS
                         #endif
                        )
  #endif
  #ifdef BASIC_VARIABLE_5_NAME
    #ifdef BASIC_VARIABLE_5_FOR
      BASIC_VARIABLE_5_FOR
    #endif
      OPEN_CL_DEALLOCATE(BASIC_VARIABLE_5_NAME,
                         #ifdef BASIC_VARIABLE_5_BRACKETS
                           BASIC_VARIABLE_5_BRACKETS
                         #endif
                        )
  #endif
  #ifdef BASIC_VARIABLE_4_NAME
    #ifdef BASIC_VARIABLE_4_FOR
      BASIC_VARIABLE_4_FOR
    #endif
      OPEN_CL_DEALLOCATE(BASIC_VARIABLE_4_NAME,
                         #ifdef BASIC_VARIABLE_4_BRACKETS
                           BASIC_VARIABLE_4_BRACKETS
                         #endif
                        )
  #endif
  #ifdef BASIC_VARIABLE_3_NAME
    #ifdef BASIC_VARIABLE_3_FOR
      BASIC_VARIABLE_3_FOR
    #endif
      OPEN_CL_DEALLOCATE(BASIC_VARIABLE_3_NAME,
                         #ifdef BASIC_VARIABLE_3_BRACKETS
                           BASIC_VARIABLE_3_BRACKETS
                         #endif
                        )
  #endif
  #ifdef BASIC_VARIABLE_2_NAME
    #ifdef BASIC_VARIABLE_2_FOR
      BASIC_VARIABLE_2_FOR
    #endif
      OPEN_CL_DEALLOCATE(BASIC_VARIABLE_2_NAME,
                         #ifdef BASIC_VARIABLE_2_BRACKETS
                           BASIC_VARIABLE_2_BRACKETS
                         #endif
                        )
  #endif
  #ifdef BASIC_VARIABLE_1_NAME
    #ifdef BASIC_VARIABLE_1_FOR
      BASIC_VARIABLE_1_FOR
    #endif
      OPEN_CL_DEALLOCATE(BASIC_VARIABLE_1_NAME,
                         #ifdef BASIC_VARIABLE_1_BRACKETS
                           BASIC_VARIABLE_1_BRACKETS
                         #endif
                        )
  #endif
  #ifdef BASIC_VARIABLE_0_NAME
    #ifdef BASIC_VARIABLE_0_FOR
      BASIC_VARIABLE_0_FOR
    #endif
      OPEN_CL_DEALLOCATE(BASIC_VARIABLE_0_NAME,
                         #ifdef BASIC_VARIABLE_0_BRACKETS
                           BASIC_VARIABLE_0_BRACKETS
                         #endif
                        )
  #endif
}

//#####################################################################################################################################################################################################

  //*this=*rHS
void tVariables::operator=(const tVariables &rHS)
{
   #ifdef BASIC_VARIABLE_0_NAME
    #ifdef BASIC_VARIABLE_0_FOR
      BASIC_VARIABLE_0_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_0_TYPE==N_INT
                          setInt,
                        #elif BASIC_VARIABLE_0_TYPE==N_INT_64
                          setInt64,
                        #elif BASIC_VARIABLE_0_TYPE==N_REAL
                          setReal,
                        #elif BASIC_VARIABLE_0_TYPE==N_COMPLEX
                          setComplex,
                        #elif BASIC_VARIABLE_0_TYPE==N_VECTOR
                          setVector,
                        #else
                          setCVector,
                        #endif
                        BASIC_VARIABLE_0_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_0_BRACKETS
                          BASIC_VARIABLE_0_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_0_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_0_BRACKETS
                          BASIC_VARIABLE_0_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_1_NAME
    #ifdef BASIC_VARIABLE_1_FOR
      BASIC_VARIABLE_1_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_1_TYPE==N_INT
                          setInt,
                        #elif BASIC_VARIABLE_1_TYPE==N_INT_64
                          setInt64,
                        #elif BASIC_VARIABLE_1_TYPE==N_REAL
                          setReal,
                        #elif BASIC_VARIABLE_1_TYPE==N_COMPLEX
                          setComplex,
                        #elif BASIC_VARIABLE_1_TYPE==N_VECTOR
                          setVector,
                        #else
                          setCVector,
                        #endif
                        BASIC_VARIABLE_1_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_1_BRACKETS
                          BASIC_VARIABLE_1_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_1_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_1_BRACKETS
                          BASIC_VARIABLE_1_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_2_NAME
    #ifdef BASIC_VARIABLE_2_FOR
      BASIC_VARIABLE_2_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_2_TYPE==N_INT
                          setInt,
                        #elif BASIC_VARIABLE_2_TYPE==N_INT_64
                          setInt64,
                        #elif BASIC_VARIABLE_2_TYPE==N_REAL
                          setReal,
                        #elif BASIC_VARIABLE_2_TYPE==N_COMPLEX
                          setComplex,
                        #elif BASIC_VARIABLE_2_TYPE==N_VECTOR
                          setVector,
                        #else
                          setCVector,
                        #endif
                        BASIC_VARIABLE_2_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_2_BRACKETS
                          BASIC_VARIABLE_2_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_2_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_2_BRACKETS
                          BASIC_VARIABLE_2_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_3_NAME
    #ifdef BASIC_VARIABLE_3_FOR
      BASIC_VARIABLE_3_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_3_TYPE==N_INT
                          setInt,
                        #elif BASIC_VARIABLE_3_TYPE==N_INT_64
                          setInt64,
                        #elif BASIC_VARIABLE_3_TYPE==N_REAL
                          setReal,
                        #elif BASIC_VARIABLE_3_TYPE==N_COMPLEX
                          setComplex,
                        #elif BASIC_VARIABLE_3_TYPE==N_VECTOR
                          setVector,
                        #else
                          setCVector,
                        #endif
                        BASIC_VARIABLE_3_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_3_BRACKETS
                          BASIC_VARIABLE_3_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_3_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_3_BRACKETS
                          BASIC_VARIABLE_3_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_4_NAME
    #ifdef BASIC_VARIABLE_4_FOR
      BASIC_VARIABLE_4_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_4_TYPE==N_INT
                          setInt,
                        #elif BASIC_VARIABLE_4_TYPE==N_INT_64
                          setInt64,
                        #elif BASIC_VARIABLE_4_TYPE==N_REAL
                          setReal,
                        #elif BASIC_VARIABLE_4_TYPE==N_COMPLEX
                          setComplex,
                        #elif BASIC_VARIABLE_4_TYPE==N_VECTOR
                          setVector,
                        #else
                          setCVector,
                        #endif
                        BASIC_VARIABLE_4_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_4_BRACKETS
                          BASIC_VARIABLE_4_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_4_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_4_BRACKETS
                          BASIC_VARIABLE_4_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_5_NAME
    #ifdef BASIC_VARIABLE_5_FOR
      BASIC_VARIABLE_5_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_5_TYPE==N_INT
                          setInt,
                        #elif BASIC_VARIABLE_5_TYPE==N_INT_64
                          setInt64,
                        #elif BASIC_VARIABLE_5_TYPE==N_REAL
                          setReal,
                        #elif BASIC_VARIABLE_5_TYPE==N_COMPLEX
                          setComplex,
                        #elif BASIC_VARIABLE_5_TYPE==N_VECTOR
                          setVector,
                        #else
                          setCVector,
                        #endif
                        BASIC_VARIABLE_5_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_5_BRACKETS
                          BASIC_VARIABLE_5_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_5_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_5_BRACKETS
                          BASIC_VARIABLE_5_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_6_NAME
    #ifdef BASIC_VARIABLE_6_FOR
      BASIC_VARIABLE_6_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_6_TYPE==N_INT
                          setInt,
                        #elif BASIC_VARIABLE_6_TYPE==N_INT_64
                          setInt64,
                        #elif BASIC_VARIABLE_6_TYPE==N_REAL
                          setReal,
                        #elif BASIC_VARIABLE_6_TYPE==N_COMPLEX
                          setComplex,
                        #elif BASIC_VARIABLE_6_TYPE==N_VECTOR
                          setVector,
                        #else
                          setCVector,
                        #endif
                        BASIC_VARIABLE_6_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_6_BRACKETS
                          BASIC_VARIABLE_6_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_6_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_6_BRACKETS
                          BASIC_VARIABLE_6_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_7_NAME
    #ifdef BASIC_VARIABLE_7_FOR
      BASIC_VARIABLE_7_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_7_TYPE==N_INT
                          setInt,
                        #elif BASIC_VARIABLE_7_TYPE==N_INT_64
                          setInt64,
                        #elif BASIC_VARIABLE_7_TYPE==N_REAL
                          setReal,
                        #elif BASIC_VARIABLE_7_TYPE==N_COMPLEX
                          setComplex,
                        #elif BASIC_VARIABLE_7_TYPE==N_VECTOR
                          setVector,
                        #else
                          setCVector,
                        #endif
                        BASIC_VARIABLE_7_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_7_BRACKETS
                          BASIC_VARIABLE_7_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_7_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_7_BRACKETS
                          BASIC_VARIABLE_7_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_8_NAME
    #ifdef BASIC_VARIABLE_8_FOR
      BASIC_VARIABLE_8_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_8_TYPE==N_INT
                          setInt,
                        #elif BASIC_VARIABLE_8_TYPE==N_INT_64
                          setInt64,
                        #elif BASIC_VARIABLE_8_TYPE==N_REAL
                          setReal,
                        #elif BASIC_VARIABLE_8_TYPE==N_COMPLEX
                          setComplex,
                        #elif BASIC_VARIABLE_8_TYPE==N_VECTOR
                          setVector,
                        #else
                          setCVector,
                        #endif
                        BASIC_VARIABLE_8_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_8_BRACKETS
                          BASIC_VARIABLE_8_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_8_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_8_BRACKETS
                          BASIC_VARIABLE_8_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_9_NAME
    #ifdef BASIC_VARIABLE_9_FOR
      BASIC_VARIABLE_9_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_9_TYPE==N_INT
                          setInt,
                        #elif BASIC_VARIABLE_9_TYPE==N_INT_64
                          setInt64,
                        #elif BASIC_VARIABLE_9_TYPE==N_REAL
                          setReal,
                        #elif BASIC_VARIABLE_9_TYPE==N_COMPLEX
                          setComplex,
                        #elif BASIC_VARIABLE_9_TYPE==N_VECTOR
                          setVector,
                        #else
                          setCVector,
                        #endif
                        BASIC_VARIABLE_9_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_9_BRACKETS
                          BASIC_VARIABLE_9_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_9_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_9_BRACKETS
                          BASIC_VARIABLE_9_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_10_NAME
    #ifdef BASIC_VARIABLE_10_FOR
      BASIC_VARIABLE_10_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_10_TYPE==N_INT
                          setInt,
                        #elif BASIC_VARIABLE_10_TYPE==N_INT_64
                          setInt64,
                        #elif BASIC_VARIABLE_10_TYPE==N_REAL
                          setReal,
                        #elif BASIC_VARIABLE_10_TYPE==N_COMPLEX
                          setComplex,
                        #elif BASIC_VARIABLE_10_TYPE==N_VECTOR
                          setVector,
                        #else
                          setCVector,
                        #endif
                        BASIC_VARIABLE_10_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_10_BRACKETS
                          BASIC_VARIABLE_10_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_10_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_10_BRACKETS
                          BASIC_VARIABLE_10_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_11_NAME
    #ifdef BASIC_VARIABLE_11_FOR
      BASIC_VARIABLE_11_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_11_TYPE==N_INT
                          setInt,
                        #elif BASIC_VARIABLE_11_TYPE==N_INT_64
                          setInt64,
                        #elif BASIC_VARIABLE_11_TYPE==N_REAL
                          setReal,
                        #elif BASIC_VARIABLE_11_TYPE==N_COMPLEX
                          setComplex,
                        #elif BASIC_VARIABLE_11_TYPE==N_VECTOR
                          setVector,
                        #else
                          setCVector,
                        #endif
                        BASIC_VARIABLE_11_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_11_BRACKETS
                          BASIC_VARIABLE_11_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_11_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_11_BRACKETS
                          BASIC_VARIABLE_11_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_12_NAME
    MISSING //Cause a compiler error if more basic variables are used than taken into account here. In that case, simply add another case like the above ones.
  #endif
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //*this*=rHS
void tVariables::operator*=(const REAL rHS)
{
   #ifdef BASIC_VARIABLE_0_NAME
    #ifdef BASIC_VARIABLE_0_FOR
      BASIC_VARIABLE_0_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_0_TYPE==N_INT
                          multiplyInt,
                        #elif BASIC_VARIABLE_0_TYPE==N_INT_64
                          multiplyInt64,
                        #elif BASIC_VARIABLE_0_TYPE==N_REAL
                          multiplyReal,
                        #elif BASIC_VARIABLE_0_TYPE==N_COMPLEX
                          multiplyComplex,
                        #elif BASIC_VARIABLE_0_TYPE==N_VECTOR
                          multiplyVector,
                        #else
                          multiplyCVector,
                        #endif
                        BASIC_VARIABLE_0_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_0_BRACKETS
                          BASIC_VARIABLE_0_BRACKETS
                        #endif
                        ,rHS,)
  #endif
   #ifdef BASIC_VARIABLE_1_NAME
    #ifdef BASIC_VARIABLE_1_FOR
      BASIC_VARIABLE_1_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_1_TYPE==N_INT
                          multiplyInt,
                        #elif BASIC_VARIABLE_1_TYPE==N_INT_64
                          multiplyInt64,
                        #elif BASIC_VARIABLE_1_TYPE==N_REAL
                          multiplyReal,
                        #elif BASIC_VARIABLE_1_TYPE==N_COMPLEX
                          multiplyComplex,
                        #elif BASIC_VARIABLE_1_TYPE==N_VECTOR
                          multiplyVector,
                        #else
                          multiplyCVector,
                        #endif
                        BASIC_VARIABLE_1_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_1_BRACKETS
                          BASIC_VARIABLE_1_BRACKETS
                        #endif
                        ,rHS,)
  #endif
   #ifdef BASIC_VARIABLE_2_NAME
    #ifdef BASIC_VARIABLE_2_FOR
      BASIC_VARIABLE_2_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_2_TYPE==N_INT
                          multiplyInt,
                        #elif BASIC_VARIABLE_2_TYPE==N_INT_64
                          multiplyInt64,
                        #elif BASIC_VARIABLE_2_TYPE==N_REAL
                          multiplyReal,
                        #elif BASIC_VARIABLE_2_TYPE==N_COMPLEX
                          multiplyComplex,
                        #elif BASIC_VARIABLE_2_TYPE==N_VECTOR
                          multiplyVector,
                        #else
                          multiplyCVector,
                        #endif
                        BASIC_VARIABLE_2_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_2_BRACKETS
                          BASIC_VARIABLE_2_BRACKETS
                        #endif
                        ,rHS,)
  #endif
   #ifdef BASIC_VARIABLE_3_NAME
    #ifdef BASIC_VARIABLE_3_FOR
      BASIC_VARIABLE_3_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_3_TYPE==N_INT
                          multiplyInt,
                        #elif BASIC_VARIABLE_3_TYPE==N_INT_64
                          multiplyInt64,
                        #elif BASIC_VARIABLE_3_TYPE==N_REAL
                          multiplyReal,
                        #elif BASIC_VARIABLE_3_TYPE==N_COMPLEX
                          multiplyComplex,
                        #elif BASIC_VARIABLE_3_TYPE==N_VECTOR
                          multiplyVector,
                        #else
                          multiplyCVector,
                        #endif
                        BASIC_VARIABLE_3_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_3_BRACKETS
                          BASIC_VARIABLE_3_BRACKETS
                        #endif
                        ,rHS,)
  #endif
   #ifdef BASIC_VARIABLE_4_NAME
    #ifdef BASIC_VARIABLE_4_FOR
      BASIC_VARIABLE_4_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_4_TYPE==N_INT
                          multiplyInt,
                        #elif BASIC_VARIABLE_4_TYPE==N_INT_64
                          multiplyInt64,
                        #elif BASIC_VARIABLE_4_TYPE==N_REAL
                          multiplyReal,
                        #elif BASIC_VARIABLE_4_TYPE==N_COMPLEX
                          multiplyComplex,
                        #elif BASIC_VARIABLE_4_TYPE==N_VECTOR
                          multiplyVector,
                        #else
                          multiplyCVector,
                        #endif
                        BASIC_VARIABLE_4_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_4_BRACKETS
                          BASIC_VARIABLE_4_BRACKETS
                        #endif
                        ,rHS,)
  #endif
   #ifdef BASIC_VARIABLE_5_NAME
    #ifdef BASIC_VARIABLE_5_FOR
      BASIC_VARIABLE_5_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_5_TYPE==N_INT
                          multiplyInt,
                        #elif BASIC_VARIABLE_5_TYPE==N_INT_64
                          multiplyInt64,
                        #elif BASIC_VARIABLE_5_TYPE==N_REAL
                          multiplyReal,
                        #elif BASIC_VARIABLE_5_TYPE==N_COMPLEX
                          multiplyComplex,
                        #elif BASIC_VARIABLE_5_TYPE==N_VECTOR
                          multiplyVector,
                        #else
                          multiplyCVector,
                        #endif
                        BASIC_VARIABLE_5_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_5_BRACKETS
                          BASIC_VARIABLE_5_BRACKETS
                        #endif
                        ,rHS,)
  #endif
   #ifdef BASIC_VARIABLE_6_NAME
    #ifdef BASIC_VARIABLE_6_FOR
      BASIC_VARIABLE_6_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_6_TYPE==N_INT
                          multiplyInt,
                        #elif BASIC_VARIABLE_6_TYPE==N_INT_64
                          multiplyInt64,
                        #elif BASIC_VARIABLE_6_TYPE==N_REAL
                          multiplyReal,
                        #elif BASIC_VARIABLE_6_TYPE==N_COMPLEX
                          multiplyComplex,
                        #elif BASIC_VARIABLE_6_TYPE==N_VECTOR
                          multiplyVector,
                        #else
                          multiplyCVector,
                        #endif
                        BASIC_VARIABLE_6_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_6_BRACKETS
                          BASIC_VARIABLE_6_BRACKETS
                        #endif
                        ,rHS,)
  #endif
   #ifdef BASIC_VARIABLE_7_NAME
    #ifdef BASIC_VARIABLE_7_FOR
      BASIC_VARIABLE_7_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_7_TYPE==N_INT
                          multiplyInt,
                        #elif BASIC_VARIABLE_7_TYPE==N_INT_64
                          multiplyInt64,
                        #elif BASIC_VARIABLE_7_TYPE==N_REAL
                          multiplyReal,
                        #elif BASIC_VARIABLE_7_TYPE==N_COMPLEX
                          multiplyComplex,
                        #elif BASIC_VARIABLE_7_TYPE==N_VECTOR
                          multiplyVector,
                        #else
                          multiplyCVector,
                        #endif
                        BASIC_VARIABLE_7_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_7_BRACKETS
                          BASIC_VARIABLE_7_BRACKETS
                        #endif
                        ,rHS,)
  #endif
   #ifdef BASIC_VARIABLE_8_NAME
    #ifdef BASIC_VARIABLE_8_FOR
      BASIC_VARIABLE_8_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_8_TYPE==N_INT
                          multiplyInt,
                        #elif BASIC_VARIABLE_8_TYPE==N_INT_64
                          multiplyInt64,
                        #elif BASIC_VARIABLE_8_TYPE==N_REAL
                          multiplyReal,
                        #elif BASIC_VARIABLE_8_TYPE==N_COMPLEX
                          multiplyComplex,
                        #elif BASIC_VARIABLE_8_TYPE==N_VECTOR
                          multiplyVector,
                        #else
                          multiplyCVector,
                        #endif
                        BASIC_VARIABLE_8_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_8_BRACKETS
                          BASIC_VARIABLE_8_BRACKETS
                        #endif
                        ,rHS,)
  #endif
   #ifdef BASIC_VARIABLE_9_NAME
    #ifdef BASIC_VARIABLE_9_FOR
      BASIC_VARIABLE_9_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_9_TYPE==N_INT
                          multiplyInt,
                        #elif BASIC_VARIABLE_9_TYPE==N_INT_64
                          multiplyInt64,
                        #elif BASIC_VARIABLE_9_TYPE==N_REAL
                          multiplyReal,
                        #elif BASIC_VARIABLE_9_TYPE==N_COMPLEX
                          multiplyComplex,
                        #elif BASIC_VARIABLE_9_TYPE==N_VECTOR
                          multiplyVector,
                        #else
                          multiplyCVector,
                        #endif
                        BASIC_VARIABLE_9_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_9_BRACKETS
                          BASIC_VARIABLE_9_BRACKETS
                        #endif
                        ,rHS,)
  #endif
   #ifdef BASIC_VARIABLE_10_NAME
    #ifdef BASIC_VARIABLE_10_FOR
      BASIC_VARIABLE_10_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_10_TYPE==N_INT
                          multiplyInt,
                        #elif BASIC_VARIABLE_10_TYPE==N_INT_64
                          multiplyInt64,
                        #elif BASIC_VARIABLE_10_TYPE==N_REAL
                          multiplyReal,
                        #elif BASIC_VARIABLE_10_TYPE==N_COMPLEX
                          multiplyComplex,
                        #elif BASIC_VARIABLE_10_TYPE==N_VECTOR
                          multiplyVector,
                        #else
                          multiplyCVector,
                        #endif
                        BASIC_VARIABLE_10_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_10_BRACKETS
                          BASIC_VARIABLE_10_BRACKETS
                        #endif
                        ,rHS,)
  #endif
   #ifdef BASIC_VARIABLE_11_NAME
    #ifdef BASIC_VARIABLE_11_FOR
      BASIC_VARIABLE_11_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_11_TYPE==N_INT
                          multiplyInt,
                        #elif BASIC_VARIABLE_11_TYPE==N_INT_64
                          multiplyInt64,
                        #elif BASIC_VARIABLE_11_TYPE==N_REAL
                          multiplyReal,
                        #elif BASIC_VARIABLE_11_TYPE==N_COMPLEX
                          multiplyComplex,
                        #elif BASIC_VARIABLE_11_TYPE==N_VECTOR
                          multiplyVector,
                        #else
                          multiplyCVector,
                        #endif
                        BASIC_VARIABLE_11_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_11_BRACKETS
                          BASIC_VARIABLE_11_BRACKETS
                        #endif
                        ,rHS,)
  #endif
  #ifdef BASIC_VARIABLE_12_NAME
    MISSING //Cause a compiler error if more basic variables are used than taken into account here. In that case, simply add another case like the above ones.
  #endif
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //*this+=*rHS
void tVariables::operator+=(const tVariables &rHS)
{
   #ifdef BASIC_VARIABLE_0_NAME
    #ifdef BASIC_VARIABLE_0_FOR
      BASIC_VARIABLE_0_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_0_TYPE==N_INT
                          plusInt,
                        #elif BASIC_VARIABLE_0_TYPE==N_INT_64
                          plusInt64,
                        #elif BASIC_VARIABLE_0_TYPE==N_REAL
                          plusReal,
                        #elif BASIC_VARIABLE_0_TYPE==N_COMPLEX
                          plusComplex,
                        #elif BASIC_VARIABLE_0_TYPE==N_VECTOR
                          plusVector,
                        #else
                          plusCVector,
                        #endif
                        BASIC_VARIABLE_0_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_0_BRACKETS
                          BASIC_VARIABLE_0_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_0_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_0_BRACKETS
                          BASIC_VARIABLE_0_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_1_NAME
    #ifdef BASIC_VARIABLE_1_FOR
      BASIC_VARIABLE_1_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_1_TYPE==N_INT
                          plusInt,
                        #elif BASIC_VARIABLE_1_TYPE==N_INT_64
                          plusInt64,
                        #elif BASIC_VARIABLE_1_TYPE==N_REAL
                          plusReal,
                        #elif BASIC_VARIABLE_1_TYPE==N_COMPLEX
                          plusComplex,
                        #elif BASIC_VARIABLE_1_TYPE==N_VECTOR
                          plusVector,
                        #else
                          plusCVector,
                        #endif
                        BASIC_VARIABLE_1_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_1_BRACKETS
                          BASIC_VARIABLE_1_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_1_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_1_BRACKETS
                          BASIC_VARIABLE_1_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_2_NAME
    #ifdef BASIC_VARIABLE_2_FOR
      BASIC_VARIABLE_2_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_2_TYPE==N_INT
                          plusInt,
                        #elif BASIC_VARIABLE_2_TYPE==N_INT_64
                          plusInt64,
                        #elif BASIC_VARIABLE_2_TYPE==N_REAL
                          plusReal,
                        #elif BASIC_VARIABLE_2_TYPE==N_COMPLEX
                          plusComplex,
                        #elif BASIC_VARIABLE_2_TYPE==N_VECTOR
                          plusVector,
                        #else
                          plusCVector,
                        #endif
                        BASIC_VARIABLE_2_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_2_BRACKETS
                          BASIC_VARIABLE_2_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_2_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_2_BRACKETS
                          BASIC_VARIABLE_2_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_3_NAME
    #ifdef BASIC_VARIABLE_3_FOR
      BASIC_VARIABLE_3_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_3_TYPE==N_INT
                          plusInt,
                        #elif BASIC_VARIABLE_3_TYPE==N_INT_64
                          plusInt64,
                        #elif BASIC_VARIABLE_3_TYPE==N_REAL
                          plusReal,
                        #elif BASIC_VARIABLE_3_TYPE==N_COMPLEX
                          plusComplex,
                        #elif BASIC_VARIABLE_3_TYPE==N_VECTOR
                          plusVector,
                        #else
                          plusCVector,
                        #endif
                        BASIC_VARIABLE_3_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_3_BRACKETS
                          BASIC_VARIABLE_3_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_3_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_3_BRACKETS
                          BASIC_VARIABLE_3_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_4_NAME
    #ifdef BASIC_VARIABLE_4_FOR
      BASIC_VARIABLE_4_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_4_TYPE==N_INT
                          plusInt,
                        #elif BASIC_VARIABLE_4_TYPE==N_INT_64
                          plusInt64,
                        #elif BASIC_VARIABLE_4_TYPE==N_REAL
                          plusReal,
                        #elif BASIC_VARIABLE_4_TYPE==N_COMPLEX
                          plusComplex,
                        #elif BASIC_VARIABLE_4_TYPE==N_VECTOR
                          plusVector,
                        #else
                          plusCVector,
                        #endif
                        BASIC_VARIABLE_4_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_4_BRACKETS
                          BASIC_VARIABLE_4_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_4_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_4_BRACKETS
                          BASIC_VARIABLE_4_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_5_NAME
    #ifdef BASIC_VARIABLE_5_FOR
      BASIC_VARIABLE_5_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_5_TYPE==N_INT
                          plusInt,
                        #elif BASIC_VARIABLE_5_TYPE==N_INT_64
                          plusInt64,
                        #elif BASIC_VARIABLE_5_TYPE==N_REAL
                          plusReal,
                        #elif BASIC_VARIABLE_5_TYPE==N_COMPLEX
                          plusComplex,
                        #elif BASIC_VARIABLE_5_TYPE==N_VECTOR
                          plusVector,
                        #else
                          plusCVector,
                        #endif
                        BASIC_VARIABLE_5_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_5_BRACKETS
                          BASIC_VARIABLE_5_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_5_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_5_BRACKETS
                          BASIC_VARIABLE_5_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_6_NAME
    #ifdef BASIC_VARIABLE_6_FOR
      BASIC_VARIABLE_6_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_6_TYPE==N_INT
                          plusInt,
                        #elif BASIC_VARIABLE_6_TYPE==N_INT_64
                          plusInt64,
                        #elif BASIC_VARIABLE_6_TYPE==N_REAL
                          plusReal,
                        #elif BASIC_VARIABLE_6_TYPE==N_COMPLEX
                          plusComplex,
                        #elif BASIC_VARIABLE_6_TYPE==N_VECTOR
                          plusVector,
                        #else
                          plusCVector,
                        #endif
                        BASIC_VARIABLE_6_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_6_BRACKETS
                          BASIC_VARIABLE_6_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_6_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_6_BRACKETS
                          BASIC_VARIABLE_6_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_7_NAME
    #ifdef BASIC_VARIABLE_7_FOR
      BASIC_VARIABLE_7_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_7_TYPE==N_INT
                          plusInt,
                        #elif BASIC_VARIABLE_7_TYPE==N_INT_64
                          plusInt64,
                        #elif BASIC_VARIABLE_7_TYPE==N_REAL
                          plusReal,
                        #elif BASIC_VARIABLE_7_TYPE==N_COMPLEX
                          plusComplex,
                        #elif BASIC_VARIABLE_7_TYPE==N_VECTOR
                          plusVector,
                        #else
                          plusCVector,
                        #endif
                        BASIC_VARIABLE_7_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_7_BRACKETS
                          BASIC_VARIABLE_7_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_7_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_7_BRACKETS
                          BASIC_VARIABLE_7_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_8_NAME
    #ifdef BASIC_VARIABLE_8_FOR
      BASIC_VARIABLE_8_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_8_TYPE==N_INT
                          plusInt,
                        #elif BASIC_VARIABLE_8_TYPE==N_INT_64
                          plusInt64,
                        #elif BASIC_VARIABLE_8_TYPE==N_REAL
                          plusReal,
                        #elif BASIC_VARIABLE_8_TYPE==N_COMPLEX
                          plusComplex,
                        #elif BASIC_VARIABLE_8_TYPE==N_VECTOR
                          plusVector,
                        #else
                          plusCVector,
                        #endif
                        BASIC_VARIABLE_8_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_8_BRACKETS
                          BASIC_VARIABLE_8_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_8_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_8_BRACKETS
                          BASIC_VARIABLE_8_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_9_NAME
    #ifdef BASIC_VARIABLE_9_FOR
      BASIC_VARIABLE_9_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_9_TYPE==N_INT
                          plusInt,
                        #elif BASIC_VARIABLE_9_TYPE==N_INT_64
                          plusInt64,
                        #elif BASIC_VARIABLE_9_TYPE==N_REAL
                          plusReal,
                        #elif BASIC_VARIABLE_9_TYPE==N_COMPLEX
                          plusComplex,
                        #elif BASIC_VARIABLE_9_TYPE==N_VECTOR
                          plusVector,
                        #else
                          plusCVector,
                        #endif
                        BASIC_VARIABLE_9_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_9_BRACKETS
                          BASIC_VARIABLE_9_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_9_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_9_BRACKETS
                          BASIC_VARIABLE_9_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_10_NAME
    #ifdef BASIC_VARIABLE_10_FOR
      BASIC_VARIABLE_10_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_10_TYPE==N_INT
                          plusInt,
                        #elif BASIC_VARIABLE_10_TYPE==N_INT_64
                          plusInt64,
                        #elif BASIC_VARIABLE_10_TYPE==N_REAL
                          plusReal,
                        #elif BASIC_VARIABLE_10_TYPE==N_COMPLEX
                          plusComplex,
                        #elif BASIC_VARIABLE_10_TYPE==N_VECTOR
                          plusVector,
                        #else
                          plusCVector,
                        #endif
                        BASIC_VARIABLE_10_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_10_BRACKETS
                          BASIC_VARIABLE_10_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_10_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_10_BRACKETS
                          BASIC_VARIABLE_10_BRACKETS
                        #endif
                       )
  #endif
   #ifdef BASIC_VARIABLE_11_NAME
    #ifdef BASIC_VARIABLE_11_FOR
      BASIC_VARIABLE_11_FOR
    #endif
      OPEN_CL_EXECUTE_2(
                        #if BASIC_VARIABLE_11_TYPE==N_INT
                          plusInt,
                        #elif BASIC_VARIABLE_11_TYPE==N_INT_64
                          plusInt64,
                        #elif BASIC_VARIABLE_11_TYPE==N_REAL
                          plusReal,
                        #elif BASIC_VARIABLE_11_TYPE==N_COMPLEX
                          plusComplex,
                        #elif BASIC_VARIABLE_11_TYPE==N_VECTOR
                          plusVector,
                        #else
                          plusCVector,
                        #endif
                        BASIC_VARIABLE_11_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_11_BRACKETS
                          BASIC_VARIABLE_11_BRACKETS
                        #endif
                        ,rHS.BASIC_VARIABLE_11_NAME__OpenCL,
                        #ifdef BASIC_VARIABLE_11_BRACKETS
                          BASIC_VARIABLE_11_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_12_NAME
    MISSING //Cause a compiler error if more basic variables are used than taken into account here. In that case, simply add another case like the above ones.
  #endif
}

//#####################################################################################################################################################################################################

  //enable OpenCL access
void tVariables::openGL2OpenCL()
{
  #ifdef BASIC_VARIABLE_0_NAME
    #ifdef BASIC_VARIABLE_0_FOR
      BASIC_VARIABLE_0_FOR
    #endif
      OPEN_GL_2_OPEN_CL(BASIC_VARIABLE_0_NAME,
                        #ifdef BASIC_VARIABLE_0_BRACKETS
                          BASIC_VARIABLE_0_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_1_NAME
    #ifdef BASIC_VARIABLE_1_FOR
      BASIC_VARIABLE_1_FOR
    #endif
      OPEN_GL_2_OPEN_CL(BASIC_VARIABLE_1_NAME,
                        #ifdef BASIC_VARIABLE_1_BRACKETS
                          BASIC_VARIABLE_1_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_2_NAME
    #ifdef BASIC_VARIABLE_2_FOR
      BASIC_VARIABLE_2_FOR
    #endif
      OPEN_GL_2_OPEN_CL(BASIC_VARIABLE_2_NAME,
                        #ifdef BASIC_VARIABLE_2_BRACKETS
                          BASIC_VARIABLE_2_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_3_NAME
    #ifdef BASIC_VARIABLE_3_FOR
      BASIC_VARIABLE_3_FOR
    #endif
      OPEN_GL_2_OPEN_CL(BASIC_VARIABLE_3_NAME,
                        #ifdef BASIC_VARIABLE_3_BRACKETS
                          BASIC_VARIABLE_3_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_4_NAME
    #ifdef BASIC_VARIABLE_4_FOR
      BASIC_VARIABLE_4_FOR
    #endif
      OPEN_GL_2_OPEN_CL(BASIC_VARIABLE_4_NAME,
                        #ifdef BASIC_VARIABLE_4_BRACKETS
                          BASIC_VARIABLE_4_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_5_NAME
    #ifdef BASIC_VARIABLE_5_FOR
      BASIC_VARIABLE_5_FOR
    #endif
      OPEN_GL_2_OPEN_CL(BASIC_VARIABLE_5_NAME,
                        #ifdef BASIC_VARIABLE_5_BRACKETS
                          BASIC_VARIABLE_5_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_6_NAME
    #ifdef BASIC_VARIABLE_6_FOR
      BASIC_VARIABLE_6_FOR
    #endif
      OPEN_GL_2_OPEN_CL(BASIC_VARIABLE_6_NAME,
                        #ifdef BASIC_VARIABLE_6_BRACKETS
                          BASIC_VARIABLE_6_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_7_NAME
    #ifdef BASIC_VARIABLE_7_FOR
      BASIC_VARIABLE_7_FOR
    #endif
      OPEN_GL_2_OPEN_CL(BASIC_VARIABLE_7_NAME,
                        #ifdef BASIC_VARIABLE_7_BRACKETS
                          BASIC_VARIABLE_7_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_8_NAME
    #ifdef BASIC_VARIABLE_8_FOR
      BASIC_VARIABLE_8_FOR
    #endif
      OPEN_GL_2_OPEN_CL(BASIC_VARIABLE_8_NAME,
                        #ifdef BASIC_VARIABLE_8_BRACKETS
                          BASIC_VARIABLE_8_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_9_NAME
    #ifdef BASIC_VARIABLE_9_FOR
      BASIC_VARIABLE_9_FOR
    #endif
      OPEN_GL_2_OPEN_CL(BASIC_VARIABLE_9_NAME,
                        #ifdef BASIC_VARIABLE_9_BRACKETS
                          BASIC_VARIABLE_9_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_10_NAME
    #ifdef BASIC_VARIABLE_10_FOR
      BASIC_VARIABLE_10_FOR
    #endif
      OPEN_GL_2_OPEN_CL(BASIC_VARIABLE_10_NAME,
                        #ifdef BASIC_VARIABLE_10_BRACKETS
                          BASIC_VARIABLE_10_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_11_NAME
    #ifdef BASIC_VARIABLE_11_FOR
      BASIC_VARIABLE_11_FOR
    #endif
      OPEN_GL_2_OPEN_CL(BASIC_VARIABLE_11_NAME,
                        #ifdef BASIC_VARIABLE_11_BRACKETS
                          BASIC_VARIABLE_11_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_12_NAME
    MISSING //Cause a compiler error if more basic variables are used than taken into account here. In that case, simply add another case like the above ones.
  #endif
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //disable OpenCL access
void tVariables::openCL2OpenGL()
{
  #ifdef BASIC_VARIABLE_0_NAME
    #ifdef BASIC_VARIABLE_0_FOR
      BASIC_VARIABLE_0_FOR
    #endif
      OPEN_CL_2_OPEN_GL(BASIC_VARIABLE_0_NAME,
                        #ifdef BASIC_VARIABLE_0_BRACKETS
                          BASIC_VARIABLE_0_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_1_NAME
    #ifdef BASIC_VARIABLE_1_FOR
      BASIC_VARIABLE_1_FOR
    #endif
      OPEN_CL_2_OPEN_GL(BASIC_VARIABLE_1_NAME,
                        #ifdef BASIC_VARIABLE_1_BRACKETS
                          BASIC_VARIABLE_1_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_2_NAME
    #ifdef BASIC_VARIABLE_2_FOR
      BASIC_VARIABLE_2_FOR
    #endif
      OPEN_CL_2_OPEN_GL(BASIC_VARIABLE_2_NAME,
                        #ifdef BASIC_VARIABLE_2_BRACKETS
                          BASIC_VARIABLE_2_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_3_NAME
    #ifdef BASIC_VARIABLE_3_FOR
      BASIC_VARIABLE_3_FOR
    #endif
      OPEN_CL_2_OPEN_GL(BASIC_VARIABLE_3_NAME,
                        #ifdef BASIC_VARIABLE_3_BRACKETS
                          BASIC_VARIABLE_3_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_4_NAME
    #ifdef BASIC_VARIABLE_4_FOR
      BASIC_VARIABLE_4_FOR
    #endif
      OPEN_CL_2_OPEN_GL(BASIC_VARIABLE_4_NAME,
                        #ifdef BASIC_VARIABLE_4_BRACKETS
                          BASIC_VARIABLE_4_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_5_NAME
    #ifdef BASIC_VARIABLE_5_FOR
      BASIC_VARIABLE_5_FOR
    #endif
      OPEN_CL_2_OPEN_GL(BASIC_VARIABLE_5_NAME,
                        #ifdef BASIC_VARIABLE_5_BRACKETS
                          BASIC_VARIABLE_5_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_6_NAME
    #ifdef BASIC_VARIABLE_6_FOR
      BASIC_VARIABLE_6_FOR
    #endif
      OPEN_CL_2_OPEN_GL(BASIC_VARIABLE_6_NAME,
                        #ifdef BASIC_VARIABLE_6_BRACKETS
                          BASIC_VARIABLE_6_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_7_NAME
    #ifdef BASIC_VARIABLE_7_FOR
      BASIC_VARIABLE_7_FOR
    #endif
      OPEN_CL_2_OPEN_GL(BASIC_VARIABLE_7_NAME,
                        #ifdef BASIC_VARIABLE_7_BRACKETS
                          BASIC_VARIABLE_7_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_8_NAME
    #ifdef BASIC_VARIABLE_8_FOR
      BASIC_VARIABLE_8_FOR
    #endif
      OPEN_CL_2_OPEN_GL(BASIC_VARIABLE_8_NAME,
                        #ifdef BASIC_VARIABLE_8_BRACKETS
                          BASIC_VARIABLE_8_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_9_NAME
    #ifdef BASIC_VARIABLE_9_FOR
      BASIC_VARIABLE_9_FOR
    #endif
      OPEN_CL_2_OPEN_GL(BASIC_VARIABLE_9_NAME,
                        #ifdef BASIC_VARIABLE_9_BRACKETS
                          BASIC_VARIABLE_9_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_10_NAME
    #ifdef BASIC_VARIABLE_10_FOR
      BASIC_VARIABLE_10_FOR
    #endif
      OPEN_CL_2_OPEN_GL(BASIC_VARIABLE_10_NAME,
                        #ifdef BASIC_VARIABLE_10_BRACKETS
                          BASIC_VARIABLE_10_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_11_NAME
    #ifdef BASIC_VARIABLE_11_FOR
      BASIC_VARIABLE_11_FOR
    #endif
      OPEN_CL_2_OPEN_GL(BASIC_VARIABLE_11_NAME,
                        #ifdef BASIC_VARIABLE_11_BRACKETS
                          BASIC_VARIABLE_11_BRACKETS
                        #endif
                       )
  #endif
  #ifdef BASIC_VARIABLE_12_NAME
    MISSING //Cause a compiler error if more basic variables are used than taken into account here. In that case, simply add another case like the above ones.
  #endif
}

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

//basic physical variable OpenCL kernel source codes (implemented for real and complex case)
const char *variableSource[]={
    //compute d_a lhs
  #define COMPUTE__d_D__lhs\
    S_REAL_OR_COMPLEX" d_D__lhs[3];\n"\
    "d_D__lhs[0]="d_x("lhs","")";\n"\
    "d_D__lhs[1]="d_y("lhs","")";\n"\
    "d_D__lhs[2]="d_z("lhs","")";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a lhs_b (implemented for real and complex case)
  #define COMPUTE__d_D__lhs_D\
    S_REAL_OR_COMPLEX" d_D__lhs_D[3][3];\n"\
    "d_D__lhs_D[0][0]="d_x("lhs_x","")";\n"\
    "d_D__lhs_D[0][1]="d_x("lhs_y","")";\n"\
    "d_D__lhs_D[0][2]="d_x("lhs_z","")";\n"\
    "d_D__lhs_D[1][0]="d_y("lhs_x","")";\n"\
    "d_D__lhs_D[1][1]="d_y("lhs_y","")";\n"\
    "d_D__lhs_D[1][2]="d_y("lhs_z","")";\n"\
    "d_D__lhs_D[2][0]="d_z("lhs_x","")";\n"\
    "d_D__lhs_D[2][1]="d_z("lhs_y","")";\n"\
    "d_D__lhs_D[2][2]="d_z("lhs_z","")";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a lhs^b (implemented for real and complex case)
  #define COMPUTE__d_D__lhs_U\
    S_REAL_OR_COMPLEX" d_D__lhs_U[3][3];\n"\
    "d_D__lhs_U[0][0]="d_x("lhs_X","")";\n"\
    "d_D__lhs_U[0][1]="d_x("lhs_Y","")";\n"\
    "d_D__lhs_U[0][2]="d_x("lhs_Z","")";\n"\
    "d_D__lhs_U[1][0]="d_y("lhs_X","")";\n"\
    "d_D__lhs_U[1][1]="d_y("lhs_Y","")";\n"\
    "d_D__lhs_U[1][2]="d_y("lhs_Z","")";\n"\
    "d_D__lhs_U[2][0]="d_z("lhs_X","")";\n"\
    "d_D__lhs_U[2][1]="d_z("lhs_Y","")";\n"\
    "d_D__lhs_U[2][2]="d_z("lhs_Z","")";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a lhs_bc (implemented for real and complex case)
  #define COMPUTE__d_D__lhs_DD\
    S_REAL_OR_COMPLEX" d_D__lhs_DD[3][3][3];\n"\
    "d_D__lhs_DD[0][0][0]="d_x("lhs_xx","")";\n"\
    "d_D__lhs_DD[0][1][1]="d_x("lhs_yy","")";\n"\
    "d_D__lhs_DD[0][2][2]="d_x("lhs_zz","")";\n"\
    "d_D__lhs_DD[0][0][1]="d_x("lhs_xy","")";\n"\
    "d_D__lhs_DD[0][0][2]="d_x("lhs_xz","")";\n"\
    "d_D__lhs_DD[0][1][2]="d_x("lhs_yz","")";\n"\
    "d_D__lhs_DD[1][0][0]="d_y("lhs_xx","")";\n"\
    "d_D__lhs_DD[1][1][1]="d_y("lhs_yy","")";\n"\
    "d_D__lhs_DD[1][2][2]="d_y("lhs_zz","")";\n"\
    "d_D__lhs_DD[1][0][1]="d_y("lhs_xy","")";\n"\
    "d_D__lhs_DD[1][0][2]="d_y("lhs_xz","")";\n"\
    "d_D__lhs_DD[1][1][2]="d_y("lhs_yz","")";\n"\
    "d_D__lhs_DD[2][0][0]="d_z("lhs_xx","")";\n"\
    "d_D__lhs_DD[2][1][1]="d_z("lhs_yy","")";\n"\
    "d_D__lhs_DD[2][2][2]="d_z("lhs_zz","")";\n"\
    "d_D__lhs_DD[2][0][1]="d_z("lhs_xy","")";\n"\
    "d_D__lhs_DD[2][0][2]="d_z("lhs_xz","")";\n"\
    "d_D__lhs_DD[2][1][2]="d_z("lhs_yz","")";\n"\
    "d_D__lhs_DD[0][1][0]=d_D__lhs_DD[0][0][1];\n"\
    "d_D__lhs_DD[0][2][0]=d_D__lhs_DD[0][0][2];\n"\
    "d_D__lhs_DD[0][2][1]=d_D__lhs_DD[0][1][2];\n"\
    "d_D__lhs_DD[1][1][0]=d_D__lhs_DD[1][0][1];\n"\
    "d_D__lhs_DD[1][2][0]=d_D__lhs_DD[1][0][2];\n"\
    "d_D__lhs_DD[1][2][1]=d_D__lhs_DD[1][1][2];\n"\
    "d_D__lhs_DD[2][1][0]=d_D__lhs_DD[2][0][1];\n"\
    "d_D__lhs_DD[2][2][0]=d_D__lhs_DD[2][0][2];\n"\
    "d_D__lhs_DD[2][2][1]=d_D__lhs_DD[2][1][2];\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a lambda (implemented for real and complex case)
  #define COMPUTE__d_D__lambda\
    S_REAL_OR_COMPLEX" d_D__lambda[3];\n"\
    "d_D__lambda[0]="d_x("lambda","")";\n"\
    "d_D__lambda[1]="d_y("lambda","")";\n"\
    "d_D__lambda[2]="d_z("lambda","")";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a phi (implemented for real and complex case)
  #define COMPUTE__d_D__phi\
    S_REAL_OR_COMPLEX" d_D__phi[3];\n"\
    "d_D__phi[0]="d_x("phi","")";\n"\
    "d_D__phi[1]="d_y("phi","")";\n"\
    "d_D__phi[2]="d_z("phi","")";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a A_b (implemented for real and complex case)
  #define COMPUTE__d_D__A_D\
    S_REAL_OR_COMPLEX" d_D__A_D[3][3];\n"\
    "d_D__A_D[0][0]="d_x("A_D",CX)";\n"\
    "d_D__A_D[0][1]="d_x("A_D",CY)";\n"\
    "d_D__A_D[0][2]="d_x("A_D",CZ)";\n"\
    "d_D__A_D[1][0]="d_y("A_D",CX)";\n"\
    "d_D__A_D[1][1]="d_y("A_D",CY)";\n"\
    "d_D__A_D[1][2]="d_y("A_D",CZ)";\n"\
    "d_D__A_D[2][0]="d_z("A_D",CX)";\n"\
    "d_D__A_D[2][1]="d_z("A_D",CY)";\n"\
    "d_D__A_D[2][2]="d_z("A_D",CZ)";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a Phi (implemented for real and complex case)
  #define COMPUTE__d_D__Phi\
    S_REAL_OR_COMPLEX" d_D__Phi[3];\n"\
    "d_D__Phi[0]="d_x("Phi","")";\n"\
    "d_D__Phi[1]="d_y("Phi","")";\n"\
    "d_D__Phi[2]="d_z("Phi","")";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a alpha (implemented for real and complex case)
  #define COMPUTE__d_D__alpha\
    S_REAL_OR_COMPLEX" d_D__alpha[3];\n"\
    "d_D__alpha[0]="d_x("alpha","")";\n"\
    "d_D__alpha[1]="d_y("alpha","")";\n"\
    "d_D__alpha[2]="d_z("alpha","")";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a beta^b (implemented for real and complex case)
  #define COMPUTE__d_D__beta_U\
    S_REAL_OR_COMPLEX" d_D__beta_U[3][3];\n"\
    "d_D__beta_U[0][0]="d_x("beta_U",CX)";\n"\
    "d_D__beta_U[0][1]="d_x("beta_U",CY)";\n"\
    "d_D__beta_U[0][2]="d_x("beta_U",CZ)";\n"\
    "d_D__beta_U[1][0]="d_y("beta_U",CX)";\n"\
    "d_D__beta_U[1][1]="d_y("beta_U",CY)";\n"\
    "d_D__beta_U[1][2]="d_y("beta_U",CZ)";\n"\
    "d_D__beta_U[2][0]="d_z("beta_U",CX)";\n"\
    "d_D__beta_U[2][1]="d_z("beta_U",CY)";\n"\
    "d_D__beta_U[2][2]="d_z("beta_U",CZ)";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a B (implemented for real and complex case)
  #define COMPUTE__d_D__B\
    S_REAL_OR_COMPLEX" d_D__B[3];\n"\
    "d_D__B[0]="d_x("B","")";\n"\
    "d_D__B[1]="d_y("B","")";\n"\
    "d_D__B[2]="d_z("B","")";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a gammaBar_bc (implemented for real and complex case)
  #define COMPUTE__d_D__gammaBar_DD\
    S_REAL_OR_COMPLEX" d_D__gammaBar_DD[3][3][3];\n"\
    "d_D__gammaBar_DD[0][0][0]="d_x("gammaBar_xx","")";\n"\
    "d_D__gammaBar_DD[0][1][1]="d_x("gammaBar_yy","")";\n"\
    "d_D__gammaBar_DD[0][2][2]="d_x("gammaBar_zz","")";\n"\
    "d_D__gammaBar_DD[0][0][1]="d_x("gammaBar_xy","")";\n"\
    "d_D__gammaBar_DD[0][0][2]="d_x("gammaBar_xz","")";\n"\
    "d_D__gammaBar_DD[0][1][2]="d_x("gammaBar_yz","")";\n"\
    "d_D__gammaBar_DD[1][0][0]="d_y("gammaBar_xx","")";\n"\
    "d_D__gammaBar_DD[1][1][1]="d_y("gammaBar_yy","")";\n"\
    "d_D__gammaBar_DD[1][2][2]="d_y("gammaBar_zz","")";\n"\
    "d_D__gammaBar_DD[1][0][1]="d_y("gammaBar_xy","")";\n"\
    "d_D__gammaBar_DD[1][0][2]="d_y("gammaBar_xz","")";\n"\
    "d_D__gammaBar_DD[1][1][2]="d_y("gammaBar_yz","")";\n"\
    "d_D__gammaBar_DD[2][0][0]="d_z("gammaBar_xx","")";\n"\
    "d_D__gammaBar_DD[2][1][1]="d_z("gammaBar_yy","")";\n"\
    "d_D__gammaBar_DD[2][2][2]="d_z("gammaBar_zz","")";\n"\
    "d_D__gammaBar_DD[2][0][1]="d_z("gammaBar_xy","")";\n"\
    "d_D__gammaBar_DD[2][0][2]="d_z("gammaBar_xz","")";\n"\
    "d_D__gammaBar_DD[2][1][2]="d_z("gammaBar_yz","")";\n"\
    "d_D__gammaBar_DD[0][1][0]=d_D__gammaBar_DD[0][0][1];\n"\
    "d_D__gammaBar_DD[0][2][0]=d_D__gammaBar_DD[0][0][2];\n"\
    "d_D__gammaBar_DD[0][2][1]=d_D__gammaBar_DD[0][1][2];\n"\
    "d_D__gammaBar_DD[1][1][0]=d_D__gammaBar_DD[1][0][1];\n"\
    "d_D__gammaBar_DD[1][2][0]=d_D__gammaBar_DD[1][0][2];\n"\
    "d_D__gammaBar_DD[1][2][1]=d_D__gammaBar_DD[1][1][2];\n"\
    "d_D__gammaBar_DD[2][1][0]=d_D__gammaBar_DD[2][0][1];\n"\
    "d_D__gammaBar_DD[2][2][0]=d_D__gammaBar_DD[2][0][2];\n"\
    "d_D__gammaBar_DD[2][2][1]=d_D__gammaBar_DD[2][1][2];\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a K (implemented for real and complex case)
  #define COMPUTE__d_D__K\
    S_REAL_OR_COMPLEX" d_D__K[3];\n"\
    "d_D__K[0]="d_x("K","")";\n"\
    "d_D__K[1]="d_y("K","")";\n"\
    "d_D__K[2]="d_z("K","")";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a ABar_bc (implemented for real and complex case)
  #define COMPUTE__d_D__ABar_DD\
    S_REAL_OR_COMPLEX" d_D__ABar_DD[3][3][3];\n"\
    "d_D__ABar_DD[0][0][0]="d_x("ABar_xx","")";\n"\
    "d_D__ABar_DD[0][1][1]="d_x("ABar_yy","")";\n"\
    "d_D__ABar_DD[0][2][2]="d_x("ABar_zz","")";\n"\
    "d_D__ABar_DD[0][0][1]="d_x("ABar_xy","")";\n"\
    "d_D__ABar_DD[0][0][2]="d_x("ABar_xz","")";\n"\
    "d_D__ABar_DD[0][1][2]="d_x("ABar_yz","")";\n"\
    "d_D__ABar_DD[1][0][0]="d_y("ABar_xx","")";\n"\
    "d_D__ABar_DD[1][1][1]="d_y("ABar_yy","")";\n"\
    "d_D__ABar_DD[1][2][2]="d_y("ABar_zz","")";\n"\
    "d_D__ABar_DD[1][0][1]="d_y("ABar_xy","")";\n"\
    "d_D__ABar_DD[1][0][2]="d_y("ABar_xz","")";\n"\
    "d_D__ABar_DD[1][1][2]="d_y("ABar_yz","")";\n"\
    "d_D__ABar_DD[2][0][0]="d_z("ABar_xx","")";\n"\
    "d_D__ABar_DD[2][1][1]="d_z("ABar_yy","")";\n"\
    "d_D__ABar_DD[2][2][2]="d_z("ABar_zz","")";\n"\
    "d_D__ABar_DD[2][0][1]="d_z("ABar_xy","")";\n"\
    "d_D__ABar_DD[2][0][2]="d_z("ABar_xz","")";\n"\
    "d_D__ABar_DD[2][1][2]="d_z("ABar_yz","")";\n"\
    "d_D__ABar_DD[0][1][0]=d_D__ABar_DD[0][0][1];\n"\
    "d_D__ABar_DD[0][2][0]=d_D__ABar_DD[0][0][2];\n"\
    "d_D__ABar_DD[0][2][1]=d_D__ABar_DD[0][1][2];\n"\
    "d_D__ABar_DD[1][1][0]=d_D__ABar_DD[1][0][1];\n"\
    "d_D__ABar_DD[1][2][0]=d_D__ABar_DD[1][0][2];\n"\
    "d_D__ABar_DD[1][2][1]=d_D__ABar_DD[1][1][2];\n"\
    "d_D__ABar_DD[2][1][0]=d_D__ABar_DD[2][0][1];\n"\
    "d_D__ABar_DD[2][2][0]=d_D__ABar_DD[2][0][2];\n"\
    "d_D__ABar_DD[2][2][1]=d_D__ABar_DD[2][1][2];\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a GammaBar^b (implemented for real and complex case)
  #define COMPUTE__d_D__GammaBar_U\
    S_REAL_OR_COMPLEX" d_D__GammaBar_U[3][3];\n"\
    "d_D__GammaBar_U[0][0]="d_x("GammaBar_U",CX)";\n"\
    "d_D__GammaBar_U[0][1]="d_x("GammaBar_U",CY)";\n"\
    "d_D__GammaBar_U[0][2]="d_x("GammaBar_U",CZ)";\n"\
    "d_D__GammaBar_U[1][0]="d_y("GammaBar_U",CX)";\n"\
    "d_D__GammaBar_U[1][1]="d_y("GammaBar_U",CY)";\n"\
    "d_D__GammaBar_U[1][2]="d_y("GammaBar_U",CZ)";\n"\
    "d_D__GammaBar_U[2][0]="d_z("GammaBar_U",CX)";\n"\
    "d_D__GammaBar_U[2][1]="d_z("GammaBar_U",CY)";\n"\
    "d_D__GammaBar_U[2][2]="d_z("GammaBar_U",CZ)";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a d_t GammaBar^b (implemented for real and complex case)
  #define COMPUTE__d_D__d_t__GammaBar_U\
    S_REAL_OR_COMPLEX" d_D__d_t__GammaBar_U[3][3];\n"\
    "d_D__d_t__GammaBar_U[0][0]="d_x("d_t__GammaBar_U",CX)";\n"\
    "d_D__d_t__GammaBar_U[0][1]="d_x("d_t__GammaBar_U",CY)";\n"\
    "d_D__d_t__GammaBar_U[0][2]="d_x("d_t__GammaBar_U",CZ)";\n"\
    "d_D__d_t__GammaBar_U[1][0]="d_y("d_t__GammaBar_U",CX)";\n"\
    "d_D__d_t__GammaBar_U[1][1]="d_y("d_t__GammaBar_U",CY)";\n"\
    "d_D__d_t__GammaBar_U[1][2]="d_y("d_t__GammaBar_U",CZ)";\n"\
    "d_D__d_t__GammaBar_U[2][0]="d_z("d_t__GammaBar_U",CX)";\n"\
    "d_D__d_t__GammaBar_U[2][1]="d_z("d_t__GammaBar_U",CY)";\n"\
    "d_D__d_t__GammaBar_U[2][2]="d_z("d_t__GammaBar_U",CZ)";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a psi_0r
  #define COMPUTE__d_D__psi0R\
    S_REAL" d_D__psi0R[3];\n"\
    "d_D__psi0R[0]="d_x("psi0R","")";\n"\
    "d_D__psi0R[1]="d_y("psi0R","")";\n"\
    "d_D__psi0R[2]="d_z("psi0R","")";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a psi_0i
  #define COMPUTE__d_D__psi0I\
    S_REAL" d_D__psi0I[3];\n"\
    "d_D__psi0I[0]="d_x("psi0I","")";\n"\
    "d_D__psi0I[1]="d_y("psi0I","")";\n"\
    "d_D__psi0I[2]="d_z("psi0I","")";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a psi_1r
  #define COMPUTE__d_D__psi1R\
    S_REAL" d_D__psi1R[3];\n"\
    "d_D__psi1R[0]="d_x("psi1R","")";\n"\
    "d_D__psi1R[1]="d_y("psi1R","")";\n"\
    "d_D__psi1R[2]="d_z("psi1R","")";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a psi_1i
  #define COMPUTE__d_D__psi1I\
    S_REAL" d_D__psi1I[3];\n"\
    "d_D__psi1I[0]="d_x("psi1I","")";\n"\
    "d_D__psi1I[1]="d_y("psi1I","")";\n"\
    "d_D__psi1I[2]="d_z("psi1I","")";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a psi_2r
  #define COMPUTE__d_D__psi2R\
    S_REAL" d_D__psi2R[3];\n"\
    "d_D__psi2R[0]="d_x("psi2R","")";\n"\
    "d_D__psi2R[1]="d_y("psi2R","")";\n"\
    "d_D__psi2R[2]="d_z("psi2R","")";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a psi_2i
  #define COMPUTE__d_D__psi2I\
    S_REAL" d_D__psi2I[3];\n"\
    "d_D__psi2I[0]="d_x("psi2I","")";\n"\
    "d_D__psi2I[1]="d_y("psi2I","")";\n"\
    "d_D__psi2I[2]="d_z("psi2I","")";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a psi_pr
  #define COMPUTE__d_D__psiPR\
    S_REAL" d_D__psiPR[3];\n"\
    "d_D__psiPR[0]="d_x("psiPR","")";\n"\
    "d_D__psiPR[1]="d_y("psiPR","")";\n"\
    "d_D__psiPR[2]="d_z("psiPR","")";\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a psi_pi
  #define COMPUTE__d_D__psiPI\
    S_REAL" d_D__psiPI[3];\n"\
    "d_D__psiPI[0]="d_x("psiPI","")";\n"\
    "d_D__psiPI[1]="d_y("psiPI","")";\n"\
    "d_D__psiPI[2]="d_z("psiPI","")";\n"

  //###################################################################################################################################################################################################

    //compute d_ab alpha (implemented for real and complex case)
  #define	COMPUTE__d_DD__alpha\
    S_REAL_OR_COMPLEX" d_DD__alpha[3][3];\n"\
    "d_DD__alpha[0][0]="d_xx("alpha","")";\n"\
    "d_DD__alpha[1][1]="d_yy("alpha","")";\n"\
    "d_DD__alpha[2][2]="d_zz("alpha","")";\n"\
    "d_DD__alpha[0][1]="d_xy("alpha","")";\n"\
    "d_DD__alpha[0][2]="d_xz("alpha","")";\n"\
    "d_DD__alpha[1][2]="d_yz("alpha","")";\n"\
    "d_DD__alpha[1][0]=d_DD__alpha[0][1];\n"\
    "d_DD__alpha[2][0]=d_DD__alpha[0][2];\n"\
    "d_DD__alpha[2][1]=d_DD__alpha[1][2];\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_ab beta^c (implemented for real and complex case)
  #define	COMPUTE__d_DD__beta_U\
    S_REAL_OR_COMPLEX" d_DD__beta_U[3][3][3];\n"\
    "d_DD__beta_U[0][0][0]="d_xx("beta_U",CX)";\n"\
    "d_DD__beta_U[0][0][1]="d_xx("beta_U",CY)";\n"\
    "d_DD__beta_U[0][0][2]="d_xx("beta_U",CZ)";\n"\
    "d_DD__beta_U[1][1][0]="d_yy("beta_U",CX)";\n"\
    "d_DD__beta_U[1][1][1]="d_yy("beta_U",CY)";\n"\
    "d_DD__beta_U[1][1][2]="d_yy("beta_U",CZ)";\n"\
    "d_DD__beta_U[2][2][0]="d_zz("beta_U",CX)";\n"\
    "d_DD__beta_U[2][2][1]="d_zz("beta_U",CY)";\n"\
    "d_DD__beta_U[2][2][2]="d_zz("beta_U",CZ)";\n"\
    "d_DD__beta_U[0][1][0]="d_xy("beta_U",CX)";\n"\
    "d_DD__beta_U[0][1][1]="d_xy("beta_U",CY)";\n"\
    "d_DD__beta_U[0][1][2]="d_xy("beta_U",CZ)";\n"\
    "d_DD__beta_U[0][2][0]="d_xz("beta_U",CX)";\n"\
    "d_DD__beta_U[0][2][1]="d_xz("beta_U",CY)";\n"\
    "d_DD__beta_U[0][2][2]="d_xz("beta_U",CZ)";\n"\
    "d_DD__beta_U[1][2][0]="d_yz("beta_U",CX)";\n"\
    "d_DD__beta_U[1][2][1]="d_yz("beta_U",CY)";\n"\
    "d_DD__beta_U[1][2][2]="d_yz("beta_U",CZ)";\n"\
    "d_DD__beta_U[1][0][0]=d_DD__beta_U[0][1][0];\n"\
    "d_DD__beta_U[1][0][1]=d_DD__beta_U[0][1][1];\n"\
    "d_DD__beta_U[1][0][2]=d_DD__beta_U[0][1][2];\n"\
    "d_DD__beta_U[2][0][0]=d_DD__beta_U[0][2][0];\n"\
    "d_DD__beta_U[2][0][1]=d_DD__beta_U[0][2][1];\n"\
    "d_DD__beta_U[2][0][2]=d_DD__beta_U[0][2][2];\n"\
    "d_DD__beta_U[2][1][0]=d_DD__beta_U[1][2][0];\n"\
    "d_DD__beta_U[2][1][1]=d_DD__beta_U[1][2][1];\n"\
    "d_DD__beta_U[2][1][2]=d_DD__beta_U[1][2][2];\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_ab B (implemented for real and complex case)
  #define	COMPUTE__d_DD__B\
    S_REAL_OR_COMPLEX" d_DD__B[3][3];\n"\
    "d_DD__B[0][0]="d_xx("B","")";\n"\
    "d_DD__B[1][1]="d_yy("B","")";\n"\
    "d_DD__B[2][2]="d_zz("B","")";\n"\
    "d_DD__B[0][1]="d_xy("B","")";\n"\
    "d_DD__B[0][2]="d_xz("B","")";\n"\
    "d_DD__B[1][2]="d_yz("B","")";\n"\
    "d_DD__B[1][0]=d_DD__B[0][1];\n"\
    "d_DD__B[2][0]=d_DD__B[0][2];\n"\
    "d_DD__B[2][1]=d_DD__B[1][2];\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_ab gammaBar_cd (implemented for real and complex case)
  #define COMPUTE__d_DD__gammaBar_DD\
    S_REAL_OR_COMPLEX" d_DD__gammaBar_DD[3][3][3][3];\n"\
    "d_DD__gammaBar_DD[0][0][0][0]="d_xx("gammaBar_xx","")";\n"\
    "d_DD__gammaBar_DD[0][0][1][1]="d_xx("gammaBar_yy","")";\n"\
    "d_DD__gammaBar_DD[0][0][2][2]="d_xx("gammaBar_zz","")";\n"\
    "d_DD__gammaBar_DD[0][0][0][1]="d_xx("gammaBar_xy","")";\n"\
    "d_DD__gammaBar_DD[0][0][0][2]="d_xx("gammaBar_xz","")";\n"\
    "d_DD__gammaBar_DD[0][0][1][2]="d_xx("gammaBar_yz","")";\n"\
    "d_DD__gammaBar_DD[1][1][0][0]="d_yy("gammaBar_xx","")";\n"\
    "d_DD__gammaBar_DD[1][1][1][1]="d_yy("gammaBar_yy","")";\n"\
    "d_DD__gammaBar_DD[1][1][2][2]="d_yy("gammaBar_zz","")";\n"\
    "d_DD__gammaBar_DD[1][1][0][1]="d_yy("gammaBar_xy","")";\n"\
    "d_DD__gammaBar_DD[1][1][0][2]="d_yy("gammaBar_xz","")";\n"\
    "d_DD__gammaBar_DD[1][1][1][2]="d_yy("gammaBar_yz","")";\n"\
    "d_DD__gammaBar_DD[2][2][0][0]="d_zz("gammaBar_xx","")";\n"\
    "d_DD__gammaBar_DD[2][2][1][1]="d_zz("gammaBar_yy","")";\n"\
    "d_DD__gammaBar_DD[2][2][2][2]="d_zz("gammaBar_zz","")";\n"\
    "d_DD__gammaBar_DD[2][2][0][1]="d_zz("gammaBar_xy","")";\n"\
    "d_DD__gammaBar_DD[2][2][0][2]="d_zz("gammaBar_xz","")";\n"\
    "d_DD__gammaBar_DD[2][2][1][2]="d_zz("gammaBar_yz","")";\n"\
    "d_DD__gammaBar_DD[0][1][0][0]="d_xy("gammaBar_xx","")";\n"\
    "d_DD__gammaBar_DD[0][1][1][1]="d_xy("gammaBar_yy","")";\n"\
    "d_DD__gammaBar_DD[0][1][2][2]="d_xy("gammaBar_zz","")";\n"\
    "d_DD__gammaBar_DD[0][1][0][1]="d_xy("gammaBar_xy","")";\n"\
    "d_DD__gammaBar_DD[0][1][0][2]="d_xy("gammaBar_xz","")";\n"\
    "d_DD__gammaBar_DD[0][1][1][2]="d_xy("gammaBar_yz","")";\n"\
    "d_DD__gammaBar_DD[0][2][0][0]="d_xz("gammaBar_xx","")";\n"\
    "d_DD__gammaBar_DD[0][2][1][1]="d_xz("gammaBar_yy","")";\n"\
    "d_DD__gammaBar_DD[0][2][2][2]="d_xz("gammaBar_zz","")";\n"\
    "d_DD__gammaBar_DD[0][2][0][1]="d_xz("gammaBar_xy","")";\n"\
    "d_DD__gammaBar_DD[0][2][0][2]="d_xz("gammaBar_xz","")";\n"\
    "d_DD__gammaBar_DD[0][2][1][2]="d_xz("gammaBar_yz","")";\n"\
    "d_DD__gammaBar_DD[1][2][0][0]="d_yz("gammaBar_xx","")";\n"\
    "d_DD__gammaBar_DD[1][2][1][1]="d_yz("gammaBar_yy","")";\n"\
    "d_DD__gammaBar_DD[1][2][2][2]="d_yz("gammaBar_zz","")";\n"\
    "d_DD__gammaBar_DD[1][2][0][1]="d_yz("gammaBar_xy","")";\n"\
    "d_DD__gammaBar_DD[1][2][0][2]="d_yz("gammaBar_xz","")";\n"\
    "d_DD__gammaBar_DD[1][2][1][2]="d_yz("gammaBar_yz","")";\n"\
    "d_DD__gammaBar_DD[1][0][0][0]=d_DD__gammaBar_DD[0][1][0][0];\n"\
    "d_DD__gammaBar_DD[1][0][1][1]=d_DD__gammaBar_DD[0][1][1][1];\n"\
    "d_DD__gammaBar_DD[1][0][2][2]=d_DD__gammaBar_DD[0][1][2][2];\n"\
    "d_DD__gammaBar_DD[1][0][0][1]=d_DD__gammaBar_DD[0][1][0][1];\n"\
    "d_DD__gammaBar_DD[1][0][0][2]=d_DD__gammaBar_DD[0][1][0][2];\n"\
    "d_DD__gammaBar_DD[1][0][1][2]=d_DD__gammaBar_DD[0][1][1][2];\n"\
    "d_DD__gammaBar_DD[2][0][0][0]=d_DD__gammaBar_DD[0][2][0][0];\n"\
    "d_DD__gammaBar_DD[2][0][1][1]=d_DD__gammaBar_DD[0][2][1][1];\n"\
    "d_DD__gammaBar_DD[2][0][2][2]=d_DD__gammaBar_DD[0][2][2][2];\n"\
    "d_DD__gammaBar_DD[2][0][0][1]=d_DD__gammaBar_DD[0][2][0][1];\n"\
    "d_DD__gammaBar_DD[2][0][0][2]=d_DD__gammaBar_DD[0][2][0][2];\n"\
    "d_DD__gammaBar_DD[2][0][1][2]=d_DD__gammaBar_DD[0][2][1][2];\n"\
    "d_DD__gammaBar_DD[2][1][0][0]=d_DD__gammaBar_DD[1][2][0][0];\n"\
    "d_DD__gammaBar_DD[2][1][1][1]=d_DD__gammaBar_DD[1][2][1][1];\n"\
    "d_DD__gammaBar_DD[2][1][2][2]=d_DD__gammaBar_DD[1][2][2][2];\n"\
    "d_DD__gammaBar_DD[2][1][0][1]=d_DD__gammaBar_DD[1][2][0][1];\n"\
    "d_DD__gammaBar_DD[2][1][0][2]=d_DD__gammaBar_DD[1][2][0][2];\n"\
    "d_DD__gammaBar_DD[2][1][1][2]=d_DD__gammaBar_DD[1][2][1][2];\n"\
    "d_DD__gammaBar_DD[0][0][1][0]=d_DD__gammaBar_DD[0][0][0][1];\n"\
    "d_DD__gammaBar_DD[0][0][2][0]=d_DD__gammaBar_DD[0][0][0][2];\n"\
    "d_DD__gammaBar_DD[0][0][2][1]=d_DD__gammaBar_DD[0][0][1][2];\n"\
    "d_DD__gammaBar_DD[1][1][1][0]=d_DD__gammaBar_DD[1][1][0][1];\n"\
    "d_DD__gammaBar_DD[1][1][2][0]=d_DD__gammaBar_DD[1][1][0][2];\n"\
    "d_DD__gammaBar_DD[1][1][2][1]=d_DD__gammaBar_DD[1][1][1][2];\n"\
    "d_DD__gammaBar_DD[2][2][1][0]=d_DD__gammaBar_DD[2][2][0][1];\n"\
    "d_DD__gammaBar_DD[2][2][2][0]=d_DD__gammaBar_DD[2][2][0][2];\n"\
    "d_DD__gammaBar_DD[2][2][2][1]=d_DD__gammaBar_DD[2][2][1][2];\n"\
    "d_DD__gammaBar_DD[0][1][1][0]=d_DD__gammaBar_DD[0][1][0][1];\n"\
    "d_DD__gammaBar_DD[0][1][2][0]=d_DD__gammaBar_DD[0][1][0][2];\n"\
    "d_DD__gammaBar_DD[0][1][2][1]=d_DD__gammaBar_DD[0][1][1][2];\n"\
    "d_DD__gammaBar_DD[0][2][1][0]=d_DD__gammaBar_DD[0][2][0][1];\n"\
    "d_DD__gammaBar_DD[0][2][2][0]=d_DD__gammaBar_DD[0][2][0][2];\n"\
    "d_DD__gammaBar_DD[0][2][2][1]=d_DD__gammaBar_DD[0][2][1][2];\n"\
    "d_DD__gammaBar_DD[1][2][1][0]=d_DD__gammaBar_DD[1][2][0][1];\n"\
    "d_DD__gammaBar_DD[1][2][2][0]=d_DD__gammaBar_DD[1][2][0][2];\n"\
    "d_DD__gammaBar_DD[1][2][2][1]=d_DD__gammaBar_DD[1][2][1][2];\n"\
    "d_DD__gammaBar_DD[1][0][1][0]=d_DD__gammaBar_DD[1][0][0][1];\n"\
    "d_DD__gammaBar_DD[1][0][2][0]=d_DD__gammaBar_DD[1][0][0][2];\n"\
    "d_DD__gammaBar_DD[1][0][2][1]=d_DD__gammaBar_DD[1][0][1][2];\n"\
    "d_DD__gammaBar_DD[2][0][1][0]=d_DD__gammaBar_DD[2][0][0][1];\n"\
    "d_DD__gammaBar_DD[2][0][2][0]=d_DD__gammaBar_DD[2][0][0][2];\n"\
    "d_DD__gammaBar_DD[2][0][2][1]=d_DD__gammaBar_DD[2][0][1][2];\n"\
    "d_DD__gammaBar_DD[2][1][1][0]=d_DD__gammaBar_DD[2][1][0][1];\n"\
    "d_DD__gammaBar_DD[2][1][2][0]=d_DD__gammaBar_DD[2][1][0][2];\n"\
    "d_DD__gammaBar_DD[2][1][2][1]=d_DD__gammaBar_DD[2][1][1][2];\n"

  //###################################################################################################################################################################################################

    //compute d_a lhs without trespassing the grid boundaries (implemented for real and complex case)
  #ifndef YS
    #define COMPUTE__d_D__lhs__UNTRESPASSING\
      S_REAL_OR_COMPLEX" d_D__lhs;\n"\
      "if      (gPosition==0      ) d_D__lhs=(lhs[gXP1     ]-lhs[gPosition])*i2DA*2;\n"\
      "else if (gPosition==sizeX-1) d_D__lhs=(lhs[gPosition]-lhs[gXM1     ])*i2DA*2;\n"\
      "else									        d_D__lhs=(lhs[gXP1     ]-lhs[gXM1     ])*i2DA  ;\n"
  #else
    #define COMPUTE__d_D__lhs__UNTRESPASSING\
      S_REAL_OR_COMPLEX" d_D__lhs[3];\n"\
      "if      (gX==0      ) d_D__lhs[0]=(lhs[gXP1YZ   ]-lhs[gPosition])*i2DA.x*2;\n"\
      "else if (gX==sizeX-1) d_D__lhs[0]=(lhs[gPosition]-lhs[gXM1YZ   ])*i2DA.x*2;\n"\
      "else									 d_D__lhs[0]=(lhs[gXP1YZ   ]-lhs[gXM1YZ   ])*i2DA.x  ;\n"\
      "if      (gY==0      ) d_D__lhs[1]=(lhs[gXYP1Z   ]-lhs[gPosition])*i2DA.y*2;\n"\
      "else if (gY==sizeY-1) d_D__lhs[1]=(lhs[gPosition]-lhs[gXYM1Z   ])*i2DA.y*2;\n"\
      "else									 d_D__lhs[1]=(lhs[gXYP1Z   ]-lhs[gXYM1Z   ])*i2DA.y  ;\n"\
      "if      (gZ==0      ) d_D__lhs[2]=(lhs[gXYZP1   ]-lhs[gPosition])*i2DA.z*2;\n"\
      "else if (gZ==sizeZ-1) d_D__lhs[2]=(lhs[gPosition]-lhs[gXYZM1   ])*i2DA.z*2;\n"\
      "else									 d_D__lhs[2]=(lhs[gXYZP1   ]-lhs[gXYZM1   ])*i2DA.z  ;\n"
  #endif

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a lhs_b without trespassing the grid boundaries (implemented for real and complex case)
  #define COMPUTE__d_D__lhs_D__UNTRESPASSING\
    S_REAL_OR_COMPLEX" d_D__lhs_D[3][3];\n"\
    "if (gX==0)\n"\
    "{\n"\
    "  d_D__lhs_D[0][0]=(lhs_x[gXP1YZ   ]-lhs_x[gPosition])*i2DA.x*2;\n"\
    "  d_D__lhs_D[0][1]=(lhs_y[gXP1YZ   ]-lhs_y[gPosition])*i2DA.x*2;\n"\
    "  d_D__lhs_D[0][2]=(lhs_z[gXP1YZ   ]-lhs_z[gPosition])*i2DA.x*2;\n"\
    "}\n"\
    "else if (gX==sizeX-1)\n"\
    "{\n"\
    "  d_D__lhs_D[0][0]=(lhs_x[gPosition]-lhs_x[gXM1YZ   ])*i2DA.x*2;\n"\
    "  d_D__lhs_D[0][1]=(lhs_y[gPosition]-lhs_y[gXM1YZ   ])*i2DA.x*2;\n"\
    "  d_D__lhs_D[0][2]=(lhs_z[gPosition]-lhs_z[gXM1YZ   ])*i2DA.x*2;\n"\
    "}\n"\
    "else\n"\
    "{\n"\
    "  d_D__lhs_D[0][0]=(lhs_x[gXP1YZ   ]-lhs_x[gXM1YZ   ])*i2DA.x  ;\n"\
    "  d_D__lhs_D[0][1]=(lhs_y[gXP1YZ   ]-lhs_y[gXM1YZ   ])*i2DA.x  ;\n"\
    "  d_D__lhs_D[0][2]=(lhs_z[gXP1YZ   ]-lhs_z[gXM1YZ   ])*i2DA.x  ;\n"\
    "}\n"\
    "if (gY==0)\n"\
    "{\n"\
    "  d_D__lhs_D[1][0]=(lhs_x[gXYP1Z   ]-lhs_x[gPosition])*i2DA.y*2;\n"\
    "  d_D__lhs_D[1][1]=(lhs_y[gXYP1Z   ]-lhs_y[gPosition])*i2DA.y*2;\n"\
    "  d_D__lhs_D[1][2]=(lhs_z[gXYP1Z   ]-lhs_z[gPosition])*i2DA.y*2;\n"\
    "}\n"\
    "else if (gY==sizeY-1)\n"\
    "{\n"\
    "  d_D__lhs_D[1][0]=(lhs_x[gPosition]-lhs_x[gXYM1Z   ])*i2DA.y*2;\n"\
    "  d_D__lhs_D[1][1]=(lhs_y[gPosition]-lhs_y[gXYM1Z   ])*i2DA.y*2;\n"\
    "  d_D__lhs_D[1][2]=(lhs_z[gPosition]-lhs_z[gXYM1Z   ])*i2DA.y*2;\n"\
    "}\n"\
    "else\n"\
    "{\n"\
    "  d_D__lhs_D[1][0]=(lhs_x[gXYP1Z   ]-lhs_x[gXYM1Z   ])*i2DA.y  ;\n"\
    "  d_D__lhs_D[1][1]=(lhs_y[gXYP1Z   ]-lhs_y[gXYM1Z   ])*i2DA.y  ;\n"\
    "  d_D__lhs_D[1][2]=(lhs_z[gXYP1Z   ]-lhs_z[gXYM1Z   ])*i2DA.y  ;\n"\
    "}\n"\
    "if (gZ==0)\n"\
    "{\n"\
    "  d_D__lhs_D[2][0]=(lhs_x[gXYZP1   ]-lhs_x[gPosition])*i2DA.z*2;\n"\
    "  d_D__lhs_D[2][1]=(lhs_y[gXYZP1   ]-lhs_y[gPosition])*i2DA.z*2;\n"\
    "  d_D__lhs_D[2][2]=(lhs_z[gXYZP1   ]-lhs_z[gPosition])*i2DA.z*2;\n"\
    "}\n"\
    "else if (gZ==sizeZ-1)\n"\
    "{\n"\
    "  d_D__lhs_D[2][0]=(lhs_x[gPosition]-lhs_x[gXYZM1   ])*i2DA.z*2;\n"\
    "  d_D__lhs_D[2][1]=(lhs_y[gPosition]-lhs_y[gXYZM1   ])*i2DA.z*2;\n"\
    "  d_D__lhs_D[2][2]=(lhs_z[gPosition]-lhs_z[gXYZM1   ])*i2DA.z*2;\n"\
    "}\n"\
    "else\n"\
    "{\n"\
    "  d_D__lhs_D[2][0]=(lhs_x[gXYZP1   ]-lhs_x[gXYZM1   ])*i2DA.z  ;\n"\
    "  d_D__lhs_D[2][1]=(lhs_y[gXYZP1   ]-lhs_y[gXYZM1   ])*i2DA.z  ;\n"\
    "  d_D__lhs_D[2][2]=(lhs_z[gXYZP1   ]-lhs_z[gXYZM1   ])*i2DA.z  ;\n"\
    "}\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a lhs^b without trespassing the grid boundaries (implemented for real and complex case)
  #define COMPUTE__d_D__lhs_U__UNTRESPASSING\
    S_REAL_OR_COMPLEX" d_D__lhs_U[3][3];\n"\
    "if (gX==0)\n"\
    "{\n"\
    "  d_D__lhs_U[0][0]=(lhs_X[gXP1YZ   ]-lhs_X[gPosition])*i2DA.x*2;\n"\
    "  d_D__lhs_U[0][1]=(lhs_Y[gXP1YZ   ]-lhs_Y[gPosition])*i2DA.x*2;\n"\
    "  d_D__lhs_U[0][2]=(lhs_Z[gXP1YZ   ]-lhs_Z[gPosition])*i2DA.x*2;\n"\
    "}\n"\
    "else if (gX==sizeX-1)\n"\
    "{\n"\
    "  d_D__lhs_U[0][0]=(lhs_X[gPosition]-lhs_X[gXM1YZ   ])*i2DA.x*2;\n"\
    "  d_D__lhs_U[0][1]=(lhs_Y[gPosition]-lhs_Y[gXM1YZ   ])*i2DA.x*2;\n"\
    "  d_D__lhs_U[0][2]=(lhs_Z[gPosition]-lhs_Z[gXM1YZ   ])*i2DA.x*2;\n"\
    "}\n"\
    "else\n"\
    "{\n"\
    "  d_D__lhs_U[0][0]=(lhs_X[gXP1YZ   ]-lhs_X[gXM1YZ   ])*i2DA.x  ;\n"\
    "  d_D__lhs_U[0][1]=(lhs_Y[gXP1YZ   ]-lhs_Y[gXM1YZ   ])*i2DA.x  ;\n"\
    "  d_D__lhs_U[0][2]=(lhs_Z[gXP1YZ   ]-lhs_Z[gXM1YZ   ])*i2DA.x  ;\n"\
    "}\n"\
    "if (gY==0)\n"\
    "{\n"\
    "  d_D__lhs_U[1][0]=(lhs_X[gXYP1Z   ]-lhs_X[gPosition])*i2DA.y*2;\n"\
    "  d_D__lhs_U[1][1]=(lhs_Y[gXYP1Z   ]-lhs_Y[gPosition])*i2DA.y*2;\n"\
    "  d_D__lhs_U[1][2]=(lhs_Z[gXYP1Z   ]-lhs_Z[gPosition])*i2DA.y*2;\n"\
    "}\n"\
    "else if (gY==sizeY-1)\n"\
    "{\n"\
    "  d_D__lhs_U[1][0]=(lhs_X[gPosition]-lhs_X[gXYM1Z   ])*i2DA.y*2;\n"\
    "  d_D__lhs_U[1][1]=(lhs_Y[gPosition]-lhs_Y[gXYM1Z   ])*i2DA.y*2;\n"\
    "  d_D__lhs_U[1][2]=(lhs_Z[gPosition]-lhs_Z[gXYM1Z   ])*i2DA.y*2;\n"\
    "}\n"\
    "else\n"\
    "{\n"\
    "  d_D__lhs_U[1][0]=(lhs_X[gXYP1Z   ]-lhs_X[gXYM1Z   ])*i2DA.y  ;\n"\
    "  d_D__lhs_U[1][1]=(lhs_Y[gXYP1Z   ]-lhs_Y[gXYM1Z   ])*i2DA.y  ;\n"\
    "  d_D__lhs_U[1][2]=(lhs_Z[gXYP1Z   ]-lhs_Z[gXYM1Z   ])*i2DA.y  ;\n"\
    "}\n"\
    "if (gZ==0)\n"\
    "{\n"\
    "  d_D__lhs_U[2][0]=(lhs_X[gXYZP1   ]-lhs_X[gPosition])*i2DA.z*2;\n"\
    "  d_D__lhs_U[2][1]=(lhs_Y[gXYZP1   ]-lhs_Y[gPosition])*i2DA.z*2;\n"\
    "  d_D__lhs_U[2][2]=(lhs_Z[gXYZP1   ]-lhs_Z[gPosition])*i2DA.z*2;\n"\
    "}\n"\
    "else if (gZ==sizeZ-1)\n"\
    "{\n"\
    "  d_D__lhs_U[2][0]=(lhs_X[gPosition]-lhs_X[gXYZM1   ])*i2DA.z*2;\n"\
    "  d_D__lhs_U[2][1]=(lhs_Y[gPosition]-lhs_Y[gXYZM1   ])*i2DA.z*2;\n"\
    "  d_D__lhs_U[2][2]=(lhs_Z[gPosition]-lhs_Z[gXYZM1   ])*i2DA.z*2;\n"\
    "}\n"\
    "else\n"\
    "{\n"\
    "  d_D__lhs_U[2][0]=(lhs_X[gXYZP1   ]-lhs_X[gXYZM1   ])*i2DA.z  ;\n"\
    "  d_D__lhs_U[2][1]=(lhs_Y[gXYZP1   ]-lhs_Y[gXYZM1   ])*i2DA.z  ;\n"\
    "  d_D__lhs_U[2][2]=(lhs_Z[gXYZP1   ]-lhs_Z[gXYZM1   ])*i2DA.z  ;\n"\
    "}\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute d_a lhs_bc without trespassing the grid boundaries
  #define COMPUTE__d_D__lhs_DD__UNTRESPASSING\
    S_REAL" d_D__lhs_DD[3][3][3];\n"\
    "if (gX==0)\n"\
    "{\n"\
    "  d_D__lhs_DD[0][0][0]=(lhs_xx[gXP1YZ   ]-lhs_xx[gPosition])*i2DA.x*2;\n"\
    "  d_D__lhs_DD[0][1][1]=(lhs_yy[gXP1YZ   ]-lhs_yy[gPosition])*i2DA.x*2;\n"\
    "  d_D__lhs_DD[0][2][2]=(lhs_zz[gXP1YZ   ]-lhs_zz[gPosition])*i2DA.x*2;\n"\
    "  d_D__lhs_DD[0][0][1]=(lhs_xy[gXP1YZ   ]-lhs_xy[gPosition])*i2DA.x*2;\n"\
    "  d_D__lhs_DD[0][0][2]=(lhs_xz[gXP1YZ   ]-lhs_xz[gPosition])*i2DA.x*2;\n"\
    "  d_D__lhs_DD[0][1][2]=(lhs_yz[gXP1YZ   ]-lhs_yz[gPosition])*i2DA.x*2;\n"\
    "}\n"\
    "else if (gX==sizeX-1)\n"\
    "{\n"\
    "  d_D__lhs_DD[0][0][0]=(lhs_xx[gPosition]-lhs_xx[gXM1YZ   ])*i2DA.x*2;\n"\
    "  d_D__lhs_DD[0][1][1]=(lhs_yy[gPosition]-lhs_yy[gXM1YZ   ])*i2DA.x*2;\n"\
    "  d_D__lhs_DD[0][2][2]=(lhs_zz[gPosition]-lhs_zz[gXM1YZ   ])*i2DA.x*2;\n"\
    "  d_D__lhs_DD[0][0][1]=(lhs_xy[gPosition]-lhs_xy[gXM1YZ   ])*i2DA.x*2;\n"\
    "  d_D__lhs_DD[0][0][2]=(lhs_xz[gPosition]-lhs_xz[gXM1YZ   ])*i2DA.x*2;\n"\
    "  d_D__lhs_DD[0][1][2]=(lhs_yz[gPosition]-lhs_yz[gXM1YZ   ])*i2DA.x*2;\n"\
    "}\n"\
    "else\n"\
    "{\n"\
    "  d_D__lhs_DD[0][0][0]=(lhs_xx[gXP1YZ   ]-lhs_xx[gXM1YZ   ])*i2DA.x  ;\n"\
    "  d_D__lhs_DD[0][1][1]=(lhs_yy[gXP1YZ   ]-lhs_yy[gXM1YZ   ])*i2DA.x  ;\n"\
    "  d_D__lhs_DD[0][2][2]=(lhs_zz[gXP1YZ   ]-lhs_zz[gXM1YZ   ])*i2DA.x  ;\n"\
    "  d_D__lhs_DD[0][0][1]=(lhs_xy[gXP1YZ   ]-lhs_xy[gXM1YZ   ])*i2DA.x  ;\n"\
    "  d_D__lhs_DD[0][0][2]=(lhs_xz[gXP1YZ   ]-lhs_xz[gXM1YZ   ])*i2DA.x  ;\n"\
    "  d_D__lhs_DD[0][1][2]=(lhs_yz[gXP1YZ   ]-lhs_yz[gXM1YZ   ])*i2DA.x  ;\n"\
    "}\n"\
    "if (gY==0)\n"\
    "{\n"\
    "  d_D__lhs_DD[1][0][0]=(lhs_xx[gXYP1Z   ]-lhs_xx[gPosition])*i2DA.y*2;\n"\
    "  d_D__lhs_DD[1][1][1]=(lhs_yy[gXYP1Z   ]-lhs_yy[gPosition])*i2DA.y*2;\n"\
    "  d_D__lhs_DD[1][2][2]=(lhs_zz[gXYP1Z   ]-lhs_zz[gPosition])*i2DA.y*2;\n"\
    "  d_D__lhs_DD[1][0][1]=(lhs_xy[gXYP1Z   ]-lhs_xy[gPosition])*i2DA.y*2;\n"\
    "  d_D__lhs_DD[1][0][2]=(lhs_xz[gXYP1Z   ]-lhs_xz[gPosition])*i2DA.y*2;\n"\
    "  d_D__lhs_DD[1][1][2]=(lhs_yz[gXYP1Z   ]-lhs_yz[gPosition])*i2DA.y*2;\n"\
    "}\n"\
    "else if (gY==sizeY-1)\n"\
    "{\n"\
    "  d_D__lhs_DD[1][0][0]=(lhs_xx[gPosition]-lhs_xx[gXYM1Z   ])*i2DA.y*2;\n"\
    "  d_D__lhs_DD[1][1][1]=(lhs_yy[gPosition]-lhs_yy[gXYM1Z   ])*i2DA.y*2;\n"\
    "  d_D__lhs_DD[1][2][2]=(lhs_zz[gPosition]-lhs_zz[gXYM1Z   ])*i2DA.y*2;\n"\
    "  d_D__lhs_DD[1][0][1]=(lhs_xy[gPosition]-lhs_xy[gXYM1Z   ])*i2DA.y*2;\n"\
    "  d_D__lhs_DD[1][0][2]=(lhs_xz[gPosition]-lhs_xz[gXYM1Z   ])*i2DA.y*2;\n"\
    "  d_D__lhs_DD[1][1][2]=(lhs_yz[gPosition]-lhs_yz[gXYM1Z   ])*i2DA.y*2;\n"\
    "}\n"\
    "else\n"\
    "{\n"\
    "  d_D__lhs_DD[1][0][0]=(lhs_xx[gXYP1Z   ]-lhs_xx[gXYM1Z   ])*i2DA.y  ;\n"\
    "  d_D__lhs_DD[1][1][1]=(lhs_yy[gXYP1Z   ]-lhs_yy[gXYM1Z   ])*i2DA.y  ;\n"\
    "  d_D__lhs_DD[1][2][2]=(lhs_zz[gXYP1Z   ]-lhs_zz[gXYM1Z   ])*i2DA.y  ;\n"\
    "  d_D__lhs_DD[1][0][1]=(lhs_xy[gXYP1Z   ]-lhs_xy[gXYM1Z   ])*i2DA.y  ;\n"\
    "  d_D__lhs_DD[1][0][2]=(lhs_xz[gXYP1Z   ]-lhs_xz[gXYM1Z   ])*i2DA.y  ;\n"\
    "  d_D__lhs_DD[1][1][2]=(lhs_yz[gXYP1Z   ]-lhs_yz[gXYM1Z   ])*i2DA.y  ;\n"\
    "}\n"\
    "if (gZ==0)\n"\
    "{\n"\
    "  d_D__lhs_DD[2][0][0]=(lhs_xx[gXYZP1   ]-lhs_xx[gPosition])*i2DA.z*2;\n"\
    "  d_D__lhs_DD[2][1][1]=(lhs_yy[gXYZP1   ]-lhs_yy[gPosition])*i2DA.z*2;\n"\
    "  d_D__lhs_DD[2][2][2]=(lhs_zz[gXYZP1   ]-lhs_zz[gPosition])*i2DA.z*2;\n"\
    "  d_D__lhs_DD[2][0][1]=(lhs_xy[gXYZP1   ]-lhs_xy[gPosition])*i2DA.z*2;\n"\
    "  d_D__lhs_DD[2][0][2]=(lhs_xz[gXYZP1   ]-lhs_xz[gPosition])*i2DA.z*2;\n"\
    "  d_D__lhs_DD[2][1][2]=(lhs_yz[gXYZP1   ]-lhs_yz[gPosition])*i2DA.z*2;\n"\
    "}\n"\
    "else if (gZ==sizeZ-1)\n"\
    "{\n"\
    "  d_D__lhs_DD[2][0][0]=(lhs_xx[gPosition]-lhs_xx[gXYZM1   ])*i2DA.z*2;\n"\
    "  d_D__lhs_DD[2][1][1]=(lhs_yy[gPosition]-lhs_yy[gXYZM1   ])*i2DA.z*2;\n"\
    "  d_D__lhs_DD[2][2][2]=(lhs_zz[gPosition]-lhs_zz[gXYZM1   ])*i2DA.z*2;\n"\
    "  d_D__lhs_DD[2][0][1]=(lhs_xy[gPosition]-lhs_xy[gXYZM1   ])*i2DA.z*2;\n"\
    "  d_D__lhs_DD[2][0][2]=(lhs_xz[gPosition]-lhs_xz[gXYZM1   ])*i2DA.z*2;\n"\
    "  d_D__lhs_DD[2][1][2]=(lhs_yz[gPosition]-lhs_yz[gXYZM1   ])*i2DA.z*2;\n"\
    "}\n"\
    "else\n"\
    "{\n"\
    "  d_D__lhs_DD[2][0][0]=(lhs_xx[gXYZP1   ]-lhs_xx[gXYZM1   ])*i2DA.z  ;\n"\
    "  d_D__lhs_DD[2][1][1]=(lhs_yy[gXYZP1   ]-lhs_yy[gXYZM1   ])*i2DA.z  ;\n"\
    "  d_D__lhs_DD[2][2][2]=(lhs_zz[gXYZP1   ]-lhs_zz[gXYZM1   ])*i2DA.z  ;\n"\
    "  d_D__lhs_DD[2][0][1]=(lhs_xy[gXYZP1   ]-lhs_xy[gXYZM1   ])*i2DA.z  ;\n"\
    "  d_D__lhs_DD[2][0][2]=(lhs_xz[gXYZP1   ]-lhs_xz[gXYZM1   ])*i2DA.z  ;\n"\
    "  d_D__lhs_DD[2][1][2]=(lhs_yz[gXYZP1   ]-lhs_yz[gXYZM1   ])*i2DA.z  ;\n"\
    "}\n"\
    "d_D__lhs_DD[0][1][0]=d_D__lhs_DD[0][0][1];\n"\
    "d_D__lhs_DD[0][2][0]=d_D__lhs_DD[0][0][2];\n"\
    "d_D__lhs_DD[0][2][1]=d_D__lhs_DD[0][1][2];\n"\
    "d_D__lhs_DD[1][1][0]=d_D__lhs_DD[1][0][1];\n"\
    "d_D__lhs_DD[1][2][0]=d_D__lhs_DD[1][0][2];\n"\
    "d_D__lhs_DD[1][2][1]=d_D__lhs_DD[1][1][2];\n"\
    "d_D__lhs_DD[2][1][0]=d_D__lhs_DD[2][0][1];\n"\
    "d_D__lhs_DD[2][2][0]=d_D__lhs_DD[2][0][2];\n"\
    "d_D__lhs_DD[2][2][1]=d_D__lhs_DD[2][1][2];\n"

  //###################################################################################################################################################################################################

    //compute e^(x+iy)
  #define E(X,Y) "exp(" X ")*("S_COMPLEX")(cos(" Y "),sin(" Y "))"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute e^(-8*B) (implemented for real and complex case)
  #ifndef USE_IMAGINARY_PART
    #define COMPUTE__eM8B\
      S_REAL"    eM8B=exp(-8*B[gPosition]);\n"
  #else
    #define COMPUTE__eM8B\
      S_COMPLEX" eM8B="E("-8*B[gPosition].x","-8*B[gPosition].y")";\n"
  #endif

    //compute e^(-6*B) (implemented for real and complex case)
  #ifndef USE_IMAGINARY_PART
    #define COMPUTE__eM6B\
      S_REAL"    eM6B=exp(-6*B[gPosition]);\n"
  #else
    #define COMPUTE__eM6B\
      S_COMPLEX" eM6B="E("-6*B[gPosition].x","-6*B[gPosition].y")";\n"
  #endif

    //compute e^(-4*B) (implemented for real and complex case)
  #ifndef USE_IMAGINARY_PART
    #define COMPUTE__eM4B\
      S_REAL"    eM4B=exp(-4*B[gPosition]);\n"
  #else
    #define COMPUTE__eM4B\
      S_COMPLEX" eM4B="E("-4*B[gPosition].x","-4*B[gPosition].y")";\n"
  #endif

    //compute e^(-2*B) (implemented for real and complex case)
  #ifndef USE_IMAGINARY_PART
    #define COMPUTE__eM2B\
      S_REAL"    eM2B=exp(-2*B[gPosition]);\n"
  #else
    #define COMPUTE__eM2B\
      S_COMPLEX" eM2B="E("-2*B[gPosition].x","-2*B[gPosition].y")";\n"
  #endif

    //compute e^(2*B) (implemented for real and complex case)
  #ifndef USE_IMAGINARY_PART
    #define COMPUTE__e2B\
      S_REAL"    e2B=exp(2*B[gPosition]);\n"
  #else
    #define COMPUTE__e2B\
      S_COMPLEX" e2B="E("2*B[gPosition].x","2*B[gPosition].y")";\n"
  #endif

  //###################################################################################################################################################################################################
  
      /*compute gammaBar, i.e. the determinant of gammaBar_ab, as shown in (@A03.2) (we do not simply assume gammaBar=1 here to take possible constraint violations into account; implemented for real
        and complex case)*/
  #define COMPUTE__gammaBar\
    S_REAL_OR_COMPLEX" gammaBar=∎   gammaBar_xx[gPosition]⋅gammaBar_yy[gPosition]⋅gammaBar_zz[gPosition]\n"\
    "                            +2*gammaBar_xy[gPosition]⋅gammaBar_yz[gPosition]⋅gammaBar_xz[gPosition]\n"\
    "                            -  gammaBar_xx[gPosition]⋅gammaBar_yz[gPosition]⋅gammaBar_yz[gPosition]\n"\
    "                            -  gammaBar_yy[gPosition]⋅gammaBar_xz[gPosition]⋅gammaBar_xz[gPosition]\n"\
    "                            -  gammaBar_zz[gPosition]⋅gammaBar_xy[gPosition]⋅gammaBar_xy[gPosition]∎;\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute gammaBar^ab (includes gammaBar; implemented for real and complex case)
  #define COMPUTE__gammaBar_UU__WITHOUT_ONE\
      /*compute 1/gammaBar*/\
    COMPUTE__gammaBar\
    S_REAL_OR_COMPLEX" i__gammaBar=∎one÷gammaBar∎;\n"\
    \
      /*compute gammaBar^ab, as shown in (@A03.3)*/\
    S_REAL_OR_COMPLEX" gammaBar_UU[3][3];\n"\
    "gammaBar_UU[0][0]=∎i__gammaBar⋅(gammaBar_yy[gPosition]⋅gammaBar_zz[gPosition]-gammaBar_yz[gPosition]⋅gammaBar_yz[gPosition])∎;\n"\
    "gammaBar_UU[1][1]=∎i__gammaBar⋅(gammaBar_xx[gPosition]⋅gammaBar_zz[gPosition]-gammaBar_xz[gPosition]⋅gammaBar_xz[gPosition])∎;\n"\
    "gammaBar_UU[2][2]=∎i__gammaBar⋅(gammaBar_xx[gPosition]⋅gammaBar_yy[gPosition]-gammaBar_xy[gPosition]⋅gammaBar_xy[gPosition])∎;\n"\
    "gammaBar_UU[0][1]=∎i__gammaBar⋅(gammaBar_xz[gPosition]⋅gammaBar_yz[gPosition]-gammaBar_xy[gPosition]⋅gammaBar_zz[gPosition])∎;\n"\
    "gammaBar_UU[0][2]=∎i__gammaBar⋅(gammaBar_xy[gPosition]⋅gammaBar_yz[gPosition]-gammaBar_xz[gPosition]⋅gammaBar_yy[gPosition])∎;\n"\
    "gammaBar_UU[1][2]=∎i__gammaBar⋅(gammaBar_xy[gPosition]⋅gammaBar_xz[gPosition]-gammaBar_xx[gPosition]⋅gammaBar_yz[gPosition])∎;\n"\
    "gammaBar_UU[1][0]=gammaBar_UU[0][1];\n"\
    "gammaBar_UU[2][0]=gammaBar_UU[0][2];\n"\
    "gammaBar_UU[2][1]=gammaBar_UU[1][2];\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute gammaBar^ab (includes one and gammaBar; implemented for real and complex case)
  #define COMPUTE__gammaBar_UU\
    ONE\
    COMPUTE__gammaBar_UU__WITHOUT_ONE

  //###################################################################################################################################################################################################

    //compute a^a=gammaBar^ab A^b (implemented for real and complex case)
  #define	COMPUTE__a_U\
    S_REAL_OR_COMPLEX" a_U[3];\n"\
    "a_U[0]=∎gammaBar_UU[0][0]⋅A_D[gPosition]"CX"+gammaBar_UU[0][1]⋅A_D[gPosition]"CY"+gammaBar_UU[0][2]⋅A_D[gPosition]"CZ"∎;\n"\
    "a_U[1]=∎gammaBar_UU[1][0]⋅A_D[gPosition]"CX"+gammaBar_UU[1][1]⋅A_D[gPosition]"CY"+gammaBar_UU[1][2]⋅A_D[gPosition]"CZ"∎;\n"\
    "a_U[2]=∎gammaBar_UU[2][0]⋅A_D[gPosition]"CX"+gammaBar_UU[2][1]⋅A_D[gPosition]"CY"+gammaBar_UU[2][2]⋅A_D[gPosition]"CZ"∎;\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute E_a=gammaBar_ab E^b
  #define	COMPUTE__E_D\
    S_REAL" E_D[3];\n"\
    "E_D[0]=gammaBar_xx[gPosition]*E_U[gPosition].x+gammaBar_xy[gPosition]*E_U[gPosition].y+gammaBar_xz[gPosition]*E_U[gPosition].z;\n"\
    "E_D[1]=gammaBar_xy[gPosition]*E_U[gPosition].x+gammaBar_yy[gPosition]*E_U[gPosition].y+gammaBar_yz[gPosition]*E_U[gPosition].z;\n"\
    "E_D[2]=gammaBar_xz[gPosition]*E_U[gPosition].x+gammaBar_yz[gPosition]*E_U[gPosition].y+gammaBar_zz[gPosition]*E_U[gPosition].z;\n"

  //###################################################################################################################################################################################################

    //compute F_ab (requires COMPUTE__d_D__A_D)
  #define	COMPUTE__F_DD\
    S_REAL" F_DD[3][3];\n"\
    "F_DD[0][0]=0;\n"\
    "F_DD[1][1]=0;\n"\
    "F_DD[2][2]=0;\n"\
    "F_DD[0][1]=d_D__A_D[0][1]-d_D__A_D[1][0];\n"\
    "F_DD[0][2]=d_D__A_D[0][2]-d_D__A_D[2][0];\n"\
    "F_DD[1][2]=d_D__A_D[1][2]-d_D__A_D[2][1];\n"\
    "F_DD[1][0]=-F_DD[0][1];\n"\
    "F_DD[2][0]=-F_DD[0][2];\n"\
    "F_DD[2][1]=-F_DD[1][2];\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute F^a_b (requires COMPUTE__d_D__A_D and COMPUTE__gammaBar_UU and includes F_ab)
  #define	COMPUTE__F_UD\
      /*compute F_ab*/\
    COMPUTE__F_DD\
    \
    S_REAL" F_UD[3][3];\n"\
    "F_UD[0][0]=                             gammaBar_UU[0][1]*F_DD[1][0]+gammaBar_UU[0][2]*F_DD[2][0];\n"\
    "F_UD[0][1]=gammaBar_UU[0][0]*F_DD[0][1]                             +gammaBar_UU[0][2]*F_DD[2][1];\n"\
    "F_UD[0][2]=gammaBar_UU[0][0]*F_DD[0][2]+gammaBar_UU[0][1]*F_DD[1][2]                             ;\n"\
    "F_UD[1][0]=                             gammaBar_UU[1][1]*F_DD[1][0]+gammaBar_UU[1][2]*F_DD[2][0];\n"\
    "F_UD[1][1]=gammaBar_UU[1][0]*F_DD[0][1]                             +gammaBar_UU[1][2]*F_DD[2][1];\n"\
    "F_UD[1][2]=gammaBar_UU[1][0]*F_DD[0][2]+gammaBar_UU[1][1]*F_DD[1][2]                             ;\n"\
    "F_UD[2][0]=                             gammaBar_UU[2][1]*F_DD[1][0]+gammaBar_UU[2][2]*F_DD[2][0];\n"\
    "F_UD[2][1]=gammaBar_UU[2][0]*F_DD[0][1]                             +gammaBar_UU[2][2]*F_DD[2][1];\n"\
    "F_UD[2][2]=gammaBar_UU[2][0]*F_DD[0][2]+gammaBar_UU[2][1]*F_DD[1][2]                             ;\n"

  //###################################################################################################################################################################################################

    //compute GammaBar_abc (includes d_a gammaBar_bc; implemented for real and complex case)
  #define COMPUTE__GammaBar_DDD\
      /*compute d_a gammaBar_bc*/\
    COMPUTE__d_D__gammaBar_DD\
    \
    S_REAL_OR_COMPLEX" GammaBar_DDD[3][3][3];\n"\
    "GammaBar_DDD[0][0][0]=.5* d_D__gammaBar_DD[0][0][0];\n"                                                			/*=.5*(000+000-000)*/\
    "GammaBar_DDD[0][1][1]=    d_D__gammaBar_DD[1][0][1]-.5*d_D__gammaBar_DD[0][1][1];\n"                      		/*=.5*(101+101-011)*/\
    "GammaBar_DDD[0][2][2]=    d_D__gammaBar_DD[2][0][2]-.5*d_D__gammaBar_DD[0][2][2];\n"                      		/*=.5*(202+202-022)*/\
    "GammaBar_DDD[0][0][1]=.5* d_D__gammaBar_DD[1][0][0];\n"                                                			/*=.5*(001+100-001)*/\
    "GammaBar_DDD[0][0][2]=.5* d_D__gammaBar_DD[2][0][0];\n"                                                			/*=.5*(002+200-002)*/\
    "GammaBar_DDD[0][1][2]=.5*(d_D__gammaBar_DD[1][0][2]+d_D__gammaBar_DD[2][0][1]-d_D__gammaBar_DD[0][1][2]);\n" /*=.5*(102+201-012)*/\
    "GammaBar_DDD[1][0][0]=    d_D__gammaBar_DD[0][1][0]-.5*d_D__gammaBar_DD[1][0][0];\n"                      		/*=.5*(010+010-100)*/\
    "GammaBar_DDD[1][1][1]=.5* d_D__gammaBar_DD[1][1][1];\n"                                                			/*=.5*(111+111-111)*/\
    "GammaBar_DDD[1][2][2]=    d_D__gammaBar_DD[2][1][2]-.5*d_D__gammaBar_DD[1][2][2];\n"                      		/*=.5*(212+212-122)*/\
    "GammaBar_DDD[1][0][1]=.5* d_D__gammaBar_DD[0][1][1];\n"                                                			/*=.5*(011+110-101)*/\
    "GammaBar_DDD[1][0][2]=.5*(d_D__gammaBar_DD[0][1][2]+d_D__gammaBar_DD[2][1][0]-d_D__gammaBar_DD[1][0][2]);\n" /*=.5*(012+210-102)*/\
    "GammaBar_DDD[1][1][2]=.5* d_D__gammaBar_DD[2][1][1];\n"                                                			/*=.5*(112+211-112)*/\
    "GammaBar_DDD[2][0][0]=    d_D__gammaBar_DD[0][2][0]-.5*d_D__gammaBar_DD[2][0][0];\n"                      		/*=.5*(020+020-200)*/\
    "GammaBar_DDD[2][1][1]=    d_D__gammaBar_DD[1][2][1]-.5*d_D__gammaBar_DD[2][1][1];\n"                      		/*=.5*(121+121-211)*/\
    "GammaBar_DDD[2][2][2]=.5* d_D__gammaBar_DD[2][2][2];\n"                                                			/*=.5*(222+222-222)*/\
    "GammaBar_DDD[2][0][1]=.5*(d_D__gammaBar_DD[0][2][1]+d_D__gammaBar_DD[1][2][0]-d_D__gammaBar_DD[2][0][1]);\n" /*=.5*(021+120-201)*/\
    "GammaBar_DDD[2][0][2]=.5* d_D__gammaBar_DD[0][2][2];\n"                                                			/*=.5*(022+220-202)*/\
    "GammaBar_DDD[2][1][2]=.5* d_D__gammaBar_DD[1][2][2];\n"                                                			/*=.5*(122+221-212)*/\
    "GammaBar_DDD[0][1][0]=GammaBar_DDD[0][0][1];\n"\
    "GammaBar_DDD[0][2][0]=GammaBar_DDD[0][0][2];\n"\
    "GammaBar_DDD[0][2][1]=GammaBar_DDD[0][1][2];\n"\
    "GammaBar_DDD[1][1][0]=GammaBar_DDD[1][0][1];\n"\
    "GammaBar_DDD[1][2][0]=GammaBar_DDD[1][0][2];\n"\
    "GammaBar_DDD[1][2][1]=GammaBar_DDD[1][1][2];\n"\
    "GammaBar_DDD[2][1][0]=GammaBar_DDD[2][0][1];\n"\
    "GammaBar_DDD[2][2][0]=GammaBar_DDD[2][0][2];\n"\
    "GammaBar_DDD[2][2][1]=GammaBar_DDD[2][1][2];\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute GammaBar^a_bc (requires COMPUTE__gammaBar_UU and includes GammaBar_abc; implemented for real and complex case)
  #define COMPUTE__GammaBar_UDD\
      /*compute GammaBar_abc*/\
    COMPUTE__GammaBar_DDD\
    \
    S_REAL_OR_COMPLEX" GammaBar_UDD[3][3][3];\n"\
    "GammaBar_UDD[0][0][0]=∎gammaBar_UU[0][0]⋅GammaBar_DDD[0][0][0]+gammaBar_UU[0][1]⋅GammaBar_DDD[1][0][0]+gammaBar_UU[0][2]⋅GammaBar_DDD[2][0][0]∎;"\
    "GammaBar_UDD[0][1][1]=∎gammaBar_UU[0][0]⋅GammaBar_DDD[0][1][1]+gammaBar_UU[0][1]⋅GammaBar_DDD[1][1][1]+gammaBar_UU[0][2]⋅GammaBar_DDD[2][1][1]∎;"\
    "GammaBar_UDD[0][2][2]=∎gammaBar_UU[0][0]⋅GammaBar_DDD[0][2][2]+gammaBar_UU[0][1]⋅GammaBar_DDD[1][2][2]+gammaBar_UU[0][2]⋅GammaBar_DDD[2][2][2]∎;"\
    "GammaBar_UDD[0][0][1]=∎gammaBar_UU[0][0]⋅GammaBar_DDD[0][0][1]+gammaBar_UU[0][1]⋅GammaBar_DDD[1][0][1]+gammaBar_UU[0][2]⋅GammaBar_DDD[2][0][1]∎;"\
    "GammaBar_UDD[0][0][2]=∎gammaBar_UU[0][0]⋅GammaBar_DDD[0][0][2]+gammaBar_UU[0][1]⋅GammaBar_DDD[1][0][2]+gammaBar_UU[0][2]⋅GammaBar_DDD[2][0][2]∎;"\
    "GammaBar_UDD[0][1][2]=∎gammaBar_UU[0][0]⋅GammaBar_DDD[0][1][2]+gammaBar_UU[0][1]⋅GammaBar_DDD[1][1][2]+gammaBar_UU[0][2]⋅GammaBar_DDD[2][1][2]∎;"\
    "GammaBar_UDD[1][0][0]=∎gammaBar_UU[1][0]⋅GammaBar_DDD[0][0][0]+gammaBar_UU[1][1]⋅GammaBar_DDD[1][0][0]+gammaBar_UU[1][2]⋅GammaBar_DDD[2][0][0]∎;"\
    "GammaBar_UDD[1][1][1]=∎gammaBar_UU[1][0]⋅GammaBar_DDD[0][1][1]+gammaBar_UU[1][1]⋅GammaBar_DDD[1][1][1]+gammaBar_UU[1][2]⋅GammaBar_DDD[2][1][1]∎;"\
    "GammaBar_UDD[1][2][2]=∎gammaBar_UU[1][0]⋅GammaBar_DDD[0][2][2]+gammaBar_UU[1][1]⋅GammaBar_DDD[1][2][2]+gammaBar_UU[1][2]⋅GammaBar_DDD[2][2][2]∎;"\
    "GammaBar_UDD[1][0][1]=∎gammaBar_UU[1][0]⋅GammaBar_DDD[0][0][1]+gammaBar_UU[1][1]⋅GammaBar_DDD[1][0][1]+gammaBar_UU[1][2]⋅GammaBar_DDD[2][0][1]∎;"\
    "GammaBar_UDD[1][0][2]=∎gammaBar_UU[1][0]⋅GammaBar_DDD[0][0][2]+gammaBar_UU[1][1]⋅GammaBar_DDD[1][0][2]+gammaBar_UU[1][2]⋅GammaBar_DDD[2][0][2]∎;"\
    "GammaBar_UDD[1][1][2]=∎gammaBar_UU[1][0]⋅GammaBar_DDD[0][1][2]+gammaBar_UU[1][1]⋅GammaBar_DDD[1][1][2]+gammaBar_UU[1][2]⋅GammaBar_DDD[2][1][2]∎;"\
    "GammaBar_UDD[2][0][0]=∎gammaBar_UU[2][0]⋅GammaBar_DDD[0][0][0]+gammaBar_UU[2][1]⋅GammaBar_DDD[1][0][0]+gammaBar_UU[2][2]⋅GammaBar_DDD[2][0][0]∎;"\
    "GammaBar_UDD[2][1][1]=∎gammaBar_UU[2][0]⋅GammaBar_DDD[0][1][1]+gammaBar_UU[2][1]⋅GammaBar_DDD[1][1][1]+gammaBar_UU[2][2]⋅GammaBar_DDD[2][1][1]∎;"\
    "GammaBar_UDD[2][2][2]=∎gammaBar_UU[2][0]⋅GammaBar_DDD[0][2][2]+gammaBar_UU[2][1]⋅GammaBar_DDD[1][2][2]+gammaBar_UU[2][2]⋅GammaBar_DDD[2][2][2]∎;"\
    "GammaBar_UDD[2][0][1]=∎gammaBar_UU[2][0]⋅GammaBar_DDD[0][0][1]+gammaBar_UU[2][1]⋅GammaBar_DDD[1][0][1]+gammaBar_UU[2][2]⋅GammaBar_DDD[2][0][1]∎;"\
    "GammaBar_UDD[2][0][2]=∎gammaBar_UU[2][0]⋅GammaBar_DDD[0][0][2]+gammaBar_UU[2][1]⋅GammaBar_DDD[1][0][2]+gammaBar_UU[2][2]⋅GammaBar_DDD[2][0][2]∎;"\
    "GammaBar_UDD[2][1][2]=∎gammaBar_UU[2][0]⋅GammaBar_DDD[0][1][2]+gammaBar_UU[2][1]⋅GammaBar_DDD[1][1][2]+gammaBar_UU[2][2]⋅GammaBar_DDD[2][1][2]∎;"\
    "GammaBar_UDD[0][1][0]=GammaBar_UDD[0][0][1];"\
    "GammaBar_UDD[0][2][0]=GammaBar_UDD[0][0][2];"\
    "GammaBar_UDD[0][2][1]=GammaBar_UDD[0][1][2];"\
    "GammaBar_UDD[1][1][0]=GammaBar_UDD[1][0][1];"\
    "GammaBar_UDD[1][2][0]=GammaBar_UDD[1][0][2];"\
    "GammaBar_UDD[1][2][1]=GammaBar_UDD[1][1][2];"\
    "GammaBar_UDD[2][1][0]=GammaBar_UDD[2][0][1];"\
    "GammaBar_UDD[2][2][0]=GammaBar_UDD[2][0][2];"\
    "GammaBar_UDD[2][2][1]=GammaBar_UDD[2][1][2];"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute GammaBar^ab_c=gammaBar^bd*GammaBar^a_dc (requires COMPUTE__gammaBar_UU and includes GammaBar^a_bc; implemented for real and complex case)
  #define COMPUTE__GammaBar_UUD\
      /*compute GammaBar^a_bc*/\
    COMPUTE__GammaBar_UDD\
    \
    S_REAL_OR_COMPLEX" GammaBar_UUD[3][3][3];\n"\
    "GammaBar_UUD[0][0][0]=∎gammaBar_UU[0][0]⋅GammaBar_UDD[0][0][0]+gammaBar_UU[0][1]⋅GammaBar_UDD[0][1][0]+gammaBar_UU[0][2]⋅GammaBar_UDD[0][2][0]∎;\n"\
    "GammaBar_UUD[0][0][1]=∎gammaBar_UU[0][0]⋅GammaBar_UDD[0][0][1]+gammaBar_UU[0][1]⋅GammaBar_UDD[0][1][1]+gammaBar_UU[0][2]⋅GammaBar_UDD[0][2][1]∎;\n"\
    "GammaBar_UUD[0][0][2]=∎gammaBar_UU[0][0]⋅GammaBar_UDD[0][0][2]+gammaBar_UU[0][1]⋅GammaBar_UDD[0][1][2]+gammaBar_UU[0][2]⋅GammaBar_UDD[0][2][2]∎;\n"\
    "GammaBar_UUD[0][1][0]=∎gammaBar_UU[1][0]⋅GammaBar_UDD[0][0][0]+gammaBar_UU[1][1]⋅GammaBar_UDD[0][1][0]+gammaBar_UU[1][2]⋅GammaBar_UDD[0][2][0]∎;\n"\
    "GammaBar_UUD[0][1][1]=∎gammaBar_UU[1][0]⋅GammaBar_UDD[0][0][1]+gammaBar_UU[1][1]⋅GammaBar_UDD[0][1][1]+gammaBar_UU[1][2]⋅GammaBar_UDD[0][2][1]∎;\n"\
    "GammaBar_UUD[0][1][2]=∎gammaBar_UU[1][0]⋅GammaBar_UDD[0][0][2]+gammaBar_UU[1][1]⋅GammaBar_UDD[0][1][2]+gammaBar_UU[1][2]⋅GammaBar_UDD[0][2][2]∎;\n"\
    "GammaBar_UUD[0][2][0]=∎gammaBar_UU[2][0]⋅GammaBar_UDD[0][0][0]+gammaBar_UU[2][1]⋅GammaBar_UDD[0][1][0]+gammaBar_UU[2][2]⋅GammaBar_UDD[0][2][0]∎;\n"\
    "GammaBar_UUD[0][2][1]=∎gammaBar_UU[2][0]⋅GammaBar_UDD[0][0][1]+gammaBar_UU[2][1]⋅GammaBar_UDD[0][1][1]+gammaBar_UU[2][2]⋅GammaBar_UDD[0][2][1]∎;\n"\
    "GammaBar_UUD[0][2][2]=∎gammaBar_UU[2][0]⋅GammaBar_UDD[0][0][2]+gammaBar_UU[2][1]⋅GammaBar_UDD[0][1][2]+gammaBar_UU[2][2]⋅GammaBar_UDD[0][2][2]∎;\n"\
    "GammaBar_UUD[1][0][0]=∎gammaBar_UU[0][0]⋅GammaBar_UDD[1][0][0]+gammaBar_UU[0][1]⋅GammaBar_UDD[1][1][0]+gammaBar_UU[0][2]⋅GammaBar_UDD[1][2][0]∎;\n"\
    "GammaBar_UUD[1][0][1]=∎gammaBar_UU[0][0]⋅GammaBar_UDD[1][0][1]+gammaBar_UU[0][1]⋅GammaBar_UDD[1][1][1]+gammaBar_UU[0][2]⋅GammaBar_UDD[1][2][1]∎;\n"\
    "GammaBar_UUD[1][0][2]=∎gammaBar_UU[0][0]⋅GammaBar_UDD[1][0][2]+gammaBar_UU[0][1]⋅GammaBar_UDD[1][1][2]+gammaBar_UU[0][2]⋅GammaBar_UDD[1][2][2]∎;\n"\
    "GammaBar_UUD[1][1][0]=∎gammaBar_UU[1][0]⋅GammaBar_UDD[1][0][0]+gammaBar_UU[1][1]⋅GammaBar_UDD[1][1][0]+gammaBar_UU[1][2]⋅GammaBar_UDD[1][2][0]∎;\n"\
    "GammaBar_UUD[1][1][1]=∎gammaBar_UU[1][0]⋅GammaBar_UDD[1][0][1]+gammaBar_UU[1][1]⋅GammaBar_UDD[1][1][1]+gammaBar_UU[1][2]⋅GammaBar_UDD[1][2][1]∎;\n"\
    "GammaBar_UUD[1][1][2]=∎gammaBar_UU[1][0]⋅GammaBar_UDD[1][0][2]+gammaBar_UU[1][1]⋅GammaBar_UDD[1][1][2]+gammaBar_UU[1][2]⋅GammaBar_UDD[1][2][2]∎;\n"\
    "GammaBar_UUD[1][2][0]=∎gammaBar_UU[2][0]⋅GammaBar_UDD[1][0][0]+gammaBar_UU[2][1]⋅GammaBar_UDD[1][1][0]+gammaBar_UU[2][2]⋅GammaBar_UDD[1][2][0]∎;\n"\
    "GammaBar_UUD[1][2][1]=∎gammaBar_UU[2][0]⋅GammaBar_UDD[1][0][1]+gammaBar_UU[2][1]⋅GammaBar_UDD[1][1][1]+gammaBar_UU[2][2]⋅GammaBar_UDD[1][2][1]∎;\n"\
    "GammaBar_UUD[1][2][2]=∎gammaBar_UU[2][0]⋅GammaBar_UDD[1][0][2]+gammaBar_UU[2][1]⋅GammaBar_UDD[1][1][2]+gammaBar_UU[2][2]⋅GammaBar_UDD[1][2][2]∎;\n"\
    "GammaBar_UUD[2][0][0]=∎gammaBar_UU[0][0]⋅GammaBar_UDD[2][0][0]+gammaBar_UU[0][1]⋅GammaBar_UDD[2][1][0]+gammaBar_UU[0][2]⋅GammaBar_UDD[2][2][0]∎;\n"\
    "GammaBar_UUD[2][0][1]=∎gammaBar_UU[0][0]⋅GammaBar_UDD[2][0][1]+gammaBar_UU[0][1]⋅GammaBar_UDD[2][1][1]+gammaBar_UU[0][2]⋅GammaBar_UDD[2][2][1]∎;\n"\
    "GammaBar_UUD[2][0][2]=∎gammaBar_UU[0][0]⋅GammaBar_UDD[2][0][2]+gammaBar_UU[0][1]⋅GammaBar_UDD[2][1][2]+gammaBar_UU[0][2]⋅GammaBar_UDD[2][2][2]∎;\n"\
    "GammaBar_UUD[2][1][0]=∎gammaBar_UU[1][0]⋅GammaBar_UDD[2][0][0]+gammaBar_UU[1][1]⋅GammaBar_UDD[2][1][0]+gammaBar_UU[1][2]⋅GammaBar_UDD[2][2][0]∎;\n"\
    "GammaBar_UUD[2][1][1]=∎gammaBar_UU[1][0]⋅GammaBar_UDD[2][0][1]+gammaBar_UU[1][1]⋅GammaBar_UDD[2][1][1]+gammaBar_UU[1][2]⋅GammaBar_UDD[2][2][1]∎;\n"\
    "GammaBar_UUD[2][1][2]=∎gammaBar_UU[1][0]⋅GammaBar_UDD[2][0][2]+gammaBar_UU[1][1]⋅GammaBar_UDD[2][1][2]+gammaBar_UU[1][2]⋅GammaBar_UDD[2][2][2]∎;\n"\
    "GammaBar_UUD[2][2][0]=∎gammaBar_UU[2][0]⋅GammaBar_UDD[2][0][0]+gammaBar_UU[2][1]⋅GammaBar_UDD[2][1][0]+gammaBar_UU[2][2]⋅GammaBar_UDD[2][2][0]∎;\n"\
    "GammaBar_UUD[2][2][1]=∎gammaBar_UU[2][0]⋅GammaBar_UDD[2][0][1]+gammaBar_UU[2][1]⋅GammaBar_UDD[2][1][1]+gammaBar_UU[2][2]⋅GammaBar_UDD[2][2][1]∎;\n"\
    "GammaBar_UUD[2][2][2]=∎gammaBar_UU[2][0]⋅GammaBar_UDD[2][0][2]+gammaBar_UU[2][1]⋅GammaBar_UDD[2][1][2]+gammaBar_UU[2][2]⋅GammaBar_UDD[2][2][2]∎;\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute GammaBar^abc=gammaBar^cd*GammaBar^ab_d (requires COMPUTE__gammaBar_UU and includes GammaBar^ab_c; implemented for real and complex case)
  #define COMPUTE__GammaBar_UUU\
      /*compute GammaBar^ab_c*/\
    COMPUTE__GammaBar_UUD\
    \
    S_REAL_OR_COMPLEX" GammaBar_UUU[3][3][3];\n"\
    "GammaBar_UUU[0][0][0]=∎gammaBar_UU[0][0]⋅GammaBar_UUD[0][0][0]+gammaBar_UU[0][1]⋅GammaBar_UUD[0][0][1]+gammaBar_UU[0][2]⋅GammaBar_UUD[0][0][2]∎;\n"\
    "GammaBar_UUU[0][0][1]=∎gammaBar_UU[1][0]⋅GammaBar_UUD[0][0][0]+gammaBar_UU[1][1]⋅GammaBar_UUD[0][0][1]+gammaBar_UU[1][2]⋅GammaBar_UUD[0][0][2]∎;\n"\
    "GammaBar_UUU[0][0][2]=∎gammaBar_UU[2][0]⋅GammaBar_UUD[0][0][0]+gammaBar_UU[2][1]⋅GammaBar_UUD[0][0][1]+gammaBar_UU[2][2]⋅GammaBar_UUD[0][0][2]∎;\n"\
    "GammaBar_UUU[0][1][0]=∎gammaBar_UU[0][0]⋅GammaBar_UUD[0][1][0]+gammaBar_UU[0][1]⋅GammaBar_UUD[0][1][1]+gammaBar_UU[0][2]⋅GammaBar_UUD[0][1][2]∎;\n"\
    "GammaBar_UUU[0][1][1]=∎gammaBar_UU[1][0]⋅GammaBar_UUD[0][1][0]+gammaBar_UU[1][1]⋅GammaBar_UUD[0][1][1]+gammaBar_UU[1][2]⋅GammaBar_UUD[0][1][2]∎;\n"\
    "GammaBar_UUU[0][1][2]=∎gammaBar_UU[2][0]⋅GammaBar_UUD[0][1][0]+gammaBar_UU[2][1]⋅GammaBar_UUD[0][1][1]+gammaBar_UU[2][2]⋅GammaBar_UUD[0][1][2]∎;\n"\
    "GammaBar_UUU[0][2][0]=∎gammaBar_UU[0][0]⋅GammaBar_UUD[0][2][0]+gammaBar_UU[0][1]⋅GammaBar_UUD[0][2][1]+gammaBar_UU[0][2]⋅GammaBar_UUD[0][2][2]∎;\n"\
    "GammaBar_UUU[0][2][1]=∎gammaBar_UU[1][0]⋅GammaBar_UUD[0][2][0]+gammaBar_UU[1][1]⋅GammaBar_UUD[0][2][1]+gammaBar_UU[1][2]⋅GammaBar_UUD[0][2][2]∎;\n"\
    "GammaBar_UUU[0][2][2]=∎gammaBar_UU[2][0]⋅GammaBar_UUD[0][2][0]+gammaBar_UU[2][1]⋅GammaBar_UUD[0][2][1]+gammaBar_UU[2][2]⋅GammaBar_UUD[0][2][2]∎;\n"\
    "GammaBar_UUU[1][0][0]=∎gammaBar_UU[0][0]⋅GammaBar_UUD[1][0][0]+gammaBar_UU[0][1]⋅GammaBar_UUD[1][0][1]+gammaBar_UU[0][2]⋅GammaBar_UUD[1][0][2]∎;\n"\
    "GammaBar_UUU[1][0][1]=∎gammaBar_UU[1][0]⋅GammaBar_UUD[1][0][0]+gammaBar_UU[1][1]⋅GammaBar_UUD[1][0][1]+gammaBar_UU[1][2]⋅GammaBar_UUD[1][0][2]∎;\n"\
    "GammaBar_UUU[1][0][2]=∎gammaBar_UU[2][0]⋅GammaBar_UUD[1][0][0]+gammaBar_UU[2][1]⋅GammaBar_UUD[1][0][1]+gammaBar_UU[2][2]⋅GammaBar_UUD[1][0][2]∎;\n"\
    "GammaBar_UUU[1][1][0]=∎gammaBar_UU[0][0]⋅GammaBar_UUD[1][1][0]+gammaBar_UU[0][1]⋅GammaBar_UUD[1][1][1]+gammaBar_UU[0][2]⋅GammaBar_UUD[1][1][2]∎;\n"\
    "GammaBar_UUU[1][1][1]=∎gammaBar_UU[1][0]⋅GammaBar_UUD[1][1][0]+gammaBar_UU[1][1]⋅GammaBar_UUD[1][1][1]+gammaBar_UU[1][2]⋅GammaBar_UUD[1][1][2]∎;\n"\
    "GammaBar_UUU[1][1][2]=∎gammaBar_UU[2][0]⋅GammaBar_UUD[1][1][0]+gammaBar_UU[2][1]⋅GammaBar_UUD[1][1][1]+gammaBar_UU[2][2]⋅GammaBar_UUD[1][1][2]∎;\n"\
    "GammaBar_UUU[1][2][0]=∎gammaBar_UU[0][0]⋅GammaBar_UUD[1][2][0]+gammaBar_UU[0][1]⋅GammaBar_UUD[1][2][1]+gammaBar_UU[0][2]⋅GammaBar_UUD[1][2][2]∎;\n"\
    "GammaBar_UUU[1][2][1]=∎gammaBar_UU[1][0]⋅GammaBar_UUD[1][2][0]+gammaBar_UU[1][1]⋅GammaBar_UUD[1][2][1]+gammaBar_UU[1][2]⋅GammaBar_UUD[1][2][2]∎;\n"\
    "GammaBar_UUU[1][2][2]=∎gammaBar_UU[2][0]⋅GammaBar_UUD[1][2][0]+gammaBar_UU[2][1]⋅GammaBar_UUD[1][2][1]+gammaBar_UU[2][2]⋅GammaBar_UUD[1][2][2]∎;\n"\
    "GammaBar_UUU[2][0][0]=∎gammaBar_UU[0][0]⋅GammaBar_UUD[2][0][0]+gammaBar_UU[0][1]⋅GammaBar_UUD[2][0][1]+gammaBar_UU[0][2]⋅GammaBar_UUD[2][0][2]∎;\n"\
    "GammaBar_UUU[2][0][1]=∎gammaBar_UU[1][0]⋅GammaBar_UUD[2][0][0]+gammaBar_UU[1][1]⋅GammaBar_UUD[2][0][1]+gammaBar_UU[1][2]⋅GammaBar_UUD[2][0][2]∎;\n"\
    "GammaBar_UUU[2][0][2]=∎gammaBar_UU[2][0]⋅GammaBar_UUD[2][0][0]+gammaBar_UU[2][1]⋅GammaBar_UUD[2][0][1]+gammaBar_UU[2][2]⋅GammaBar_UUD[2][0][2]∎;\n"\
    "GammaBar_UUU[2][1][0]=∎gammaBar_UU[0][0]⋅GammaBar_UUD[2][1][0]+gammaBar_UU[0][1]⋅GammaBar_UUD[2][1][1]+gammaBar_UU[0][2]⋅GammaBar_UUD[2][1][2]∎;\n"\
    "GammaBar_UUU[2][1][1]=∎gammaBar_UU[1][0]⋅GammaBar_UUD[2][1][0]+gammaBar_UU[1][1]⋅GammaBar_UUD[2][1][1]+gammaBar_UU[1][2]⋅GammaBar_UUD[2][1][2]∎;\n"\
    "GammaBar_UUU[2][1][2]=∎gammaBar_UU[2][0]⋅GammaBar_UUD[2][1][0]+gammaBar_UU[2][1]⋅GammaBar_UUD[2][1][1]+gammaBar_UU[2][2]⋅GammaBar_UUD[2][1][2]∎;\n"\
    "GammaBar_UUU[2][2][0]=∎gammaBar_UU[0][0]⋅GammaBar_UUD[2][2][0]+gammaBar_UU[0][1]⋅GammaBar_UUD[2][2][1]+gammaBar_UU[0][2]⋅GammaBar_UUD[2][2][2]∎;\n"\
    "GammaBar_UUU[2][2][1]=∎gammaBar_UU[1][0]⋅GammaBar_UUD[2][2][0]+gammaBar_UU[1][1]⋅GammaBar_UUD[2][2][1]+gammaBar_UU[1][2]⋅GammaBar_UUD[2][2][2]∎;\n"\
    "GammaBar_UUU[2][2][2]=∎gammaBar_UU[2][0]⋅GammaBar_UUD[2][2][0]+gammaBar_UU[2][1]⋅GammaBar_UUD[2][2][1]+gammaBar_UU[2][2]⋅GammaBar_UUD[2][2][2]∎;\n"

  //###################################################################################################################################################################################################

    //compute ABar_a^b (requires COMPUTE__gammaBar_UU; implemented for real and complex case)
  #define COMPUTE__ABar_DU\
    S_REAL_OR_COMPLEX" ABar_DU[3][3];\n"\
    "ABar_DU[0][0]=∎gammaBar_UU[0][0]⋅ABar_xx[gPosition]+gammaBar_UU[0][1]⋅ABar_xy[gPosition]+gammaBar_UU[0][2]⋅ABar_xz[gPosition]∎;\n"\
    "ABar_DU[0][1]=∎gammaBar_UU[1][0]⋅ABar_xx[gPosition]+gammaBar_UU[1][1]⋅ABar_xy[gPosition]+gammaBar_UU[1][2]⋅ABar_xz[gPosition]∎;\n"\
    "ABar_DU[0][2]=∎gammaBar_UU[2][0]⋅ABar_xx[gPosition]+gammaBar_UU[2][1]⋅ABar_xy[gPosition]+gammaBar_UU[2][2]⋅ABar_xz[gPosition]∎;\n"\
    "ABar_DU[1][0]=∎gammaBar_UU[0][0]⋅ABar_xy[gPosition]+gammaBar_UU[0][1]⋅ABar_yy[gPosition]+gammaBar_UU[0][2]⋅ABar_yz[gPosition]∎;\n"\
    "ABar_DU[1][1]=∎gammaBar_UU[1][0]⋅ABar_xy[gPosition]+gammaBar_UU[1][1]⋅ABar_yy[gPosition]+gammaBar_UU[1][2]⋅ABar_yz[gPosition]∎;\n"\
    "ABar_DU[1][2]=∎gammaBar_UU[2][0]⋅ABar_xy[gPosition]+gammaBar_UU[2][1]⋅ABar_yy[gPosition]+gammaBar_UU[2][2]⋅ABar_yz[gPosition]∎;\n"\
    "ABar_DU[2][0]=∎gammaBar_UU[0][0]⋅ABar_xz[gPosition]+gammaBar_UU[0][1]⋅ABar_yz[gPosition]+gammaBar_UU[0][2]⋅ABar_zz[gPosition]∎;\n"\
    "ABar_DU[2][1]=∎gammaBar_UU[1][0]⋅ABar_xz[gPosition]+gammaBar_UU[1][1]⋅ABar_yz[gPosition]+gammaBar_UU[1][2]⋅ABar_zz[gPosition]∎;\n"\
    "ABar_DU[2][2]=∎gammaBar_UU[2][0]⋅ABar_xz[gPosition]+gammaBar_UU[2][1]⋅ABar_yz[gPosition]+gammaBar_UU[2][2]⋅ABar_zz[gPosition]∎;\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute ABar^ab (includes ABar_a^b and thus requires COMPUTE__gammaBar_UU; implemented for real and complex case)
  #define COMPUTE__ABar_UU\
      /*compute ABar_a^b*/\
    COMPUTE__ABar_DU\
    \
      /*compute ABar^ab*/\
    S_REAL_OR_COMPLEX" ABar_UU[3][3];\n"\
    "ABar_UU[0][0]=∎gammaBar_UU[0][0]⋅ABar_DU[0][0]+gammaBar_UU[0][1]⋅ABar_DU[1][0]+gammaBar_UU[0][2]⋅ABar_DU[2][0]∎;\n"\
    "ABar_UU[0][1]=∎gammaBar_UU[0][0]⋅ABar_DU[0][1]+gammaBar_UU[0][1]⋅ABar_DU[1][1]+gammaBar_UU[0][2]⋅ABar_DU[2][1]∎;\n"\
    "ABar_UU[0][2]=∎gammaBar_UU[0][0]⋅ABar_DU[0][2]+gammaBar_UU[0][1]⋅ABar_DU[1][2]+gammaBar_UU[0][2]⋅ABar_DU[2][2]∎;\n"\
    "ABar_UU[1][0]=∎gammaBar_UU[1][0]⋅ABar_DU[0][0]+gammaBar_UU[1][1]⋅ABar_DU[1][0]+gammaBar_UU[1][2]⋅ABar_DU[2][0]∎;\n"\
    "ABar_UU[1][1]=∎gammaBar_UU[1][0]⋅ABar_DU[0][1]+gammaBar_UU[1][1]⋅ABar_DU[1][1]+gammaBar_UU[1][2]⋅ABar_DU[2][1]∎;\n"\
    "ABar_UU[1][2]=∎gammaBar_UU[1][0]⋅ABar_DU[0][2]+gammaBar_UU[1][1]⋅ABar_DU[1][2]+gammaBar_UU[1][2]⋅ABar_DU[2][2]∎;\n"\
    "ABar_UU[2][0]=∎gammaBar_UU[2][0]⋅ABar_DU[0][0]+gammaBar_UU[2][1]⋅ABar_DU[1][0]+gammaBar_UU[2][2]⋅ABar_DU[2][0]∎;\n"\
    "ABar_UU[2][1]=∎gammaBar_UU[2][0]⋅ABar_DU[0][1]+gammaBar_UU[2][1]⋅ABar_DU[1][1]+gammaBar_UU[2][2]⋅ABar_DU[2][1]∎;\n"\
    "ABar_UU[2][2]=∎gammaBar_UU[2][0]⋅ABar_DU[0][2]+gammaBar_UU[2][1]⋅ABar_DU[1][2]+gammaBar_UU[2][2]⋅ABar_DU[2][2]∎;\n"

  //###################################################################################################################################################################################################

    //compute gammaBar^bc*d_b ABar_ca (includes d_a ABar_bc; implemented for real and complex case)
  #define COMPUTE__d__ABar_D\
      /*compute d_a ABar_bc*/\
    COMPUTE__d_D__ABar_DD\
    \
    S_REAL_OR_COMPLEX" d__ABar_D[3];\n"\
    "d__ABar_D[0]=∎ gammaBar_UU[0][0]⋅ d_D__ABar_DD[0][0][0]\n"\
    "						   +gammaBar_UU[1][1]⋅ d_D__ABar_DD[1][1][0]\n"\
    "						   +gammaBar_UU[2][2]⋅ d_D__ABar_DD[2][2][0]\n"\
    "						   +gammaBar_UU[0][1]⋅(d_D__ABar_DD[0][1][0]+d_D__ABar_DD[1][0][0])\n"\
    "						   +gammaBar_UU[0][2]⋅(d_D__ABar_DD[0][2][0]+d_D__ABar_DD[2][0][0])\n"\
    "						   +gammaBar_UU[1][2]⋅(d_D__ABar_DD[1][2][0]+d_D__ABar_DD[2][1][0])∎;\n"\
    "d__ABar_D[1]=∎ gammaBar_UU[0][0]⋅ d_D__ABar_DD[0][0][1]\n"\
    "						   +gammaBar_UU[1][1]⋅ d_D__ABar_DD[1][1][1]\n"\
    "						   +gammaBar_UU[2][2]⋅ d_D__ABar_DD[2][2][1]\n"\
    "						   +gammaBar_UU[0][1]⋅(d_D__ABar_DD[0][1][1]+d_D__ABar_DD[1][0][1])\n"\
    "						   +gammaBar_UU[0][2]⋅(d_D__ABar_DD[0][2][1]+d_D__ABar_DD[2][0][1])\n"\
    "						   +gammaBar_UU[1][2]⋅(d_D__ABar_DD[1][2][1]+d_D__ABar_DD[2][1][1])∎;\n"\
    "d__ABar_D[2]=∎ gammaBar_UU[0][0]⋅ d_D__ABar_DD[0][0][2]\n"\
    "						   +gammaBar_UU[1][1]⋅ d_D__ABar_DD[1][1][2]\n"\
    "						   +gammaBar_UU[2][2]⋅ d_D__ABar_DD[2][2][2]\n"\
    "						   +gammaBar_UU[0][1]⋅(d_D__ABar_DD[0][1][2]+d_D__ABar_DD[1][0][2])\n"\
    "						   +gammaBar_UU[0][2]⋅(d_D__ABar_DD[0][2][2]+d_D__ABar_DD[2][0][2])\n"\
    "						   +gammaBar_UU[1][2]⋅(d_D__ABar_DD[1][2][2]+d_D__ABar_DD[2][1][2])∎;\n"

  //###################################################################################################################################################################################################

    //compute RBar (requires COMPUTE__gammaBar_UU and includes d_a GammaBar^b, d_ab gammaBar_cd and GammaBar^abc; implemented for real and complex case)
  #define COMPUTE__RBar\
      /*compute d_a GammaBar^b*/\
    COMPUTE__d_D__GammaBar_U\
    \
      /*compute d_ab gammaBar_cd*/\
    COMPUTE__d_DD__gammaBar_DD\
    \
      /*compute GammaBar^abc*/\
    COMPUTE__GammaBar_UUU\
    \
      /*compute RBar (see @D89)*/\
    S_REAL_OR_COMPLEX"\n"\
    "  RBar=∎-gammaBar_UU[0][0]⋅( .5*(gammaBar_UU[0][0]⋅d_DD__gammaBar_DD[0][0][0][0]+gammaBar_UU[1][1]⋅d_DD__gammaBar_DD[0][0][1][1]+gammaBar_UU[2][2]⋅d_DD__gammaBar_DD[0][0][2][2])\n"\
    "	                           +    gammaBar_UU[0][1]⋅d_DD__gammaBar_DD[0][0][0][1]+gammaBar_UU[0][2]⋅d_DD__gammaBar_DD[0][0][0][2]+gammaBar_UU[1][2]⋅d_DD__gammaBar_DD[0][0][1][2] )\n"\
    "		     -gammaBar_UU[1][1]⋅( .5*(gammaBar_UU[0][0]⋅d_DD__gammaBar_DD[1][1][0][0]+gammaBar_UU[1][1]⋅d_DD__gammaBar_DD[1][1][1][1]+gammaBar_UU[2][2]⋅d_DD__gammaBar_DD[1][1][2][2])\n"\
    "		  	             			   +    gammaBar_UU[0][1]⋅d_DD__gammaBar_DD[1][1][0][1]+gammaBar_UU[0][2]⋅d_DD__gammaBar_DD[1][1][0][2]+gammaBar_UU[1][2]⋅d_DD__gammaBar_DD[1][1][1][2] )\n"\
    "			   -gammaBar_UU[2][2]⋅( .5*(gammaBar_UU[0][0]⋅d_DD__gammaBar_DD[2][2][0][0]+gammaBar_UU[1][1]⋅d_DD__gammaBar_DD[2][2][1][1]+gammaBar_UU[2][2]⋅d_DD__gammaBar_DD[2][2][2][2])\n"\
    "						                 +    gammaBar_UU[0][1]⋅d_DD__gammaBar_DD[2][2][0][1]+gammaBar_UU[0][2]⋅d_DD__gammaBar_DD[2][2][0][2]+gammaBar_UU[1][2]⋅d_DD__gammaBar_DD[2][2][1][2] )\n"\
    "		  	 -gammaBar_UU[0][1]⋅(     gammaBar_UU[0][0]⋅d_DD__gammaBar_DD[0][1][0][0]+gammaBar_UU[1][1]⋅d_DD__gammaBar_DD[0][1][1][1]+gammaBar_UU[2][2]⋅d_DD__gammaBar_DD[0][1][2][2]\n"\
    "													   +2 *(gammaBar_UU[0][1]⋅d_DD__gammaBar_DD[0][1][0][1]+gammaBar_UU[0][2]⋅d_DD__gammaBar_DD[0][1][0][2]+gammaBar_UU[1][2]⋅d_DD__gammaBar_DD[0][1][1][2]))\n"\
    "			   -gammaBar_UU[0][2]⋅(     gammaBar_UU[0][0]⋅d_DD__gammaBar_DD[0][2][0][0]+gammaBar_UU[1][1]⋅d_DD__gammaBar_DD[0][2][1][1]+gammaBar_UU[2][2]⋅d_DD__gammaBar_DD[0][2][2][2]\n"\
    "			 									     +2 *(gammaBar_UU[0][1]⋅d_DD__gammaBar_DD[0][2][0][1]+gammaBar_UU[0][2]⋅d_DD__gammaBar_DD[0][2][0][2]+gammaBar_UU[1][2]⋅d_DD__gammaBar_DD[0][2][1][2]))\n"\
    "			   -gammaBar_UU[1][2]⋅(     gammaBar_UU[0][0]⋅d_DD__gammaBar_DD[1][2][0][0]+gammaBar_UU[1][1]⋅d_DD__gammaBar_DD[1][2][1][1]+gammaBar_UU[2][2]⋅d_DD__gammaBar_DD[1][2][2][2]\n"\
    "												     +2 *(gammaBar_UU[0][1]⋅d_DD__gammaBar_DD[1][2][0][1]+gammaBar_UU[0][2]⋅d_DD__gammaBar_DD[1][2][0][2]+gammaBar_UU[1][2]⋅d_DD__gammaBar_DD[1][2][1][2]))\n"\
    "        +2*( GammaBar_UUD[0][0][0]⋅GammaBar_UDD[0][0][0]+GammaBar_UUD[0][1][0]⋅GammaBar_UDD[0][1][0]+GammaBar_UUD[0][2][0]⋅GammaBar_UDD[0][2][0]\n"\
    "			   	   +GammaBar_UUD[0][0][1]⋅GammaBar_UDD[1][0][0]+GammaBar_UUD[0][1][1]⋅GammaBar_UDD[1][1][0]+GammaBar_UUD[0][2][1]⋅GammaBar_UDD[1][2][0]\n"\
    "						 +GammaBar_UUD[0][0][2]⋅GammaBar_UDD[2][0][0]+GammaBar_UUD[0][1][2]⋅GammaBar_UDD[2][1][0]+GammaBar_UUD[0][2][2]⋅GammaBar_UDD[2][2][0]\n"\
    "            +GammaBar_UUD[1][0][0]⋅GammaBar_UDD[0][0][1]+GammaBar_UUD[1][1][0]⋅GammaBar_UDD[0][1][1]+GammaBar_UUD[1][2][0]⋅GammaBar_UDD[0][2][1]\n"\
    "						 +GammaBar_UUD[1][0][1]⋅GammaBar_UDD[1][0][1]+GammaBar_UUD[1][1][1]⋅GammaBar_UDD[1][1][1]+GammaBar_UUD[1][2][1]⋅GammaBar_UDD[1][2][1]\n"\
    "						 +GammaBar_UUD[1][0][2]⋅GammaBar_UDD[2][0][1]+GammaBar_UUD[1][1][2]⋅GammaBar_UDD[2][1][1]+GammaBar_UUD[1][2][2]⋅GammaBar_UDD[2][2][1]\n"\
    "            +GammaBar_UUD[2][0][0]⋅GammaBar_UDD[0][0][2]+GammaBar_UUD[2][1][0]⋅GammaBar_UDD[0][1][2]+GammaBar_UUD[2][2][0]⋅GammaBar_UDD[0][2][2]\n"\
    "						 +GammaBar_UUD[2][0][1]⋅GammaBar_UDD[1][0][2]+GammaBar_UUD[2][1][1]⋅GammaBar_UDD[1][1][2]+GammaBar_UUD[2][2][1]⋅GammaBar_UDD[1][2][2]\n"\
    "						 +GammaBar_UUD[2][0][2]⋅GammaBar_UDD[2][0][2]+GammaBar_UUD[2][1][2]⋅GammaBar_UDD[2][1][2]+GammaBar_UUD[2][2][2]⋅GammaBar_UDD[2][2][2])\n"\
    "        +GammaBar_UUU[0][0][0]⋅GammaBar_DDD[0][0][0]+GammaBar_UUU[0][0][1]⋅GammaBar_DDD[0][0][1]+GammaBar_UUU[0][0][2]⋅GammaBar_DDD[0][0][2]\n"\
    "        +GammaBar_UUU[0][1][0]⋅GammaBar_DDD[0][1][0]+GammaBar_UUU[0][1][1]⋅GammaBar_DDD[0][1][1]+GammaBar_UUU[0][1][2]⋅GammaBar_DDD[0][1][2]\n"\
    "        +GammaBar_UUU[0][2][0]⋅GammaBar_DDD[0][2][0]+GammaBar_UUU[0][2][1]⋅GammaBar_DDD[0][2][1]+GammaBar_UUU[0][2][2]⋅GammaBar_DDD[0][2][2]\n"\
    "        +GammaBar_UUU[1][0][0]⋅GammaBar_DDD[1][0][0]+GammaBar_UUU[1][0][1]⋅GammaBar_DDD[1][0][1]+GammaBar_UUU[1][0][2]⋅GammaBar_DDD[1][0][2]\n"\
    "        +GammaBar_UUU[1][1][0]⋅GammaBar_DDD[1][1][0]+GammaBar_UUU[1][1][1]⋅GammaBar_DDD[1][1][1]+GammaBar_UUU[1][1][2]⋅GammaBar_DDD[1][1][2]\n"\
    "        +GammaBar_UUU[1][2][0]⋅GammaBar_DDD[1][2][0]+GammaBar_UUU[1][2][1]⋅GammaBar_DDD[1][2][1]+GammaBar_UUU[1][2][2]⋅GammaBar_DDD[1][2][2]\n"\
    "        +GammaBar_UUU[2][0][0]⋅GammaBar_DDD[2][0][0]+GammaBar_UUU[2][0][1]⋅GammaBar_DDD[2][0][1]+GammaBar_UUU[2][0][2]⋅GammaBar_DDD[2][0][2]\n"\
    "        +GammaBar_UUU[2][1][0]⋅GammaBar_DDD[2][1][0]+GammaBar_UUU[2][1][1]⋅GammaBar_DDD[2][1][1]+GammaBar_UUU[2][1][2]⋅GammaBar_DDD[2][1][2]\n"\
    "        +GammaBar_UUU[2][2][0]⋅GammaBar_DDD[2][2][0]+GammaBar_UUU[2][2][1]⋅GammaBar_DDD[2][2][1]+GammaBar_UUU[2][2][2]⋅GammaBar_DDD[2][2][2]\n"\
    "				 +GammaBar_U[gPosition]"CX"⋅(GammaBar_UDD[0][0][0]+GammaBar_UDD[1][1][0]+GammaBar_UDD[2][2][0])\n"\
    "				 +GammaBar_U[gPosition]"CY"⋅(GammaBar_UDD[0][0][1]+GammaBar_UDD[1][1][1]+GammaBar_UDD[2][2][1])\n"\
    "				 +GammaBar_U[gPosition]"CZ"⋅(GammaBar_UDD[0][0][2]+GammaBar_UDD[1][1][2]+GammaBar_UDD[2][2][2])\n"\
    "				 +d_D__GammaBar_U[0][0]+d_D__GammaBar_U[1][1]+d_D__GammaBar_U[2][2]∎;\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute ^3 R_ab (requires COMPUTE__gammaBar_UU and includes d_a B, d_a GammaBar^b, d_ab B, d_ab gammaBar_cd and GammaBar^ab_c; implemented for real and complex case)
  #define COMPUTE__R_DD\
      /*compute d_a B*/\
    COMPUTE__d_D__B\
    \
      /*compute d_a GammaBar^b*/\
    COMPUTE__d_D__GammaBar_U\
    \
      /*compute d_ab B*/\
    COMPUTE__d_DD__B\
    \
      /*compute d_ab gammaBar_cd*/\
    COMPUTE__d_DD__gammaBar_DD\
    \
      /*compute GammaBar^ab_c*/\
    COMPUTE__GammaBar_UUD\
    \
      /*compute gammaBar^ab d_ab B*/\
    S_REAL_OR_COMPLEX" gammaBarD_DD__B=∎    gammaBar_UU[0][0]⋅d_DD__B[0][0]+gammaBar_UU[1][1]⋅d_DD__B[1][1]+gammaBar_UU[2][2]⋅d_DD__B[2][2]\n"\
    "								            			  +2*(gammaBar_UU[0][1]⋅d_DD__B[0][1]+gammaBar_UU[0][2]⋅d_DD__B[0][2]+gammaBar_UU[1][2]⋅d_DD__B[1][2])∎;\n"\
    \
      /*compute gammaBar^ab d_a B d_b B*/\
    S_REAL_OR_COMPLEX" gammaBarD_D__BD_D__B=∎    gammaBar_UU[0][0]⋅d_D__B[0]⋅d_D__B[0]+gammaBar_UU[1][1]⋅d_D__B[1]⋅d_D__B[1]+gammaBar_UU[2][2]⋅d_D__B[2]⋅d_D__B[2]\n"\
    "								            						 +2*(gammaBar_UU[0][1]⋅d_D__B[0]⋅d_D__B[1]+gammaBar_UU[0][2]⋅d_D__B[0]⋅d_D__B[2]+gammaBar_UU[1][2]⋅d_D__B[1]⋅d_D__B[2])∎;\n"\
    \
      /*compute GammaBar^a*d_a B*/\
    S_REAL_OR_COMPLEX" GammaBarGradB=∎GammaBar_U[gPosition]"CX"⋅d_D__B[0]+GammaBar_U[gPosition]"CY"⋅d_D__B[1]+GammaBar_U[gPosition]"CZ"⋅d_D__B[2]∎;\n"\
    \
      /*compute ^3 R_ab (see @D86 and @D89, and GammaBar_abc+GammaBar_bac=.5*(d_b...+d_c+...-d_a+...+d_a...+d_c...-d_b...)=d_c g_ab)*/\
    S_REAL_OR_COMPLEX" R_DD[3][3];\n"\
    "R_DD[0][0]=∎-     gammaBar_UU[0][1]⋅d_DD__gammaBar_DD[0][1][0][0]-gammaBar_UU[0][2]⋅d_DD__gammaBar_DD[0][2][0][0]-gammaBar_UU[1][2]⋅d_DD__gammaBar_DD[1][2][0][0]\n"\
    "						 +.5*(-gammaBar_UU[0][0]⋅d_DD__gammaBar_DD[0][0][0][0]-gammaBar_UU[1][1]⋅d_DD__gammaBar_DD[1][1][0][0]-gammaBar_UU[2][2]⋅d_DD__gammaBar_DD[2][2][0][0]\n"\
    "						      +GammaBar_U [gPosition]"CX"⋅d_D__gammaBar_DD[0][0][0]+GammaBar_U [gPosition]"CY"⋅d_D__gammaBar_DD[1][0][0]+GammaBar_U [gPosition]"CZ"⋅d_D__gammaBar_DD[2][0][0])\n"\
    "						 +     gammaBar_xx[gPosition]    ⋅d_D__GammaBar_U [0][0]   +gammaBar_xy[gPosition]    ⋅d_D__GammaBar_U [0][1]   +gammaBar_xz[gPosition]    ⋅d_D__GammaBar_U [0][2]\n"\
    "						 +GammaBar_UUD[0][0][0]⋅(d_D__gammaBar_DD[0][0][0]+GammaBar_DDD[0][0][0])\n"\
    "						 +GammaBar_UUD[0][1][0]⋅(d_D__gammaBar_DD[1][0][0]+GammaBar_DDD[0][0][1])\n"\
    "						 +GammaBar_UUD[0][2][0]⋅(d_D__gammaBar_DD[2][0][0]+GammaBar_DDD[0][0][2])\n"\
    "						 +GammaBar_UUD[1][0][0]⋅(d_D__gammaBar_DD[0][0][1]+GammaBar_DDD[0][1][0])\n"\
    "						 +GammaBar_UUD[1][1][0]⋅(d_D__gammaBar_DD[1][0][1]+GammaBar_DDD[0][1][1])\n"\
    "						 +GammaBar_UUD[1][2][0]⋅(d_D__gammaBar_DD[2][0][1]+GammaBar_DDD[0][1][2])\n"\
    "						 +GammaBar_UUD[2][0][0]⋅(d_D__gammaBar_DD[0][0][2]+GammaBar_DDD[0][2][0])\n"\
    "						 +GammaBar_UUD[2][1][0]⋅(d_D__gammaBar_DD[1][0][2]+GammaBar_DDD[0][2][1])\n"\
    "						 +GammaBar_UUD[2][2][0]⋅(d_D__gammaBar_DD[2][0][2]+GammaBar_DDD[0][2][2])\n"\
    "            -2*( d_DD__B[0][0]-2*d_D__B[0]⋅d_D__B[0]\n"\
    "					 			 -GammaBar_UDD[0][0][0]⋅d_D__B[0]-GammaBar_UDD[1][0][0]⋅d_D__B[1]-GammaBar_UDD[2][0][0]⋅d_D__B[2]\n"\
    "								 +gammaBar_xx[gPosition]⋅(gammaBarD_DD__B-GammaBarGradB+2*gammaBarD_D__BD_D__B))∎;\n"\
    "R_DD[1][1]=∎-     gammaBar_UU[0][1]⋅d_DD__gammaBar_DD[0][1][1][1]-gammaBar_UU[0][2]⋅d_DD__gammaBar_DD[0][2][1][1]-gammaBar_UU[1][2]⋅d_DD__gammaBar_DD[1][2][1][1]\n"\
    "						 +.5*(-gammaBar_UU[0][0]⋅d_DD__gammaBar_DD[0][0][1][1]-gammaBar_UU[1][1]⋅d_DD__gammaBar_DD[1][1][1][1]-gammaBar_UU[2][2]⋅d_DD__gammaBar_DD[2][2][1][1]\n"\
    "						      +GammaBar_U [gPosition]"CX"⋅d_D__gammaBar_DD[0][1][1]+GammaBar_U [gPosition]"CY"⋅d_D__gammaBar_DD[1][1][1]+GammaBar_U [gPosition]"CZ"⋅d_D__gammaBar_DD[2][1][1])\n"\
    "						 +     gammaBar_xy[gPosition]    ⋅d_D__GammaBar_U [1][0]   +gammaBar_yy[gPosition]    ⋅d_D__GammaBar_U [1][1]   +gammaBar_yz[gPosition]    ⋅d_D__GammaBar_U [1][2]\n"\
    "						 +GammaBar_UUD[0][0][1]⋅(d_D__gammaBar_DD[0][1][0]+GammaBar_DDD[1][0][0])\n"\
    "						 +GammaBar_UUD[0][1][1]⋅(d_D__gammaBar_DD[1][1][0]+GammaBar_DDD[1][0][1])\n"\
    "						 +GammaBar_UUD[0][2][1]⋅(d_D__gammaBar_DD[2][1][0]+GammaBar_DDD[1][0][2])\n"\
    "						 +GammaBar_UUD[1][0][1]⋅(d_D__gammaBar_DD[0][1][1]+GammaBar_DDD[1][1][0])\n"\
    "						 +GammaBar_UUD[1][1][1]⋅(d_D__gammaBar_DD[1][1][1]+GammaBar_DDD[1][1][1])\n"\
    "						 +GammaBar_UUD[1][2][1]⋅(d_D__gammaBar_DD[2][1][1]+GammaBar_DDD[1][1][2])\n"\
    "						 +GammaBar_UUD[2][0][1]⋅(d_D__gammaBar_DD[0][1][2]+GammaBar_DDD[1][2][0])\n"\
    "						 +GammaBar_UUD[2][1][1]⋅(d_D__gammaBar_DD[1][1][2]+GammaBar_DDD[1][2][1])\n"\
    "						 +GammaBar_UUD[2][2][1]⋅(d_D__gammaBar_DD[2][1][2]+GammaBar_DDD[1][2][2])\n"\
    "            -2*( d_DD__B[1][1]-2*d_D__B[1]⋅d_D__B[1]\n"\
    "								 -GammaBar_UDD[0][1][1]⋅d_D__B[0]-GammaBar_UDD[1][1][1]⋅d_D__B[1]-GammaBar_UDD[2][1][1]⋅d_D__B[2]\n"\
    "								 +gammaBar_yy[gPosition]⋅(gammaBarD_DD__B-GammaBarGradB+2*gammaBarD_D__BD_D__B))∎;\n"\
    "R_DD[2][2]=∎-     gammaBar_UU[0][1]⋅d_DD__gammaBar_DD[0][1][2][2]-gammaBar_UU[0][2]⋅d_DD__gammaBar_DD[0][2][2][2]-gammaBar_UU[1][2]⋅d_DD__gammaBar_DD[1][2][2][2]\n"\
    "						 +.5*(-gammaBar_UU[0][0]⋅d_DD__gammaBar_DD[0][0][2][2]-gammaBar_UU[1][1]⋅d_DD__gammaBar_DD[1][1][2][2]-gammaBar_UU[2][2]⋅d_DD__gammaBar_DD[2][2][2][2]\n"\
    "						      +GammaBar_U [gPosition]"CX"⋅d_D__gammaBar_DD[0][2][2]+GammaBar_U [gPosition]"CY"⋅d_D__gammaBar_DD[1][2][2]+GammaBar_U [gPosition]"CZ"⋅d_D__gammaBar_DD[2][2][2])\n"\
    "					 	 +     gammaBar_xz[gPosition]    ⋅d_D__GammaBar_U [2][0]   +gammaBar_yz[gPosition]    ⋅d_D__GammaBar_U [2][1]   +gammaBar_zz[gPosition]    ⋅d_D__GammaBar_U [2][2]\n"\
    "						 +GammaBar_UUD[0][0][2]⋅(d_D__gammaBar_DD[0][2][0]+GammaBar_DDD[2][0][0])\n"\
    "						 +GammaBar_UUD[0][1][2]⋅(d_D__gammaBar_DD[1][2][0]+GammaBar_DDD[2][0][1])\n"\
    "						 +GammaBar_UUD[0][2][2]⋅(d_D__gammaBar_DD[2][2][0]+GammaBar_DDD[2][0][2])\n"\
    "						 +GammaBar_UUD[1][0][2]⋅(d_D__gammaBar_DD[0][2][1]+GammaBar_DDD[2][1][0])\n"\
    "						 +GammaBar_UUD[1][1][2]⋅(d_D__gammaBar_DD[1][2][1]+GammaBar_DDD[2][1][1])\n"\
    "						 +GammaBar_UUD[1][2][2]⋅(d_D__gammaBar_DD[2][2][1]+GammaBar_DDD[2][1][2])\n"\
    "						 +GammaBar_UUD[2][0][2]⋅(d_D__gammaBar_DD[0][2][2]+GammaBar_DDD[2][2][0])\n"\
    "						 +GammaBar_UUD[2][1][2]⋅(d_D__gammaBar_DD[1][2][2]+GammaBar_DDD[2][2][1])\n"\
    "						 +GammaBar_UUD[2][2][2]⋅(d_D__gammaBar_DD[2][2][2]+GammaBar_DDD[2][2][2])\n"\
    "            -2*( d_DD__B[2][2]-2*d_D__B[2]⋅d_D__B[2]\n"\
    "								 -GammaBar_UDD[0][2][2]⋅d_D__B[0]-GammaBar_UDD[1][2][2]⋅d_D__B[1]-GammaBar_UDD[2][2][2]⋅d_D__B[2]\n"\
    "								 +gammaBar_zz[gPosition]⋅(gammaBarD_DD__B-GammaBarGradB+2*gammaBarD_D__BD_D__B))∎;\n"\
    "R_DD[0][1]=∎-     gammaBar_UU[0][1]⋅d_DD__gammaBar_DD[0][1][0][1]-gammaBar_UU[0][2]⋅d_DD__gammaBar_DD[0][2][0][1]-gammaBar_UU[1][2]⋅d_DD__gammaBar_DD[1][2][0][1]\n"\
    "						 +.5*(-gammaBar_UU[0][0]⋅d_DD__gammaBar_DD[0][0][0][1]-gammaBar_UU[1][1]⋅d_DD__gammaBar_DD[1][1][0][1]-gammaBar_UU[2][2]⋅d_DD__gammaBar_DD[2][2][0][1]\n"\
    "						      +GammaBar_U [gPosition]"CX"⋅d_D__gammaBar_DD[0][0][1]+GammaBar_U [gPosition]"CY"⋅d_D__gammaBar_DD[1][0][1]+GammaBar_U [gPosition]"CZ"⋅d_D__gammaBar_DD[2][0][1]\n"\
    "						      +gammaBar_xx[gPosition]    ⋅d_D__GammaBar_U [1][0]   +gammaBar_xy[gPosition]    ⋅d_D__GammaBar_U [1][1]   +gammaBar_xz[gPosition]    ⋅d_D__GammaBar_U [1][2]\n"\
    "								  +gammaBar_xy[gPosition]    ⋅d_D__GammaBar_U [0][0]   +gammaBar_yy[gPosition]    ⋅d_D__GammaBar_U [0][1]   +gammaBar_yz[gPosition]    ⋅d_D__GammaBar_U [0][2])\n"\
    "						 +GammaBar_UUD[0][0][0]⋅d_D__gammaBar_DD [0][1][0]+GammaBar_UUD[0][1][0]⋅d_D__gammaBar_DD [1][1][0]+GammaBar_UUD[0][2][0]⋅d_D__gammaBar_DD [2][1][0]\n"\
    "            +GammaBar_UUD[0][0][1]⋅     GammaBar_DDD[0][0][0]+GammaBar_UUD[0][1][1]⋅     GammaBar_DDD[0][0][1]+GammaBar_UUD[0][2][1]⋅     GammaBar_DDD[0][0][2]\n"\
    "						 +GammaBar_UUD[1][0][0]⋅d_D__gammaBar_DD [0][1][1]+GammaBar_UUD[1][1][0]⋅d_D__gammaBar_DD [1][1][1]+GammaBar_UUD[1][2][0]⋅d_D__gammaBar_DD [2][1][1]\n"\
    "            +GammaBar_UUD[1][0][1]⋅     GammaBar_DDD[0][1][0]+GammaBar_UUD[1][1][1]⋅     GammaBar_DDD[0][1][1]+GammaBar_UUD[1][2][1]⋅     GammaBar_DDD[0][1][2]\n"\
    "						 +GammaBar_UUD[2][0][0]⋅d_D__gammaBar_DD [0][1][2]+GammaBar_UUD[2][1][0]⋅d_D__gammaBar_DD [1][1][2]+GammaBar_UUD[2][2][0]⋅d_D__gammaBar_DD [2][1][2]\n"\
    "            +GammaBar_UUD[2][0][1]⋅     GammaBar_DDD[0][2][0]+GammaBar_UUD[2][1][1]⋅     GammaBar_DDD[0][2][1]+GammaBar_UUD[2][2][1]⋅     GammaBar_DDD[0][2][2]\n"\
    "            -2*( d_DD__B[0][1]-2*d_D__B[0]⋅d_D__B[1]\n"\
    "								 -GammaBar_UDD[0][0][1]⋅d_D__B[0]-GammaBar_UDD[1][0][1]⋅d_D__B[1]-GammaBar_UDD[2][0][1]⋅d_D__B[2]\n"\
    "								 +gammaBar_xy[gPosition]⋅(gammaBarD_DD__B-GammaBarGradB+2*gammaBarD_D__BD_D__B))∎;\n"\
    "R_DD[0][2]=∎-     gammaBar_UU[0][1]⋅d_DD__gammaBar_DD[0][1][0][2]-gammaBar_UU[0][2]⋅d_DD__gammaBar_DD[0][2][0][2]-gammaBar_UU[1][2]⋅d_DD__gammaBar_DD[1][2][0][2]\n"\
    "						 +.5*(-gammaBar_UU[0][0]⋅d_DD__gammaBar_DD[0][0][0][2]-gammaBar_UU[1][1]⋅d_DD__gammaBar_DD[1][1][0][2]-gammaBar_UU[2][2]⋅d_DD__gammaBar_DD[2][2][0][2]\n"\
    "						      +GammaBar_U [gPosition]"CX"⋅d_D__gammaBar_DD[0][0][2]+GammaBar_U [gPosition]"CY"⋅d_D__gammaBar_DD[1][0][2]+GammaBar_U [gPosition]"CZ"⋅d_D__gammaBar_DD[2][0][2]\n"\
    "						      +gammaBar_xx[gPosition]    ⋅d_D__GammaBar_U [2][0]   +gammaBar_xy[gPosition]    ⋅d_D__GammaBar_U [2][1]   +gammaBar_xz[gPosition]    ⋅d_D__GammaBar_U [2][2]\n"\
    "								  +gammaBar_xz[gPosition]    ⋅d_D__GammaBar_U [0][0]   +gammaBar_yz[gPosition]    ⋅d_D__GammaBar_U [0][1]   +gammaBar_zz[gPosition]    ⋅d_D__GammaBar_U [0][2])\n"\
    "						 +GammaBar_UUD[0][0][0]⋅d_D__gammaBar_DD [0][2][0]+GammaBar_UUD[0][1][0]⋅d_D__gammaBar_DD [1][2][0]+GammaBar_UUD[0][2][0]⋅d_D__gammaBar_DD [2][2][0]\n"\
    "            +GammaBar_UUD[0][0][2]⋅     GammaBar_DDD[0][0][0]+GammaBar_UUD[0][1][2]⋅     GammaBar_DDD[0][0][1]+GammaBar_UUD[0][2][2]⋅     GammaBar_DDD[0][0][2]\n"\
    "						 +GammaBar_UUD[1][0][0]⋅d_D__gammaBar_DD [0][2][1]+GammaBar_UUD[1][1][0]⋅d_D__gammaBar_DD [1][2][1]+GammaBar_UUD[1][2][0]⋅d_D__gammaBar_DD [2][2][1]\n"\
    "            +GammaBar_UUD[1][0][2]⋅     GammaBar_DDD[0][1][0]+GammaBar_UUD[1][1][2]⋅     GammaBar_DDD[0][1][1]+GammaBar_UUD[1][2][2]⋅     GammaBar_DDD[0][1][2]\n"\
    "						 +GammaBar_UUD[2][0][0]⋅d_D__gammaBar_DD [0][2][2]+GammaBar_UUD[2][1][0]⋅d_D__gammaBar_DD [1][2][2]+GammaBar_UUD[2][2][0]⋅d_D__gammaBar_DD [2][2][2]\n"\
    "            +GammaBar_UUD[2][0][2]⋅     GammaBar_DDD[0][2][0]+GammaBar_UUD[2][1][2]⋅     GammaBar_DDD[0][2][1]+GammaBar_UUD[2][2][2]⋅     GammaBar_DDD[0][2][2]\n"\
    "            -2*( d_DD__B[0][2]-2*d_D__B[0]⋅d_D__B[2]\n"\
    "								 -GammaBar_UDD[0][0][2]⋅d_D__B[0]-GammaBar_UDD[1][0][2]⋅d_D__B[1]-GammaBar_UDD[2][0][2]⋅d_D__B[2]\n"\
    "								 +gammaBar_xz[gPosition]⋅(gammaBarD_DD__B-GammaBarGradB+2*gammaBarD_D__BD_D__B))∎;\n"\
    "R_DD[1][2]=∎-     gammaBar_UU[0][1]⋅d_DD__gammaBar_DD[0][1][1][2]-gammaBar_UU[0][2]⋅d_DD__gammaBar_DD[0][2][1][2]-gammaBar_UU[1][2]⋅d_DD__gammaBar_DD[1][2][1][2]\n"\
    "						 +.5*(-gammaBar_UU[0][0]⋅d_DD__gammaBar_DD[0][0][1][2]-gammaBar_UU[1][1]⋅d_DD__gammaBar_DD[1][1][1][2]-gammaBar_UU[2][2]⋅d_DD__gammaBar_DD[2][2][1][2]\n"\
    "						      +GammaBar_U [gPosition]"CX"⋅d_D__gammaBar_DD[0][1][2]+GammaBar_U [gPosition]"CY"⋅d_D__gammaBar_DD[1][1][2]+GammaBar_U [gPosition]"CZ"⋅d_D__gammaBar_DD[2][1][2]\n"\
    "						      +gammaBar_xy[gPosition]    ⋅d_D__GammaBar_U [2][0]   +gammaBar_yy[gPosition]    ⋅d_D__GammaBar_U [2][1]   +gammaBar_yz[gPosition]    ⋅d_D__GammaBar_U [2][2]\n"\
    "								  +gammaBar_xz[gPosition]    ⋅d_D__GammaBar_U [1][0]   +gammaBar_yz[gPosition]    ⋅d_D__GammaBar_U [1][1]   +gammaBar_zz[gPosition]    ⋅d_D__GammaBar_U [1][2])\n"\
    "						 +GammaBar_UUD[0][0][1]⋅d_D__gammaBar_DD [0][2][0]+GammaBar_UUD[0][1][1]⋅d_D__gammaBar_DD [1][2][0]+GammaBar_UUD[0][2][1]⋅d_D__gammaBar_DD [2][2][0]\n"\
    "            +GammaBar_UUD[0][0][2]⋅     GammaBar_DDD[1][0][0]+GammaBar_UUD[0][1][2]⋅     GammaBar_DDD[1][0][1]+GammaBar_UUD[0][2][2]⋅     GammaBar_DDD[1][0][2]\n"\
    "						 +GammaBar_UUD[1][0][1]⋅d_D__gammaBar_DD [0][2][1]+GammaBar_UUD[1][1][1]⋅d_D__gammaBar_DD [1][2][1]+GammaBar_UUD[1][2][1]⋅d_D__gammaBar_DD [2][2][1]\n"\
    "            +GammaBar_UUD[1][0][2]⋅     GammaBar_DDD[1][1][0]+GammaBar_UUD[1][1][2]⋅     GammaBar_DDD[1][1][1]+GammaBar_UUD[1][2][2]⋅     GammaBar_DDD[1][1][2]\n"\
    "						 +GammaBar_UUD[2][0][1]⋅d_D__gammaBar_DD [0][2][2]+GammaBar_UUD[2][1][1]⋅d_D__gammaBar_DD [1][2][2]+GammaBar_UUD[2][2][1]⋅d_D__gammaBar_DD [2][2][2]\n"\
    "            +GammaBar_UUD[2][0][2]⋅     GammaBar_DDD[1][2][0]+GammaBar_UUD[2][1][2]⋅     GammaBar_DDD[1][2][1]+GammaBar_UUD[2][2][2]⋅     GammaBar_DDD[1][2][2]\n"\
    "            -2*( d_DD__B[1][2]-2*d_D__B[1]⋅d_D__B[2]\n"\
    "								 -GammaBar_UDD[0][1][2]⋅d_D__B[0]-GammaBar_UDD[1][1][2]⋅d_D__B[1]-GammaBar_UDD[2][1][2]⋅d_D__B[2]\n"\
    "								 +gammaBar_yz[gPosition]⋅(gammaBarD_DD__B-GammaBarGradB+2*gammaBarD_D__BD_D__B))∎;\n"\
    "R_DD[1][0]=R_DD[0][1];"\
    "R_DD[2][0]=R_DD[0][2];"\
    "R_DD[2][1]=R_DD[1][2];"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute ^3 R (requires COMPUTE__R_DD and includes eM4B=e^(-4*B); implemented for real and complex case)
  #define COMPUTE__R\
      /*compute e^(-4*B)*/\
    COMPUTE__eM4B\
    \
    S_REAL_OR_COMPLEX" R;\n"\
    "R=∎eM4B⋅(    gammaBar_UU[0][0]⋅R_DD[0][0]+gammaBar_UU[1][1]⋅R_DD[1][1]+gammaBar_UU[2][2]⋅R_DD[2][2]\n"\
    "		 		  +2*(gammaBar_UU[0][1]⋅R_DD[0][1]+gammaBar_UU[0][2]⋅R_DD[0][2]+gammaBar_UU[1][2]⋅R_DD[1][2]))∎;\n"

  //###################################################################################################################################################################################################

    //compute 2./3*grad_a beta^a (f=factor; implemented for real and complex case)
  #define COMPUTE__FDivbeta_U\
    S_REAL_OR_COMPLEX" fDivbeta_U=2./3*(d_D__beta_U[0][0]+d_D__beta_U[1][1]+d_D__beta_U[2][2]);\n"

  //###################################################################################################################################################################################################

    //compute F_ab at gXP1YZ,gXM1YZ,gXYP1Z,gXYM1Z,gXYZP1,gXYZM1, where only the nontrivial F_01,F_02,F_12 are evaluated (implemented for real and complex case)
  #define	COMPUTE__F1_DD\
      /*compute F_ab at gXP1YZ*/\
    S_REAL_OR_COMPLEX" FXP1_DD[3][3];\n"\
    "FXP1_DD[0][1]=(A_D[gXP2YZ   ]"CY"-A_D[gPosition]"CY")*i2DA.x-(A_D[gXP1YP1Z ]"CX"-A_D[gXP1YM1Z ]"CX")*i2DA.y;\n"\
    "FXP1_DD[0][2]=(A_D[gXP2YZ   ]"CZ"-A_D[gPosition]"CZ")*i2DA.x-(A_D[gXP1YZP1 ]"CX"-A_D[gXP1YZM1 ]"CX")*i2DA.z;\n"\
    "FXP1_DD[1][2]=(A_D[gXP1YP1Z ]"CZ"-A_D[gXP1YM1Z ]"CZ")*i2DA.y-(A_D[gXP1YZP1 ]"CY"-A_D[gXP1YZM1 ]"CY")*i2DA.z;\n"\
    \
      /*compute F_ab at gXM1YZ*/\
    S_REAL_OR_COMPLEX" FXM1_DD[3][3];\n"\
    "FXM1_DD[0][1]=(A_D[gPosition]"CY"-A_D[gXM2YZ   ]"CY")*i2DA.x-(A_D[gXM1YP1Z ]"CX"-A_D[gXM1YM1Z ]"CX")*i2DA.y;\n"\
    "FXM1_DD[0][2]=(A_D[gPosition]"CZ"-A_D[gXM2YZ   ]"CZ")*i2DA.x-(A_D[gXM1YZP1 ]"CX"-A_D[gXM1YZM1 ]"CX")*i2DA.z;\n"\
    "FXM1_DD[1][2]=(A_D[gXM1YP1Z ]"CZ"-A_D[gXM1YM1Z ]"CZ")*i2DA.y-(A_D[gXM1YZP1 ]"CY"-A_D[gXM1YZM1 ]"CY")*i2DA.z;\n"\
    \
      /*compute F_ab at gXYP1Z*/\
    S_REAL_OR_COMPLEX" FYP1_DD[3][3];\n"\
    "FYP1_DD[0][1]=(A_D[gXP1YP1Z ]"CY"-A_D[gXM1YP1Z ]"CY")*i2DA.x-(A_D[gXYP2Z   ]"CX"-A_D[gPosition]"CX")*i2DA.y;\n"\
    "FYP1_DD[0][2]=(A_D[gXP1YP1Z ]"CZ"-A_D[gXM1YP1Z ]"CZ")*i2DA.x-(A_D[gXYP1ZP1 ]"CX"-A_D[gXYP1ZM1 ]"CX")*i2DA.z;\n"\
    "FYP1_DD[1][2]=(A_D[gXYP2Z   ]"CZ"-A_D[gPosition]"CZ")*i2DA.y-(A_D[gXYP1ZP1 ]"CY"-A_D[gXYP1ZM1 ]"CY")*i2DA.z;\n"\
    \
      /*compute F_ab at gXYM1Z*/\
    S_REAL_OR_COMPLEX" FYM1_DD[3][3];\n"\
    "FYM1_DD[0][1]=(A_D[gXP1YM1Z ]"CY"-A_D[gXM1YM1Z ]"CY")*i2DA.x-(A_D[gPosition]"CX"-A_D[gXYM2Z   ]"CX")*i2DA.y;\n"\
    "FYM1_DD[0][2]=(A_D[gXP1YM1Z ]"CZ"-A_D[gXM1YM1Z ]"CZ")*i2DA.x-(A_D[gXYM1ZP1 ]"CX"-A_D[gXYM1ZM1 ]"CX")*i2DA.z;\n"\
    "FYM1_DD[1][2]=(A_D[gPosition]"CZ"-A_D[gXYM2Z   ]"CZ")*i2DA.y-(A_D[gXYM1ZP1 ]"CY"-A_D[gXYM1ZM1 ]"CY")*i2DA.z;\n"\
    \
      /*compute F_ab at gXYZP1*/\
    S_REAL_OR_COMPLEX" FZP1_DD[3][3];\n"\
    "FZP1_DD[0][1]=(A_D[gXP1YZP1 ]"CY"-A_D[gXM1YZP1 ]"CY")*i2DA.x-(A_D[gXYP1ZP1 ]"CX"-A_D[gXYM1ZP1 ]"CX")*i2DA.y;\n"\
    "FZP1_DD[0][2]=(A_D[gXP1YZP1 ]"CZ"-A_D[gXM1YZP1 ]"CZ")*i2DA.x-(A_D[gXYZP2   ]"CX"-A_D[gPosition]"CX")*i2DA.z;\n"\
    "FZP1_DD[1][2]=(A_D[gXYP1ZP1 ]"CZ"-A_D[gXYM1ZP1 ]"CZ")*i2DA.y-(A_D[gXYZP2   ]"CY"-A_D[gPosition]"CY")*i2DA.z;\n"\
    \
      /*compute F_ab at gXYZM1*/\
    S_REAL_OR_COMPLEX" FZM1_DD[3][3];\n"\
    "FZM1_DD[0][1]=(A_D[gXP1YZM1 ]"CY"-A_D[gXM1YZM1 ]"CY")*i2DA.x-(A_D[gXYP1ZM1 ]"CX"-A_D[gXYM1ZM1 ]"CX")*i2DA.y;\n"\
    "FZM1_DD[0][2]=(A_D[gXP1YZM1 ]"CZ"-A_D[gXM1YZM1 ]"CZ")*i2DA.x-(A_D[gPosition]"CX"-A_D[gXYZM2   ]"CX")*i2DA.z;\n"\
    "FZM1_DD[1][2]=(A_D[gXYP1ZM1 ]"CZ"-A_D[gXYM1ZM1 ]"CZ")*i2DA.y-(A_D[gPosition]"CY"-A_D[gXYZM2   ]"CY")*i2DA.z;\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    /*compute gammaBar, i.e. the determinant of gammaBar_ab, as shown in (@A03.2) at gXP1YZ,gXM1YZ,gXYP1Z,gXYM1Z,gXYZP1,gXYZM1 (we do not simply assume gammaBar=1 here to take possible
      constraint violations into account; implemented for real and complex case)*/
  #define COMPUTE__gammaBar1\
      /*compute gammaBar at gXP1YZ*/\
    S_REAL_OR_COMPLEX" gammaBarXP1=∎ gammaBar_xx[gXP1YZ]⋅gammaBar_yy[gXP1YZ]⋅gammaBar_zz[gXP1YZ]+2*gammaBar_xy[gXP1YZ]⋅gammaBar_yz[gXP1YZ]⋅gammaBar_xz[gXP1YZ]\n"\
    "                               -gammaBar_xx[gXP1YZ]⋅gammaBar_yz[gXP1YZ]⋅gammaBar_yz[gXP1YZ]-  gammaBar_yy[gXP1YZ]⋅gammaBar_xz[gXP1YZ]⋅gammaBar_xz[gXP1YZ]\n"\
    "                               -gammaBar_zz[gXP1YZ]⋅gammaBar_xy[gXP1YZ]⋅gammaBar_xy[gXP1YZ]∎;\n"\
    \
      /*compute gammaBar at gXM1YZ*/\
    S_REAL_OR_COMPLEX" gammaBarXM1=∎ gammaBar_xx[gXM1YZ]⋅gammaBar_yy[gXM1YZ]⋅gammaBar_zz[gXM1YZ]+2*gammaBar_xy[gXM1YZ]⋅gammaBar_yz[gXM1YZ]⋅gammaBar_xz[gXM1YZ]\n"\
    "                               -gammaBar_xx[gXM1YZ]⋅gammaBar_yz[gXM1YZ]⋅gammaBar_yz[gXM1YZ]-  gammaBar_yy[gXM1YZ]⋅gammaBar_xz[gXM1YZ]⋅gammaBar_xz[gXM1YZ]\n"\
    "                               -gammaBar_zz[gXM1YZ]⋅gammaBar_xy[gXM1YZ]⋅gammaBar_xy[gXM1YZ]∎;\n"\
    \
      /*compute gammaBar at gXYP1Z*/\
    S_REAL_OR_COMPLEX" gammaBarYP1=∎ gammaBar_xx[gXYP1Z]⋅gammaBar_yy[gXYP1Z]⋅gammaBar_zz[gXYP1Z]+2*gammaBar_xy[gXYP1Z]⋅gammaBar_yz[gXYP1Z]⋅gammaBar_xz[gXYP1Z]\n"\
    "                               -gammaBar_xx[gXYP1Z]⋅gammaBar_yz[gXYP1Z]⋅gammaBar_yz[gXYP1Z]-  gammaBar_yy[gXYP1Z]⋅gammaBar_xz[gXYP1Z]⋅gammaBar_xz[gXYP1Z]\n"\
    "                               -gammaBar_zz[gXYP1Z]⋅gammaBar_xy[gXYP1Z]⋅gammaBar_xy[gXYP1Z]∎;\n"\
    \
      /*compute gammaBar at gXYM1Z*/\
    S_REAL_OR_COMPLEX" gammaBarYM1=∎ gammaBar_xx[gXYM1Z]⋅gammaBar_yy[gXYM1Z]⋅gammaBar_zz[gXYM1Z]+2*gammaBar_xy[gXYM1Z]⋅gammaBar_yz[gXYM1Z]⋅gammaBar_xz[gXYM1Z]\n"\
    "                               -gammaBar_xx[gXYM1Z]⋅gammaBar_yz[gXYM1Z]⋅gammaBar_yz[gXYM1Z]-  gammaBar_yy[gXYM1Z]⋅gammaBar_xz[gXYM1Z]⋅gammaBar_xz[gXYM1Z]\n"\
    "                               -gammaBar_zz[gXYM1Z]⋅gammaBar_xy[gXYM1Z]⋅gammaBar_xy[gXYM1Z]∎;\n"\
    \
      /*compute gammaBar at gXYZP1*/\
    S_REAL_OR_COMPLEX" gammaBarZP1=∎ gammaBar_xx[gXYZP1]⋅gammaBar_yy[gXYZP1]⋅gammaBar_zz[gXYZP1]+2*gammaBar_xy[gXYZP1]⋅gammaBar_yz[gXYZP1]⋅gammaBar_xz[gXYZP1]\n"\
    "                               -gammaBar_xx[gXYZP1]⋅gammaBar_yz[gXYZP1]⋅gammaBar_yz[gXYZP1]-  gammaBar_yy[gXYZP1]⋅gammaBar_xz[gXYZP1]⋅gammaBar_xz[gXYZP1]\n"\
    "                               -gammaBar_zz[gXYZP1]⋅gammaBar_xy[gXYZP1]⋅gammaBar_xy[gXYZP1]∎;\n"\
    \
      /*compute gammaBar at gXYZM1*/\
    S_REAL_OR_COMPLEX" gammaBarZM1=∎ gammaBar_xx[gXYZM1]⋅gammaBar_yy[gXYZM1]⋅gammaBar_zz[gXYZM1]+2*gammaBar_xy[gXYZM1]⋅gammaBar_yz[gXYZM1]⋅gammaBar_xz[gXYZM1]\n"\
    "                               -gammaBar_xx[gXYZM1]⋅gammaBar_yz[gXYZM1]⋅gammaBar_yz[gXYZM1]-  gammaBar_yy[gXYZM1]⋅gammaBar_xz[gXYZM1]⋅gammaBar_xz[gXYZM1]\n"\
    "                               -gammaBar_zz[gXYZM1]⋅gammaBar_xy[gXYZM1]⋅gammaBar_xy[gXYZM1]∎;\n"

  //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    //compute gammaBar^ab as shown in (@A03.3) at gXP1YZ,gXM1YZ,gXYP1Z,gXYM1Z,gXYZP1,gXYZM1 (includes one and gammaBar there; implemented for real and complex case)
  #define COMPUTE__gammaBar1_UU\
      /*compute 1/gammaBar at gXP1YZ,gXM1YZ,gXYP1Z,gXYM1Z,gXYZP1,gXYZM1*/\
    ONE\
    COMPUTE__gammaBar1\
    S_REAL_OR_COMPLEX" i__gammaBarXP1=∎one÷gammaBarXP1∎,\n"\
    "				           i__gammaBarXM1=∎one÷gammaBarXM1∎,\n"\
    "				           i__gammaBarYP1=∎one÷gammaBarYP1∎,\n"\
    "				           i__gammaBarYM1=∎one÷gammaBarYM1∎,\n"\
    "				           i__gammaBarZP1=∎one÷gammaBarZP1∎,\n"\
    "				           i__gammaBarZM1=∎one÷gammaBarZM1∎;\n"\
    \
      /*compute gammaBar^ab at gXP1YZ*/\
    S_REAL_OR_COMPLEX" gammaBarXP1_UU[3][3];\n"\
    "gammaBarXP1_UU[0][0]=∎i__gammaBarXP1⋅(gammaBar_yy[gXP1YZ]⋅gammaBar_zz[gXP1YZ]-gammaBar_yz[gXP1YZ]⋅gammaBar_yz[gXP1YZ])∎;\n"\
    "gammaBarXP1_UU[1][1]=∎i__gammaBarXP1⋅(gammaBar_xx[gXP1YZ]⋅gammaBar_zz[gXP1YZ]-gammaBar_xz[gXP1YZ]⋅gammaBar_xz[gXP1YZ])∎;\n"\
    "gammaBarXP1_UU[2][2]=∎i__gammaBarXP1⋅(gammaBar_xx[gXP1YZ]⋅gammaBar_yy[gXP1YZ]-gammaBar_xy[gXP1YZ]⋅gammaBar_xy[gXP1YZ])∎;\n"\
    "gammaBarXP1_UU[0][1]=∎i__gammaBarXP1⋅(gammaBar_xz[gXP1YZ]⋅gammaBar_yz[gXP1YZ]-gammaBar_xy[gXP1YZ]⋅gammaBar_zz[gXP1YZ])∎;\n"\
    "gammaBarXP1_UU[0][2]=∎i__gammaBarXP1⋅(gammaBar_xy[gXP1YZ]⋅gammaBar_yz[gXP1YZ]-gammaBar_xz[gXP1YZ]⋅gammaBar_yy[gXP1YZ])∎;\n"\
    "gammaBarXP1_UU[1][2]=∎i__gammaBarXP1⋅(gammaBar_xy[gXP1YZ]⋅gammaBar_xz[gXP1YZ]-gammaBar_xx[gXP1YZ]⋅gammaBar_yz[gXP1YZ])∎;\n"\
    "gammaBarXP1_UU[1][0]=gammaBarXP1_UU[0][1]; gammaBarXP1_UU[2][0]=gammaBarXP1_UU[0][2]; gammaBarXP1_UU[2][1]=gammaBarXP1_UU[1][2];\n"\
    \
      /*compute gammaBar^ab at gXM1YZ*/\
    S_REAL_OR_COMPLEX" gammaBarXM1_UU[3][3];\n"\
    "gammaBarXM1_UU[0][0]=∎i__gammaBarXM1⋅(gammaBar_yy[gXM1YZ]⋅gammaBar_zz[gXM1YZ]-gammaBar_yz[gXM1YZ]⋅gammaBar_yz[gXM1YZ])∎;\n"\
    "gammaBarXM1_UU[1][1]=∎i__gammaBarXM1⋅(gammaBar_xx[gXM1YZ]⋅gammaBar_zz[gXM1YZ]-gammaBar_xz[gXM1YZ]⋅gammaBar_xz[gXM1YZ])∎;\n"\
    "gammaBarXM1_UU[2][2]=∎i__gammaBarXM1⋅(gammaBar_xx[gXM1YZ]⋅gammaBar_yy[gXM1YZ]-gammaBar_xy[gXM1YZ]⋅gammaBar_xy[gXM1YZ])∎;\n"\
    "gammaBarXM1_UU[0][1]=∎i__gammaBarXM1⋅(gammaBar_xz[gXM1YZ]⋅gammaBar_yz[gXM1YZ]-gammaBar_xy[gXM1YZ]⋅gammaBar_zz[gXM1YZ])∎;\n"\
    "gammaBarXM1_UU[0][2]=∎i__gammaBarXM1⋅(gammaBar_xy[gXM1YZ]⋅gammaBar_yz[gXM1YZ]-gammaBar_xz[gXM1YZ]⋅gammaBar_yy[gXM1YZ])∎;\n"\
    "gammaBarXM1_UU[1][2]=∎i__gammaBarXM1⋅(gammaBar_xy[gXM1YZ]⋅gammaBar_xz[gXM1YZ]-gammaBar_xx[gXM1YZ]⋅gammaBar_yz[gXM1YZ])∎;\n"\
    "gammaBarXM1_UU[1][0]=gammaBarXM1_UU[0][1]; gammaBarXM1_UU[2][0]=gammaBarXM1_UU[0][2]; gammaBarXM1_UU[2][1]=gammaBarXM1_UU[1][2];\n"\
    \
      /*compute gammaBar^ab at gXYP1Z*/\
    S_REAL_OR_COMPLEX" gammaBarYP1_UU[3][3];\n"\
    "gammaBarYP1_UU[0][0]=∎i__gammaBarYP1⋅(gammaBar_yy[gXYP1Z]⋅gammaBar_zz[gXYP1Z]-gammaBar_yz[gXYP1Z]⋅gammaBar_yz[gXYP1Z])∎;\n"\
    "gammaBarYP1_UU[1][1]=∎i__gammaBarYP1⋅(gammaBar_xx[gXYP1Z]⋅gammaBar_zz[gXYP1Z]-gammaBar_xz[gXYP1Z]⋅gammaBar_xz[gXYP1Z])∎;\n"\
    "gammaBarYP1_UU[2][2]=∎i__gammaBarYP1⋅(gammaBar_xx[gXYP1Z]⋅gammaBar_yy[gXYP1Z]-gammaBar_xy[gXYP1Z]⋅gammaBar_xy[gXYP1Z])∎;\n"\
    "gammaBarYP1_UU[0][1]=∎i__gammaBarYP1⋅(gammaBar_xz[gXYP1Z]⋅gammaBar_yz[gXYP1Z]-gammaBar_xy[gXYP1Z]⋅gammaBar_zz[gXYP1Z])∎;\n"\
    "gammaBarYP1_UU[0][2]=∎i__gammaBarYP1⋅(gammaBar_xy[gXYP1Z]⋅gammaBar_yz[gXYP1Z]-gammaBar_xz[gXYP1Z]⋅gammaBar_yy[gXYP1Z])∎;\n"\
    "gammaBarYP1_UU[1][2]=∎i__gammaBarYP1⋅(gammaBar_xy[gXYP1Z]⋅gammaBar_xz[gXYP1Z]-gammaBar_xx[gXYP1Z]⋅gammaBar_yz[gXYP1Z])∎;\n"\
    "gammaBarYP1_UU[1][0]=gammaBarYP1_UU[0][1]; gammaBarYP1_UU[2][0]=gammaBarYP1_UU[0][2]; gammaBarYP1_UU[2][1]=gammaBarYP1_UU[1][2];\n"\
    \
      /*compute gammaBar^ab at gXYM1Z*/\
    S_REAL_OR_COMPLEX" gammaBarYM1_UU[3][3];\n"\
    "gammaBarYM1_UU[0][0]=∎i__gammaBarYM1⋅(gammaBar_yy[gXYM1Z]⋅gammaBar_zz[gXYM1Z]-gammaBar_yz[gXYM1Z]⋅gammaBar_yz[gXYM1Z])∎;\n"\
    "gammaBarYM1_UU[1][1]=∎i__gammaBarYM1⋅(gammaBar_xx[gXYM1Z]⋅gammaBar_zz[gXYM1Z]-gammaBar_xz[gXYM1Z]⋅gammaBar_xz[gXYM1Z])∎;\n"\
    "gammaBarYM1_UU[2][2]=∎i__gammaBarYM1⋅(gammaBar_xx[gXYM1Z]⋅gammaBar_yy[gXYM1Z]-gammaBar_xy[gXYM1Z]⋅gammaBar_xy[gXYM1Z])∎;\n"\
    "gammaBarYM1_UU[0][1]=∎i__gammaBarYM1⋅(gammaBar_xz[gXYM1Z]⋅gammaBar_yz[gXYM1Z]-gammaBar_xy[gXYM1Z]⋅gammaBar_zz[gXYM1Z])∎;\n"\
    "gammaBarYM1_UU[0][2]=∎i__gammaBarYM1⋅(gammaBar_xy[gXYM1Z]⋅gammaBar_yz[gXYM1Z]-gammaBar_xz[gXYM1Z]⋅gammaBar_yy[gXYM1Z])∎;\n"\
    "gammaBarYM1_UU[1][2]=∎i__gammaBarYM1⋅(gammaBar_xy[gXYM1Z]⋅gammaBar_xz[gXYM1Z]-gammaBar_xx[gXYM1Z]⋅gammaBar_yz[gXYM1Z])∎;\n"\
    "gammaBarYM1_UU[1][0]=gammaBarYM1_UU[0][1]; gammaBarYM1_UU[2][0]=gammaBarYM1_UU[0][2]; gammaBarYM1_UU[2][1]=gammaBarYM1_UU[1][2];\n"\
    \
      /*compute gammaBar^ab at gXYZP1*/\
    S_REAL_OR_COMPLEX" gammaBarZP1_UU[3][3];\n"\
    "gammaBarZP1_UU[0][0]=∎i__gammaBarZP1⋅(gammaBar_yy[gXYZP1]⋅gammaBar_zz[gXYZP1]-gammaBar_yz[gXYZP1]⋅gammaBar_yz[gXYZP1])∎;\n"\
    "gammaBarZP1_UU[1][1]=∎i__gammaBarZP1⋅(gammaBar_xx[gXYZP1]⋅gammaBar_zz[gXYZP1]-gammaBar_xz[gXYZP1]⋅gammaBar_xz[gXYZP1])∎;\n"\
    "gammaBarZP1_UU[2][2]=∎i__gammaBarZP1⋅(gammaBar_xx[gXYZP1]⋅gammaBar_yy[gXYZP1]-gammaBar_xy[gXYZP1]⋅gammaBar_xy[gXYZP1])∎;\n"\
    "gammaBarZP1_UU[0][1]=∎i__gammaBarZP1⋅(gammaBar_xz[gXYZP1]⋅gammaBar_yz[gXYZP1]-gammaBar_xy[gXYZP1]⋅gammaBar_zz[gXYZP1])∎;\n"\
    "gammaBarZP1_UU[0][2]=∎i__gammaBarZP1⋅(gammaBar_xy[gXYZP1]⋅gammaBar_yz[gXYZP1]-gammaBar_xz[gXYZP1]⋅gammaBar_yy[gXYZP1])∎;\n"\
    "gammaBarZP1_UU[1][2]=∎i__gammaBarZP1⋅(gammaBar_xy[gXYZP1]⋅gammaBar_xz[gXYZP1]-gammaBar_xx[gXYZP1]⋅gammaBar_yz[gXYZP1])∎;\n"\
    "gammaBarZP1_UU[1][0]=gammaBarZP1_UU[0][1]; gammaBarZP1_UU[2][0]=gammaBarZP1_UU[0][2]; gammaBarZP1_UU[2][1]=gammaBarZP1_UU[1][2];\n"\
    \
      /*compute gammaBar^ab at gXYZM1*/\
    S_REAL_OR_COMPLEX" gammaBarZM1_UU[3][3];\n"\
    "gammaBarZM1_UU[0][0]=∎i__gammaBarZM1⋅(gammaBar_yy[gXYZM1]⋅gammaBar_zz[gXYZM1]-gammaBar_yz[gXYZM1]⋅gammaBar_yz[gXYZM1])∎;\n"\
    "gammaBarZM1_UU[1][1]=∎i__gammaBarZM1⋅(gammaBar_xx[gXYZM1]⋅gammaBar_zz[gXYZM1]-gammaBar_xz[gXYZM1]⋅gammaBar_xz[gXYZM1])∎;\n"\
    "gammaBarZM1_UU[2][2]=∎i__gammaBarZM1⋅(gammaBar_xx[gXYZM1]⋅gammaBar_yy[gXYZM1]-gammaBar_xy[gXYZM1]⋅gammaBar_xy[gXYZM1])∎;\n"\
    "gammaBarZM1_UU[0][1]=∎i__gammaBarZM1⋅(gammaBar_xz[gXYZM1]⋅gammaBar_yz[gXYZM1]-gammaBar_xy[gXYZM1]⋅gammaBar_zz[gXYZM1])∎;\n"\
    "gammaBarZM1_UU[0][2]=∎i__gammaBarZM1⋅(gammaBar_xy[gXYZM1]⋅gammaBar_yz[gXYZM1]-gammaBar_xz[gXYZM1]⋅gammaBar_yy[gXYZM1])∎;\n"\
    "gammaBarZM1_UU[1][2]=∎i__gammaBarZM1⋅(gammaBar_xy[gXYZM1]⋅gammaBar_xz[gXYZM1]-gammaBar_xx[gXYZM1]⋅gammaBar_yz[gXYZM1])∎;\n"\
    "gammaBarZM1_UU[1][0]=gammaBarZM1_UU[0][1]; gammaBarZM1_UU[2][0]=gammaBarZM1_UU[0][2]; gammaBarZM1_UU[2][1]=gammaBarZM1_UU[1][2];\n"

  //###################################################################################################################################################################################################
  //###################################################################################################################################################################################################

    //central physics
  #if CARRIER==0

      /*update x via
          x^a+=dT*v^a*/
    "__kernel void update__x(__global "S_VECTOR" *x,__global "S_VECTOR" *v,const "S_REAL" dT)\n"
    OPEN_CL_BEGIN_0_1D
      "x[gPosition].xyz"UPDATE"v[gPosition].xyz;\n"
    OPEN_CL_END,

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

      //update v via
    #if EQUATION==0
      //v^a+=dT*dX^a/r^3
    #elif EQUATION==1
      //v^a+=q*qP*dT*dX^a/(m*r^3)
    #endif
    "__kernel void update__v(__global "S_VECTOR" *v,__global "S_VECTOR" *x,const "S_REAL" dT)\n"
    OPEN_CL_BEGIN_0_1D
      #if EQUATION==0
        S_VECTOR" dX,dV;\n"
        S_REAL"   r2;\n"
        "dV.x=0;\n"
        "dV.y=0;\n"
        "dV.z=0;\n"
        "for (int p=0;p<"QUOTE_VALUE(PARTICLES)";p++)\n"
        "{\n"
        "  dX.xyz=x[gPosition].xyz-x[p].xyz;\n"
        "  r2=dX.x*dX.x+dX.y*dX.y+dX.z*dX.z;\n"
        "  if (r2>2) dV.xyz-=dX.xyz/(r2*sqrt(r2));\n"
        "}\n"
        "v[gPosition].xyz"UPDATE".038"
        #if PRECISION==0
          "f"
        #endif
        "*dV.xyz;\n"
      #else
          //update v
        S_VECTOR" dX,dV;\n"
        S_REAL"   r2,m,q,qP;\n"
        "if (gPosition<"QUOTE_VALUE(PARTICLES)"/2)\n"
        "{\n"
        "	 m=100;\n"
        "  q=1;\n"
        "}\n"
        "else\n"
        "{\n"
        "	 m=1;\n"
        "  q=-1;\n"
        "}\n"
        "dV.x=0;\n"
        "dV.y=0;\n"
        "dV.z=0;\n"
        "for (int p=0;p<"QUOTE_VALUE(PARTICLES)";p++)\n"
        "{\n"
        "  dX.xyz=x[gPosition].xyz-x[p].xyz;\n"
        "  r2=dX.x*dX.x+dX.y*dX.y+dX.z*dX.z;\n"
        "  qP=(-1+2*(p<"QUOTE_VALUE(PARTICLES)"/2));\n"
        "  if (r2>50*(1-q*qP)) dV.xyz+=q*qP*dX.xyz/(r2*sqrt(r2));\n"
        "}\n"
        "v[gPosition].xyz"UPDATE"100*dV.xyz/m;\n"

          //limit absolute value of v
        #define MAX_V 1
        S_REAL" v2=v[gPosition].x*v[gPosition].x+v[gPosition].y*v[gPosition].y+v[gPosition].z*v[gPosition].z;\n"
        "if (v2>"QUOTE_VALUE(MAX_V)"*"QUOTE_VALUE(MAX_V)")\n"
        "{\n"
           S_REAL" factor="QUOTE_VALUE(MAX_V)"/sqrt(v2);\n"
        "  v[gPosition].xyz*=factor;\n"
        "}\n"
      #endif
    OPEN_CL_END,

  #elif CARRIER==1 //##################################################################################################################################################################################
    #if EQUATION==_0 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_012 || EQUATION==_C_012 || EQUATION==_5

      #if EQUATION==_012 || EQUATION==_C_012
          /*compute lambda via (implemented for real and complex case)
              lambda=e^(-4*B)*(...)+1./3*K^2-... (see @D87)*/
        "__kernel void compute__lambda(__global "S_REAL_OR_COMPLEX" *lambda,\n"
        "															 __global "S_REAL_OR_COMPLEX" *phi,\n"
        "														   __global "S_RC_VECTOR"       *A_D,\n"
        "                     				 __global "S_REAL_OR_COMPLEX" *B,\n"
        "											 	 		   __global "S_REAL_OR_COMPLEX" *gammaBar_xx,__global "S_REAL_OR_COMPLEX" *gammaBar_xy,__global "S_REAL_OR_COMPLEX" *gammaBar_xz,\n"
        " 												                                            	 __global "S_REAL_OR_COMPLEX" *gammaBar_yy,__global "S_REAL_OR_COMPLEX" *gammaBar_yz,\n"
        "											                                                                   	 	                       __global "S_REAL_OR_COMPLEX" *gammaBar_zz,\n"
        "                    				   __global "S_REAL_OR_COMPLEX" *K,\n"
        "											         __global "S_REAL_OR_COMPLEX" *ABar_xx    ,__global "S_REAL_OR_COMPLEX" *ABar_xy    ,__global "S_REAL_OR_COMPLEX" *ABar_xz,\n"
        "												                                                 __global "S_REAL_OR_COMPLEX" *ABar_yy    ,__global "S_REAL_OR_COMPLEX" *ABar_yz,\n"
        "											                                                                                             __global "S_REAL_OR_COMPLEX" *ABar_zz,\n"
        "                      			   __global "S_RC_VECTOR"       *GammaBar_U,\n"
        "															 const "S_VECTOR" i2DA,const "S_VECTOR" iDA2)\n"
        OPEN_CL_BEGIN_S12_3D
            //compute d_a A_b
          COMPUTE__d_D__A_D

            //compute d_a B
          COMPUTE__d_D__B

            //compute d_ab B
          COMPUTE__d_DD__B

            //compute gammaBar^ab
          COMPUTE__gammaBar_UU

            //compute ABar^ab
          COMPUTE__ABar_UU

            //compute RBar
          COMPUTE__RBar

            //compute e^(-6*B)
          COMPUTE__eM6B

            //compute e^(-4*B)
          COMPUTE__eM4B

            //compute lambda
          "lambda[gPosition]=∎ eM4B⋅( .5*RBar\n"
          "										 		   +2*( GammaBar_U[gPosition]"CX"⋅(A_D[gPosition]"CX"+2*d_D__B[0])\n"
          "															 +GammaBar_U[gPosition]"CY"⋅(A_D[gPosition]"CY"+2*d_D__B[1])\n"
          "															 +GammaBar_U[gPosition]"CZ"⋅(A_D[gPosition]"CZ"+2*d_D__B[2])\n"
          "									             -gammaBar_UU[0][0]⋅( d_D__A_D[0][0]               +2*d_DD__B[0][0]\n"
          "															 										 +2*( A_D[gPosition]"CX"+  d_D__B[0])⋅d_D__B[0]										         +.5*A_D[gPosition]"CX"⋅A_D[gPosition]"CX")\n"
          "									             -gammaBar_UU[1][1]⋅( d_D__A_D[1][1]               +2*d_DD__B[1][1]\n"
          "																									 +2*( A_D[gPosition]"CY"+  d_D__B[1])⋅d_D__B[1]										         +.5*A_D[gPosition]"CY"⋅A_D[gPosition]"CY")\n"
          "									             -gammaBar_UU[2][2]⋅( d_D__A_D[2][2]               +2*d_DD__B[2][2]\n"
          "																									 +2*( A_D[gPosition]"CZ"+  d_D__B[2])⋅d_D__B[2]								             +.5*A_D[gPosition]"CZ"⋅A_D[gPosition]"CZ")\n"
          "									             -gammaBar_UU[0][1]⋅( d_D__A_D[0][1]+d_D__A_D[1][0]+4*d_DD__B[0][1]\n"
          "																									 +2*((A_D[gPosition]"CX"+2*d_D__B[0])⋅d_D__B[1]+A_D[gPosition]"CY"⋅d_D__B[0])+    A_D[gPosition]"CX"⋅A_D[gPosition]"CY")\n"
          "									             -gammaBar_UU[0][2]⋅( d_D__A_D[0][2]+d_D__A_D[2][0]+4*d_DD__B[0][2]\n"
          "																									 +2*((A_D[gPosition]"CX"+2*d_D__B[0])⋅d_D__B[2]+A_D[gPosition]"CZ"⋅d_D__B[0])+    A_D[gPosition]"CX"⋅A_D[gPosition]"CZ")\n"
          "									             -gammaBar_UU[1][2]⋅( d_D__A_D[1][2]+d_D__A_D[2][1]+4*d_DD__B[1][2]\n"
          "																									 +2*((A_D[gPosition]"CY"+2*d_D__B[1])⋅d_D__B[2]+A_D[gPosition]"CZ"⋅d_D__B[1])+    A_D[gPosition]"CY"⋅A_D[gPosition]"CZ")))\n"
          "									  +K[gPosition]⋅K[gPosition]/3\n"
          "									  -.5*(ABar_xx[gPosition]⋅ABar_UU[0][0]+ABar_yy[gPosition]⋅ABar_UU[1][1]+ABar_zz[gPosition]⋅ABar_UU[2][2])\n"
          "									  -    ABar_xy[gPosition]⋅ABar_UU[0][1]-ABar_xz[gPosition]⋅ABar_UU[0][2]-ABar_yz[gPosition]⋅ABar_UU[1][2]\n"
          "									  +phi[gPosition]⋅eM6B⋅(3*eM6B⋅phi[gPosition]+2*K[gPosition])∎;\n"
        OPEN_CL_END,
      #endif

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        //update (or compute) lambda via
      #if EQUATION==_0 || EQUATION==_5
          //lambda+=dT*mu
        "__kernel void update__lambda(__global   "S_REAL" *lambda,\n"
                                      #if RADIATION_BOUNDARY || DISSIPATION==1
        "															  __global "S_REAL" *lhs,\n"
                                      #endif
        "															__global   "S_REAL" *mu,\n"
        "															const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //i2DA for radiation boundary condition and iDA for numerical dissipation
      #elif EQUATION==_01
          //lambda+=dT*(grad_a E^a-2*phi*lambda) (see (@C59.1))
        "__kernel void update__lambda(__global "S_REAL" *lambda,__global "S_REAL" *lhs,__global "S_REAL" *phi,__global "S_VECTOR" *E_U,const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n"
                                      //iDA for numerical dissipation
      #elif EQUATION==_012_KG || EQUATION==_012_C_KG
          //lambda+=dT/Phi^2*(grad_a E^a-2*phi*lambda) (see (@C63.1); implemented for real and complex case)
        "__kernel void update__lambda(__global "S_REAL_OR_COMPLEX" *lambda,\n"
        "															__global "S_REAL_OR_COMPLEX" *lhs,\n"
        "															__global "S_REAL_OR_COMPLEX" *phi,\n"
        "															__global "S_RC_VECTOR"       *E_U,\n"
        "															__global "S_REAL_OR_COMPLEX" *Phi,\n"
        "															const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      #else
          /*lambda+=dT*(alpha*e^(-6*B)*(grad_a E^a-2*phi*lambda)+beta^a*grad_a lambda) (see (@D53.1); implemented for real and complex case)) or
            lambda =          e^(-4*B)*(...)+1./3*K^2-...                              (see  @D87   ; implemented for real and complex case))*/
        "__kernel void update__lambda(__global   "S_REAL_OR_COMPLEX" *lambda,\n"
                                      #if UPDATE__lambda==0
        "															  __global "S_REAL_OR_COMPLEX" *lhs,\n"
                                      #endif
        "															__global   "S_REAL_OR_COMPLEX" *phi,\n"
                                      #if UPDATE__lambda==1
        "															  __global "S_RC_VECTOR" *A_D,\n"
                                      #else
        "															  __global "S_RC_VECTOR"       *E_U,\n"
        "															  __global "S_REAL_OR_COMPLEX" *alpha,\n"
        "															  __global "S_RC_VECTOR"       *beta_U,\n"
                                      #endif
        "                     				__global   "S_REAL_OR_COMPLEX" *B,\n"
                                      #if UPDATE__lambda==1
        "												 	 		  __global "S_REAL_OR_COMPLEX" *gammaBar_xx,__global "S_REAL_OR_COMPLEX" *gammaBar_xy,__global "S_REAL_OR_COMPLEX" *gammaBar_xz,\n"
        "													                                  	          	__global "S_REAL_OR_COMPLEX" *gammaBar_yy,__global "S_REAL_OR_COMPLEX" *gammaBar_yz,\n"
        "												                                                                                       	 	  __global "S_REAL_OR_COMPLEX" *gammaBar_zz,\n"
        "                     				  __global "S_REAL_OR_COMPLEX" *K,\n"
        "												        __global "S_REAL_OR_COMPLEX" *ABar_xx    ,__global "S_REAL_OR_COMPLEX" *ABar_xy    ,__global "S_REAL_OR_COMPLEX" *ABar_xz,\n"
        "													                                                __global "S_REAL_OR_COMPLEX" *ABar_yy    ,__global "S_REAL_OR_COMPLEX" *ABar_yz,\n"
        "												                                                                                            __global "S_REAL_OR_COMPLEX" *ABar_zz,\n"
        "                        			  __global "S_RC_VECTOR" *GammaBar_U,\n"
                                      #endif
        "															const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA2,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      #endif
      #if EQUATION==_0 || EQUATION==_5
        OPEN_CL_BEGIN_RD0_3D
      #elif EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG
        OPEN_CL_BEGIN_RD1_3D
      #elif UPDATE__lambda==0
        OPEN_CL_BEGIN_RD1_3D
      #else
        OPEN_CL_BEGIN
      #endif
        #if EQUATION==_0 || EQUATION==_5
          "lambda[gPosition]"UPDATE_D"mu[gPosition]);\n"
        #elif EQUATION==_01
          #if INTEGRATOR!=2
              //forward Euler and Runge-Kutta 4th order (see (@J00.1))
            "lambda[gPosition]"UPDATE_D" "d_x("E_U",".x")"+"d_y("E_U",".y")"+"d_z("E_U",".z")"\n"
            "													 -2*phi[gPosition]*lhs[gPosition]);\n"
          #else
              //backward Euler (see (@J00.1))
            "lambda[gPosition]=(lhs[gPosition]+dT*("d_x("E_U",".x")"+"d_y("E_U",".y")"+"d_z("E_U",".z")"))/(1+2*dT*phi[gPosition]);\n"
          #endif
        #elif EQUATION==_012_KG || EQUATION==_012_C_KG
          #if INTEGRATOR!=2
              //forward Euler and Runge-Kutta 4th order (see (@J02.1))
            ONE
            "lambda[gPosition]"UPDATE_D"∎one÷(Phi[gPosition]⋅Phi[gPosition])⋅( "d_x("E_U",CX)"+"d_y("E_U",CY)"+"d_z("E_U",CZ)"\n"
            "							  							   															    -2*phi[gPosition]⋅lhs[gPosition])∎);\n"
          #else
              //backward Euler (see (@J02.1))
            S_REAL_OR_COMPLEX" Phi2=∎Phi[gPosition]⋅Phi[gPosition]∎;\n"
            "lambda[gPosition]=∎(lhs[gPosition]⋅Phi2+dT*("d_x("E_U",CX)"+"d_y("E_U",CY)"+"d_z("E_U",CZ)"))÷(Phi2+2*dT*phi[gPosition])∎;\n"
          #endif
        #else
          #if UPDATE__lambda==0
              //compute d_a lhs
            COMPUTE__d_D__lhs

              //compute e^(-6*B)
            COMPUTE__eM6B

            //update lambda
            "lambda[gPosition]"UPDATE_D"∎ alpha[gPosition]⋅eM6B⋅( "d_x("E_U",CX)"+"d_y("E_U",CY)"+"d_z("E_U",CZ)"\n"
            "														  									 		  -2*phi[gPosition]⋅lhs[gPosition])\n"
            "													   +beta_U[gPosition]"CX"⋅d_D__lhs[0]+beta_U[gPosition]"CY"⋅d_D__lhs[1]+beta_U[gPosition]"CZ"⋅d_D__lhs[2]∎);\n"
          #else
            #if RADIATION_BOUNDARY
              MISSING //Cause a compiler error, because the radiation boundary condition is not implemented for UPDATE__lambda==1
            #endif

              //direct computation
            "compute__lambda(lambda,phi,A_D,B,gammaBar_xx,gammaBar_xy,gammaBar_xz,gammaBar_yy,gammaBar_yz,gammaBar_zz,K,ABar_xx,ABar_xy,ABar_xz,ABar_yy,ABar_yz,ABar_zz,GammaBar_U,i2DA,iDA2);\n"
          #endif
        #endif
      #if !((EQUATION==_012 || EQUATION==_C_012) && UPDATE__lambda==1)
        OPEN_CL_END_R_3D("lambda","("S_REAL_OR_COMPLEX")"QUOTE_VALUE((INFINITY__lambda)),"1"),
      #else
        OPEN_CL_END,
      #endif

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

      #if EQUATION==_0 || EQUATION==_5
          /*update mu via
              mu+=dT*Delta lambda
                or
              mu+=dT*(Delta lambda-m^2*lambda)*/
        "__kernel void update__mu(__global   "S_REAL" *mu,\n"
                                  #if RADIATION_BOUNDARY || DISSIPATION==1
        "													  __global "S_REAL" *lhs,\n"
                                  #endif
        "													__global   "S_REAL" *lambda,\n"
        "													const "S_REAL" dT,const "S_VECTOR" iDA2,const "S_VECTOR" iDA)\n" //i2DA for radiation boundary condition and iDA for numerical dissipation
        OPEN_CL_BEGIN_RDE_3D
          #if EQUATION==_0
            "mu[gPosition]"UPDATE_D""d_xx("lambda","")"+"d_yy("lambda","")"+"d_zz("lambda","")");\n"
          #else
            "mu[gPosition]"UPDATE_D""d_xx("lambda","")"+"d_yy("lambda","")"+"d_zz("lambda","")"-.5*lambda[gPosition]);\n" //m^2=.5 here
          #endif
        OPEN_CL_END_R_3D("mu","0","1"),
      #endif

    #endif //##########################################################################################################################################################################################
    #if EQUATION==_1 || EQUATION==_01 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_012 || EQUATION==_C_012 || EQUATION==_51

        //update phi via
      #if EQUATION==_1 || EQUATION==_01 || EQUATION==_51
          //phi+=-dT*grad_a A_a (see (@C59.1) and (@M48.0))
        "__kernel void update__phi(__global   "S_REAL"   *phi,\n"
                                   #if RADIATION_BOUNDARY || DISSIPATION==1
        "													   __global "S_REAL"   *lhs,\n"
                                   #endif
        "													 __global   "S_VECTOR" *A_D,\n"
        "													 const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      #elif EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
          //phi+=dT*(beta^a*grad_a phi+phi*grad_a beta^a+alpha*e^(2B)*...) (see @D85 and @D88; implemented for real and complex case)
        "__kernel void update__phi(__global "S_REAL_OR_COMPLEX" *phi,\n"
        "													 __global "S_REAL_OR_COMPLEX" *lhs,\n"
        "													 __global "S_RC_VECTOR"       *A_D,\n"
        "                          __global "S_REAL_OR_COMPLEX" *alpha,\n"
        "                          __global "S_RC_VECTOR"       *beta_U,\n"
        "                          __global "S_REAL_OR_COMPLEX" *B,\n"
        "												 	 __global "S_REAL_OR_COMPLEX" *gammaBar_xx,__global "S_REAL_OR_COMPLEX" *gammaBar_xy,__global "S_REAL_OR_COMPLEX" *gammaBar_xz,\n"
        "													                               	           __global "S_REAL_OR_COMPLEX" *gammaBar_yy,__global "S_REAL_OR_COMPLEX" *gammaBar_yz,\n"
        "												                                                                                     	 __global "S_REAL_OR_COMPLEX" *gammaBar_zz,\n"
        "													 const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      #else
          //phi+=dT*(-Phi*(Phi*grad_a A_a+2*A_a*grad_a Phi)) (see (@C63.1); implemented for real and complex case)
        "__kernel void update__phi(__global   "S_REAL_OR_COMPLEX" *phi,\n"
                                   #if RADIATION_BOUNDARY || DISSIPATION==1
        "													   __global "S_REAL_OR_COMPLEX" *lhs,\n"
                                   #endif
        "													 __global   "S_RC_VECTOR"       *A_D,\n"
        "													 __global   "S_REAL_OR_COMPLEX" *Phi,\n"
        "													 const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      #endif
      OPEN_CL_BEGIN_RD1_3D
        #if EQUATION==_012_KG || EQUATION==_012_C_KG
            //compute d_a Phi
          COMPUTE__d_D__Phi
        #endif

        #if EQUATION==_1 || EQUATION==_01 || EQUATION==_51
          "phi[gPosition]"UPDATE_D"-"d_x("A_D",".x")"-"d_y("A_D",".y")"-"d_z("A_D",".z")");\n"
        #elif EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
            //compute d_a lhs
          COMPUTE__d_D__lhs

            //compute d_a A_b
          COMPUTE__d_D__A_D

            //compute d_a alpha
          COMPUTE__d_D__alpha

            //compute d_a B
          COMPUTE__d_D__B

            //compute d_a gammaBar_bc
          COMPUTE__d_D__gammaBar_DD

            //compute gammaBar^ab
          COMPUTE__gammaBar_UU

            //compute squared bracket with index _a
          S_REAL_OR_COMPLEX" squared_D[3],\n"
          "                  ialpha=∎one÷alpha[gPosition]∎;\n"
          "squared_D[0]=∎ gammaBar_UU[0][0]* .5⋅d_D__gammaBar_DD[0][0][0]\n"
          " 						 +gammaBar_UU[1][1]⋅(   d_D__gammaBar_DD[1][0][1]											  -.5*d_D__gammaBar_DD[0][1][1])\n"
          "  						 +gammaBar_UU[2][2]⋅(   d_D__gammaBar_DD[2][0][2]											  -.5*d_D__gammaBar_DD[0][2][2])\n"
          "  						 +gammaBar_UU[0][1]⋅    d_D__gammaBar_DD[1][0][0]\n"																									   		  //001+100-001
          "  						 +gammaBar_UU[0][2]⋅    d_D__gammaBar_DD[2][0][0]\n"																									   		  //002+200-002
          "  						 +gammaBar_UU[1][2]⋅(   d_D__gammaBar_DD[1][0][2]+d_D__gammaBar_DD[2][0][1]-   d_D__gammaBar_DD[0][1][2])\n"
          "  					   -2*d_D__B[0]-ialpha⋅d_D__alpha[0]∎;\n"
          "squared_D[1]=∎ gammaBar_UU[0][0]⋅(   d_D__gammaBar_DD[0][1][0]											    -.5*d_D__gammaBar_DD[1][0][0])\n"
          " 						 +gammaBar_UU[1][1]* .5⋅d_D__gammaBar_DD[1][1][1]\n"
          "  						 +gammaBar_UU[2][2]⋅(   d_D__gammaBar_DD[2][1][2]											    -.5*d_D__gammaBar_DD[1][2][2])\n"
          "  						 +gammaBar_UU[0][1]⋅    d_D__gammaBar_DD[0][1][1]\n"                                                    		  //011+110-101
          "  						 +gammaBar_UU[0][2]⋅(   d_D__gammaBar_DD[0][1][2]+d_D__gammaBar_DD[2][1][0]-   d_D__gammaBar_DD[1][0][2])\n"
          "  						 +gammaBar_UU[1][2]⋅    d_D__gammaBar_DD[2][1][1]\n"                                                    		  //112+211-112
          "  					   -2*d_D__B[1]-ialpha⋅d_D__alpha[1]∎;\n"
          "squared_D[2]=∎ gammaBar_UU[0][0]⋅(   d_D__gammaBar_DD[0][2][0]											    -.5*d_D__gammaBar_DD[2][0][0])\n"
          " 						 +gammaBar_UU[1][1]⋅(   d_D__gammaBar_DD[1][2][1]											    -.5*d_D__gammaBar_DD[2][1][1])\n"
          "  						 +gammaBar_UU[2][2]* .5⋅d_D__gammaBar_DD[2][2][2]\n"
          "  						 +gammaBar_UU[0][1]⋅(   d_D__gammaBar_DD[0][2][1]+d_D__gammaBar_DD[1][2][0]-   d_D__gammaBar_DD[2][0][1])\n"
          "  						 +gammaBar_UU[0][2]⋅    d_D__gammaBar_DD[0][2][2]\n"                                                    		  //022+220-202
          "  						 +gammaBar_UU[1][2]⋅    d_D__gammaBar_DD[1][2][2]\n"                                                    		  //122+221-212
          "  					   -2*d_D__B[2]-ialpha⋅d_D__alpha[2]∎;\n"

            //compute e^(2*B)
          COMPUTE__e2B

            //update phi
          "phi[gPosition]"UPDATE_D"∎ beta_U[gPosition]"CX"⋅d_D__lhs[0]+beta_U[gPosition]"CY"⋅d_D__lhs[1]+beta_U[gPosition]"CZ"⋅d_D__lhs[2]\n"
          "												  +lhs[gPosition]⋅("d_x("beta_U",CX)"+"d_y("beta_U",CY)"+"d_z("beta_U",CZ)")\n"
          "												  +alpha[gPosition]⋅e2B⋅( gammaBar_UU[0][0]⋅(A_D[gPosition]"CX"⋅squared_D[0]-d_D__A_D[0][0])\n"
          "													 										   +gammaBar_UU[1][1]⋅(A_D[gPosition]"CY"⋅squared_D[1]-d_D__A_D[1][1])\n"
          "																							   +gammaBar_UU[2][2]⋅(A_D[gPosition]"CZ"⋅squared_D[2]-d_D__A_D[2][2])\n"
          "																							   +gammaBar_UU[0][1]⋅(A_D[gPosition]"CX"⋅squared_D[1]-d_D__A_D[0][1]+A_D[gPosition]"CY"⋅squared_D[0]-d_D__A_D[1][0])\n"
          "																							   +gammaBar_UU[0][2]⋅(A_D[gPosition]"CX"⋅squared_D[2]-d_D__A_D[0][2]+A_D[gPosition]"CZ"⋅squared_D[0]-d_D__A_D[2][0])\n"
          "																							   +gammaBar_UU[1][2]⋅(A_D[gPosition]"CY"⋅squared_D[2]-d_D__A_D[1][2]+A_D[gPosition]"CZ"⋅squared_D[1]-d_D__A_D[2][1]))∎);\n"
        #else
            //update phi
          "phi[gPosition]"UPDATE_D"-∎Phi[gPosition]⋅( Phi[gPosition]⋅("d_x("A_D",CX)"+"d_y("A_D",CY)"+"d_z("A_D",CZ)")\n"
          "												                   +2*(A_D[gPosition]"CX"⋅d_D__Phi[0]+A_D[gPosition]"CY"⋅d_D__Phi[1]+A_D[gPosition]"CZ"⋅d_D__Phi[2]))∎);\n"
        #endif
      OPEN_CL_END_R_3D("phi","("S_REAL_OR_COMPLEX")"QUOTE_VALUE((INFINITY__phi)),"1"),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        //update A_a via
      #if EQUATION==_1 || EQUATION==_01 || EQUATION==_51
          //A_a+=dT*(-E^a-grad_a phi) (see (@C59.1) and (@M48.0))
        "__kernel void update__A_D(__global   "S_VECTOR" *A_D,\n"
                                   #if RADIATION_BOUNDARY || DISSIPATION==1
        "													   __global "S_REAL"   *lhs_x,__global "S_REAL" *lhs_y,__global "S_REAL" *lhs_z,\n"
                                   #endif
        "													 __global   "S_REAL"   *phi,\n"
        "													 __global   "S_VECTOR" *E_U,\n"
        "													 const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      #elif EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
          //A_a+=dT*(-alpha*(e^(-2*B)*gammaBar_ab*E^b+e^(-6*B)*(...))+...) (see @D85 and @D88; implemented for real and complex case)
        "__kernel void update__A_D(__global "S_RC_VECTOR"       *A_D,\n"
        "													 __global "S_REAL_OR_COMPLEX" *lhs_x      ,__global "S_REAL_OR_COMPLEX" *lhs_y      ,__global "S_REAL_OR_COMPLEX" *lhs_z,\n"
        "													 __global "S_REAL_OR_COMPLEX" *phi,\n"
        "													 __global "S_RC_VECTOR"       *E_U,\n"
        "                          __global "S_REAL_OR_COMPLEX" *alpha,\n"
        "                          __global "S_RC_VECTOR"       *beta_U,\n"
        "                          __global "S_REAL_OR_COMPLEX" *B,\n"
        "												 	 __global "S_REAL_OR_COMPLEX" *gammaBar_xx,__global "S_REAL_OR_COMPLEX" *gammaBar_xy,__global "S_REAL_OR_COMPLEX" *gammaBar_xz,\n"
        "													                                           __global "S_REAL_OR_COMPLEX" *gammaBar_yy,__global "S_REAL_OR_COMPLEX" *gammaBar_yz,\n"
        "												                                                                                    	 __global "S_REAL_OR_COMPLEX" *gammaBar_zz,\n"
        "													 const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      #else
          //A_a+=dT*(-E^a+1/Phi^2*(2*phi/Phi*grad_a Phi-grad_a phi)) (see (@C63.1); implemented for real and complex case)
        "__kernel void update__A_D(__global   "S_RC_VECTOR"       *A_D,\n"
                                   #if RADIATION_BOUNDARY || DISSIPATION==1
        "													   __global "S_REAL_OR_COMPLEX" *lhs_x,__global "S_REAL_OR_COMPLEX" *lhs_y,__global "S_REAL_OR_COMPLEX" *lhs_z,\n"
                                   #endif
        "													 __global   "S_REAL_OR_COMPLEX" *phi,\n"
        "													 __global   "S_RC_VECTOR"       *E_U,\n"
        "													 __global   "S_REAL_OR_COMPLEX" *Phi,\n"
        "													 const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      #endif
      OPEN_CL_BEGIN_RD1_3D
          //compute d_a phi
        COMPUTE__d_D__phi

        #if EQUATION==_012_KG || EQUATION==_012_C_KG
            //compute d_a Phi
          COMPUTE__d_D__Phi
        #endif

        #if EQUATION==_1 || EQUATION==_01 || EQUATION==_51
            //update A_a
          "A_D[gPosition].x"UPDATE_D_x"-E_U[gPosition].x-d_D__phi[0]);\n"
          "A_D[gPosition].y"UPDATE_D_y"-E_U[gPosition].y-d_D__phi[1]);\n"
          "A_D[gPosition].z"UPDATE_D_z"-E_U[gPosition].z-d_D__phi[2]);\n"
        #elif EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
            //compute d_a lhs_b
          COMPUTE__d_D__lhs_D

            //compute d_a alpha
          COMPUTE__d_D__alpha

            //compute d_a beta^b
          COMPUTE__d_D__beta_U

            //compute d_a B
          COMPUTE__d_D__B

            //compute e^(-2*B)
          COMPUTE__eM2B

            //compute e^(-6*B)
          S_REAL_OR_COMPLEX" eM6B=∎eM2B⋅eM2B⋅eM2B∎;\n"

            //update A_a
          ONE
          S_REAL_OR_COMPLEX" ialpha=∎one÷alpha[gPosition]∎;\n"
          "A_D[gPosition]"CX UPDATE_D_x"∎-alpha[gPosition]⋅( eM2B⋅(gammaBar_xx[gPosition]⋅E_U[gPosition]"CX"+gammaBar_xy[gPosition]⋅E_U[gPosition]"CY"+gammaBar_xz[gPosition]⋅E_U[gPosition]"CZ")\n"
          "															 							      +eM6B⋅(d_D__phi[0]+phi[gPosition]⋅(ialpha⋅d_D__alpha[0]-6*d_D__B[0])))\n"
          "													     +beta_U[gPosition]"CX"⋅d_D__lhs_D[0][0]+beta_U[gPosition]"CY"⋅d_D__lhs_D[1][0]+beta_U[gPosition]"CZ"⋅d_D__lhs_D[2][0]\n"
          "													     +lhs_x[gPosition]⋅d_D__beta_U[0][0]+lhs_y[gPosition]⋅d_D__beta_U[0][1]+lhs_z[gPosition]⋅d_D__beta_U[0][2]∎);\n"
          "A_D[gPosition]"CY UPDATE_D_y"∎-alpha[gPosition]⋅( eM2B⋅(gammaBar_xy[gPosition]⋅E_U[gPosition]"CX"+gammaBar_yy[gPosition]⋅E_U[gPosition]"CY"+gammaBar_yz[gPosition]⋅E_U[gPosition]"CZ")\n"
          "																						      +eM6B⋅(d_D__phi[1]+phi[gPosition]⋅(ialpha⋅d_D__alpha[1]-6*d_D__B[1])))\n"
          "													     +beta_U[gPosition]"CX"⋅d_D__lhs_D[0][1]+beta_U[gPosition]"CY"⋅d_D__lhs_D[1][1]+beta_U[gPosition]"CZ"⋅d_D__lhs_D[2][1]\n"
          "													     +lhs_x[gPosition]⋅d_D__beta_U[1][0]+lhs_y[gPosition]⋅d_D__beta_U[1][1]+lhs_z[gPosition]⋅d_D__beta_U[1][2]∎);\n"
          "A_D[gPosition]"CZ UPDATE_D_z"∎-alpha[gPosition]⋅( eM2B⋅(gammaBar_xz[gPosition]⋅E_U[gPosition]"CX"+gammaBar_yz[gPosition]⋅E_U[gPosition]"CY"+gammaBar_zz[gPosition]⋅E_U[gPosition]"CZ")\n"
          "																					 	      +eM6B⋅(d_D__phi[2]+phi[gPosition]⋅(ialpha⋅d_D__alpha[2]-6*d_D__B[2])))\n"
          "													     +beta_U[gPosition]"CX"⋅d_D__lhs_D[0][2]+beta_U[gPosition]"CY"⋅d_D__lhs_D[1][2]+beta_U[gPosition]"CZ"⋅d_D__lhs_D[2][2]\n"
          "													     +lhs_x[gPosition]⋅d_D__beta_U[2][0]+lhs_y[gPosition]⋅d_D__beta_U[2][1]+lhs_z[gPosition]⋅d_D__beta_U[2][2]∎);\n"
        #else
            //update A_a
          ONE
          S_REAL_OR_COMPLEX" iPhi =∎one÷Phi[gPosition]∎,\n"
          "                  iPhi2=∎iPhi⋅iPhi∎;\n"
          "A_D[gPosition]"CX UPDATE_D_x"∎-E_U[gPosition]"CX"+iPhi2⋅(2*phi[gPosition]⋅iPhi⋅d_D__Phi[0]-d_D__phi[0])∎);\n"
          "A_D[gPosition]"CY UPDATE_D_y"∎-E_U[gPosition]"CY"+iPhi2⋅(2*phi[gPosition]⋅iPhi⋅d_D__Phi[1]-d_D__phi[1])∎);\n"
          "A_D[gPosition]"CZ UPDATE_D_z"∎-E_U[gPosition]"CZ"+iPhi2⋅(2*phi[gPosition]⋅iPhi⋅d_D__Phi[2]-d_D__phi[2])∎);\n"
        #endif
      OPEN_CL_END_R_D_3D("A_D","0","0","0"),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

      #if EQUATION==_012 || EQUATION==_C_012
          /*compute E^a via
              E^a+=dT*(grad_b(E^a*beta^b-E^b*beta^a+alpha*e^(-2*B)*gammaBar^ac*gammaBar^bd*F_cd)+...) (see (@D53.1); implemented for real and complex case)
              E^a =2*(...)+e^(2B)*(...) 																															(see  @D87   ; implemented for real and complex case)*/
        "__kernel void compute__E_U(__global "S_RC_VECTOR"       *E_U,\n"
        "                           __global "S_REAL_OR_COMPLEX" *phi,\n"
        "													  __global "S_RC_VECTOR"       *A_D,\n"
        "                           __global "S_REAL_OR_COMPLEX" *B,\n"
        "												 	  __global "S_REAL_OR_COMPLEX" *gammaBar_xx,__global "S_REAL_OR_COMPLEX" *gammaBar_xy,__global "S_REAL_OR_COMPLEX" *gammaBar_xz,\n"
        "													                                           	__global "S_REAL_OR_COMPLEX" *gammaBar_yy,__global "S_REAL_OR_COMPLEX" *gammaBar_yz,\n"
        "												                                                                                 	      __global "S_REAL_OR_COMPLEX" *gammaBar_zz,\n"
        "                           __global "S_REAL_OR_COMPLEX" *K,\n"
        "												    __global "S_REAL_OR_COMPLEX" *ABar_xx    ,__global "S_REAL_OR_COMPLEX" *ABar_xy    ,__global "S_REAL_OR_COMPLEX" *ABar_xz,\n"
        "													                                            __global "S_REAL_OR_COMPLEX" *ABar_yy    ,__global "S_REAL_OR_COMPLEX" *ABar_yz,\n"
        "												                                                                                        __global "S_REAL_OR_COMPLEX" *ABar_zz,\n"
        "                   			  __global "S_RC_VECTOR" *GammaBar_U,\n"
        "													  const "S_VECTOR" i2DA)\n"
        OPEN_CL_BEGIN_112_3D
            //compute gammaBar^ab
          COMPUTE__gammaBar_UU

            //compute d_a phi
          COMPUTE__d_D__phi

            //compute d_a B
          COMPUTE__d_D__B

            //compute d_a K
          COMPUTE__d_D__K

            //compute a^a
          COMPUTE__a_U

            //compute GammaBar^abc
          COMPUTE__GammaBar_UUU

            //compute ABar^ab
          COMPUTE__ABar_UU

            //compute gammaBar^bc*d_b ABar_ca
          COMPUTE__d__ABar_D

            //compute e^(-4*B)
          COMPUTE__eM4B

            //compute e^(2*B)
          COMPUTE__e2B

            //compute E^a
          "E_U[gPosition]"CX"=∎ 2*( eM4B⋅( phi[gPosition]⋅a_U[0]\n"
          "										 	          +gammaBar_UU[0][0]⋅(6*phi[gPosition]⋅d_D__B[0]-d_D__phi[0])\n"
          "											          +gammaBar_UU[0][1]⋅(6*phi[gPosition]⋅d_D__B[1]-d_D__phi[1])\n"
          "											          +gammaBar_UU[0][2]⋅(6*phi[gPosition]⋅d_D__B[2]-d_D__phi[2]))\n"
          "					  		         +e2B⋅( ABar_UU[0][0]⋅A_D[gPosition]"CX"+ABar_UU[0][1]⋅A_D[gPosition]"CY"+ABar_UU[0][2]⋅A_D[gPosition]"CZ"\n"
          "							  			         +K[gPosition]/3⋅a_U[0]))\n"
          "					           +e2B⋅( gammaBar_UU[0][0]⋅d__ABar_D[0]+gammaBar_UU[0][1]⋅d__ABar_D[1]+gammaBar_UU[0][2]⋅d__ABar_D[2]\n"
          "						 	             -GammaBar_U[gPosition]"CX"⋅ABar_DU[0][0]-GammaBar_U[gPosition]"CY"⋅ABar_DU[1][0]-GammaBar_U[gPosition]"CZ"⋅ABar_DU[2][0]\n"
          "								           -ABar_xx[gPosition]⋅ GammaBar_UUU[0][0][0]\n"
          "								           -ABar_yy[gPosition]⋅ GammaBar_UUU[1][1][0]\n"
          "								           -ABar_zz[gPosition]⋅ GammaBar_UUU[2][2][0]\n"
          "								           -ABar_xy[gPosition]⋅(GammaBar_UUU[0][1][0]+GammaBar_UUU[1][0][0])\n"
          "								           -ABar_xz[gPosition]⋅(GammaBar_UUU[0][2][0]+GammaBar_UUU[2][0][0])\n"
          "								           -ABar_yz[gPosition]⋅(GammaBar_UUU[1][2][0]+GammaBar_UUU[2][1][0])\n"
          "								           -2./3*(gammaBar_UU[0][0]⋅d_D__K[0]+gammaBar_UU[0][1]⋅d_D__K[1]+gammaBar_UU[0][2]⋅d_D__K[2])\n"
          "								           +6   *(    ABar_UU[0][0]⋅d_D__B[0]+    ABar_UU[0][1]⋅d_D__B[1]+    ABar_UU[0][2]⋅d_D__B[2]))∎;\n"
          "E_U[gPosition]"CY"=∎ 2*( eM4B⋅( phi[gPosition]⋅a_U[1]\n"
          "											          +gammaBar_UU[1][0]⋅(6*phi[gPosition]⋅d_D__B[0]-d_D__phi[0])\n"
          "											          +gammaBar_UU[1][1]⋅(6*phi[gPosition]⋅d_D__B[1]-d_D__phi[1])\n"
          "											          +gammaBar_UU[1][2]⋅(6*phi[gPosition]⋅d_D__B[2]-d_D__phi[2]))\n"
          "	  						         +e2B⋅( ABar_UU[1][0]⋅A_D[gPosition]"CX"+ABar_UU[1][1]⋅A_D[gPosition]"CY"+ABar_UU[1][2]⋅A_D[gPosition]"CZ"\n"
          "		  							 	         +K[gPosition]/3⋅a_U[1]))\n"
          "			  		         +e2B⋅( gammaBar_UU[1][0]⋅d__ABar_D[0]+gammaBar_UU[1][1]⋅d__ABar_D[1]+gammaBar_UU[1][2]⋅d__ABar_D[2]\n"
          "				  		 	           -GammaBar_U[gPosition]"CX"⋅ABar_DU[0][1]-GammaBar_U[gPosition]"CY"⋅ABar_DU[1][1]-GammaBar_U[gPosition]"CZ"⋅ABar_DU[2][1]\n"
          "					  			         -ABar_xx[gPosition]⋅ GammaBar_UUU[0][0][1]\n"
          "						  		         -ABar_yy[gPosition]⋅ GammaBar_UUU[1][1][1]\n"
          "							  	         -ABar_zz[gPosition]⋅ GammaBar_UUU[2][2][1]\n"
          "								           -ABar_xy[gPosition]⋅(GammaBar_UUU[0][1][1]+GammaBar_UUU[1][0][1])\n"
          "								           -ABar_xz[gPosition]⋅(GammaBar_UUU[0][2][1]+GammaBar_UUU[2][0][1])\n"
          "								           -ABar_yz[gPosition]⋅(GammaBar_UUU[1][2][1]+GammaBar_UUU[2][1][1])\n"
          "								           -2./3*(gammaBar_UU[1][0]⋅d_D__K[0]+gammaBar_UU[1][1]⋅d_D__K[1]+gammaBar_UU[1][2]⋅d_D__K[2])\n"
          "								           +6   *(    ABar_UU[1][0]⋅d_D__B[0]+    ABar_UU[1][1]⋅d_D__B[1]+    ABar_UU[1][2]⋅d_D__B[2]))∎;\n"
          "E_U[gPosition]"CZ"=∎ 2*( eM4B⋅( phi[gPosition]⋅a_U[2]\n"
          " 											        +gammaBar_UU[2][0]⋅(6*phi[gPosition]⋅d_D__B[0]-d_D__phi[0])\n"
          "	  										        +gammaBar_UU[2][1]⋅(6*phi[gPosition]⋅d_D__B[1]-d_D__phi[1])\n"
          "	 	  									        +gammaBar_UU[2][2]⋅(6*phi[gPosition]⋅d_D__B[2]-d_D__phi[2]))\n"
          "		 	  				         +e2B⋅( ABar_UU[2][0]⋅A_D[gPosition]"CX"+ABar_UU[2][1]⋅A_D[gPosition]"CY"+ABar_UU[2][2]⋅A_D[gPosition]"CZ"\n"
          "				  						         +K[gPosition]/3⋅a_U[2]))\n"
          "					           +e2B⋅( gammaBar_UU[2][0]⋅d__ABar_D[0]+gammaBar_UU[2][1]⋅d__ABar_D[1]+gammaBar_UU[2][2]⋅d__ABar_D[2]\n"
          "						   	           -GammaBar_U[gPosition]"CX"⋅ABar_DU[0][2]-GammaBar_U[gPosition]"CY"⋅ABar_DU[1][2]-GammaBar_U[gPosition]"CZ"⋅ABar_DU[2][2]\n"
          " 								         -ABar_xx[gPosition]⋅ GammaBar_UUU[0][0][2]\n"
          "	 		  					         -ABar_yy[gPosition]⋅ GammaBar_UUU[1][1][2]\n"
          "	 	  						         -ABar_zz[gPosition]⋅ GammaBar_UUU[2][2][2]\n"
          "	 	 		  				         -ABar_xy[gPosition]⋅(GammaBar_UUU[0][1][2]+GammaBar_UUU[1][0][2])\n"
          "	 	 			  			         -ABar_xz[gPosition]⋅(GammaBar_UUU[0][2][2]+GammaBar_UUU[2][0][2])\n"
          "	 	 				  		         -ABar_yz[gPosition]⋅(GammaBar_UUU[1][2][2]+GammaBar_UUU[2][1][2])\n"
          "	 	 					  	         -2./3*(gammaBar_UU[2][0]⋅d_D__K[0]+gammaBar_UU[2][1]⋅d_D__K[1]+gammaBar_UU[2][2]⋅d_D__K[2])\n"
          "	  							         +6   *(    ABar_UU[2][0]⋅d_D__B[0]+    ABar_UU[2][1]⋅d_D__B[1]+    ABar_UU[2][2]⋅d_D__B[2]))∎;\n"
        OPEN_CL_END,
      #endif

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        //update (or compute) E^a via
      #if EQUATION==_1
          //E^a+=dT*(grad_ab A_b-Delta A_a) (see (@B40.6))
        "__kernel void update__E_U(__global   "S_VECTOR" *E_U,\n"
                                   #if RADIATION_BOUNDARY || DISSIPATION==1
        "													 	 __global "S_REAL"   *lhs_X,__global "S_REAL" *lhs_Y,__global "S_REAL" *lhs_Z,\n"
                                   #endif
        "													 __global   "S_VECTOR" *A_D,\n"
        "													 const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      #elif EQUATION==_01
          //E^a+=dT*(grad_ab A_b-Delta A_a+(grad_a-2*A_a)lambda) (see (@C59.1))
        "__kernel void update__E_U(__global   "S_VECTOR" *E_U,\n"
                                   #if RADIATION_BOUNDARY || DISSIPATION==1
        "													 	 __global "S_REAL"   *lhs_X,__global "S_REAL" *lhs_Y,__global "S_REAL" *lhs_Z,\n"
                                   #endif
        "													 __global   "S_REAL"   *lambda,\n"
        "													 __global   "S_VECTOR" *A_D,\n"
        "													 const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      #elif EQUATION==_12_EM ||	EQUATION==_12 && UPDATE__E_U==0
          //E^a+=dT*grad_b(E^a*beta^b-E^b*beta^a+alpha*e^(-2*B)*gammaBar^ac*gammaBar^bd*F_cd) (see (@D53.1) and @D85)
        "__kernel void update__E_U(__global "S_VECTOR" *E_U,\n"
        "													 __global "S_REAL"   *lhs_X      ,__global "S_REAL" *lhs_Y      ,__global "S_REAL" *lhs_Z,\n"
        "													 __global "S_VECTOR" *A_D,\n"
        "                          __global "S_REAL"   *alpha,\n"
        "                          __global "S_VECTOR" *beta_U,\n"
        "                          __global "S_REAL"   *B,\n"
        "												 	 __global "S_REAL"   *gammaBar_xx,__global "S_REAL" *gammaBar_xy,__global "S_REAL" *gammaBar_xz,\n"
        "													                                	__global "S_REAL" *gammaBar_yy,__global "S_REAL" *gammaBar_yz,\n"
        "												                                                                 	 __global "S_REAL" *gammaBar_zz,\n"
        "													 const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
    #elif EQUATION==_12 && UPDATE__E_U==1 || EQUATION==_012 || EQUATION==_C_012
          /*E^a+=dT*(grad_b(E^a*beta^b-E^b*beta^a+alpha*e^(-2*B)*gammaBar^ac*gammaBar^bd*F_cd)+...) (see (@D53.1); implemented for real and complex case)
            E^a =2*(...)+e^(2B)*(...) 																															(see  @D87   ; implemented for real and complex case)*/
        "__kernel void update__E_U(__global   "S_RC_VECTOR" *E_U,\n"
                                   #if UPDATE__E_U==0
        "													   __global "S_REAL_OR_COMPLEX"   *lhs_X      ,__global "S_REAL_OR_COMPLEX" *lhs_Y      ,__global "S_REAL_OR_COMPLEX" *lhs_Z,\n"
        "                            __global "S_REAL_OR_COMPLEX"   *lambda,\n"
                                   #else
        "                            __global "S_REAL_OR_COMPLEX"   *phi,\n"
                                   #endif
        "													 __global   "S_RC_VECTOR" *A_D,\n"
                                   #if UPDATE__E_U==0
        "                            __global "S_REAL_OR_COMPLEX"   *alpha,\n"
        "                            __global "S_RC_VECTOR" *beta_U,\n"
                                   #endif
        "                          __global   "S_REAL_OR_COMPLEX"   *B,\n"
        "												 	 __global   "S_REAL_OR_COMPLEX"   *gammaBar_xx,__global "S_REAL_OR_COMPLEX" *gammaBar_xy,__global "S_REAL_OR_COMPLEX" *gammaBar_xz,\n"
        "													                                	             __global "S_REAL_OR_COMPLEX" *gammaBar_yy,__global "S_REAL_OR_COMPLEX" *gammaBar_yz,\n"
        "												                                                                 	                         __global "S_REAL_OR_COMPLEX" *gammaBar_zz,\n"
                                   #if UPDATE__E_U==1
        "                            __global "S_REAL_OR_COMPLEX"   *K,\n"
        "												     __global "S_REAL_OR_COMPLEX"   *ABar_xx    ,__global "S_REAL_OR_COMPLEX" *ABar_xy    ,__global "S_REAL_OR_COMPLEX" *ABar_xz,\n"
        "													                                               __global "S_REAL_OR_COMPLEX" *ABar_yy    ,__global "S_REAL_OR_COMPLEX" *ABar_yz,\n"
        "												                                                                                           __global "S_REAL_OR_COMPLEX" *ABar_zz,\n"
        "                   			   __global "S_RC_VECTOR" *GammaBar_U,\n"
                                   #endif
        "													 const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      #elif EQUATION==_012_KG || EQUATION==_012_C_KG
          //E^a+=dT*(grad_ab A_b-Delta A_a+Phi^2*(grad_a-2*A_a)lambda) (see (@C63.1); implemented for real and complex case)
        "__kernel void update__E_U(__global   "S_RC_VECTOR"       *E_U,\n"
                                   #if RADIATION_BOUNDARY || DISSIPATION==1
        "													 	 __global "S_REAL_OR_COMPLEX" *lhs_X,__global "S_REAL_OR_COMPLEX" *lhs_Y,__global "S_REAL_OR_COMPLEX" *lhs_Z,\n"
                                   #endif
        "													 __global   "S_REAL_OR_COMPLEX" *lambda,\n"
        "													 __global   "S_RC_VECTOR"       *A_D,\n"
        "													 __global   "S_REAL_OR_COMPLEX" *Phi,\n"
        "													 const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      #else
          //E^a+=dT*(grad_ab A_b-Delta A_a+sigma*sum_p q_p/m_p(psi_pi*grad_a psi_pr-psi_pr*grad_a psi_pi-q_p*A_a*(psi_pr^2+psi_pi^2))) (see (@M48.0))
        "__kernel void update__E_U(__global   "S_VECTOR" *E_U,\n"
                                   #if RADIATION_BOUNDARY || DISSIPATION==1
        "													 	 __global "S_REAL"   *lhs_X,__global "S_REAL" *lhs_Y,__global "S_REAL" *lhs_Z,\n"
                                   #endif
        "													 __global   "S_VECTOR" *A_D,\n"
        "													 __global   "S_REAL"   *psi0R,\n"
        "													 __global   "S_REAL"   *psi0I,\n"
        "													 __global   "S_REAL"   *d_t__psi0R,\n"
        "													 __global   "S_REAL"   *d_t__psi0I,\n"
                                   #if PARTICLES>=2
        "													   __global "S_REAL"   *psi1R,\n"
        "													   __global "S_REAL"   *psi1I,\n"
        "													   __global "S_REAL"   *d_t__psi1R,\n"
        "													   __global "S_REAL"   *d_t__psi1I,\n"
                                   #endif
                                   #if PARTICLES>=3
        "													   __global "S_REAL"   *psi2R,\n"
        "													   __global "S_REAL"   *psi2I,\n"
        "													   __global "S_REAL"   *d_t__psi2R,\n"
        "													   __global "S_REAL"   *d_t__psi2I,\n"
                                   #endif
        "													 const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      #endif
      #if EQUATION==_1 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_12_EM || EQUATION==_51 || UPDATE__E_U==0
        OPEN_CL_BEGIN_RD112_3D
      #else
        OPEN_CL_BEGIN_R112_3D
      #endif
        #if EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || (EQUATION==_012 || EQUATION==_C_012) && UPDATE__E_U==0
            //compute d_a lambda
          COMPUTE__d_D__lambda
        #endif
        #if EQUATION==_1 || EQUATION==_01 || EQUATION==_12_EM || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_51 || (EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012) && UPDATE__E_U==0
            //compute F_ab at gXP1YZ,gXM1YZ,gXYP1Z,gXYM1Z,gXYZP1,gXYZM1, where only the nontrivial F_01,F_02,F_12 are evaluated
          COMPUTE__F1_DD
        #endif
        #if EQUATION==_1 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_51
          /*update E^a, where we use
                                                                                      (            grad_y F_xy+grad_z F_xz)
                grad_ab A_b-Delta A_a=grad_b F_ab=grad_x F_ax+grad_y F_ay+grad_z F_az=(grad_x F_yx            +grad_z F_yz)
                                                                                      (grad_x F_zx+grad_y F_zy            )
              and this form helps to improve the numeric stability*/
          "E_U[gPosition]"CX UPDATE_D_X" ( FYP1_DD[0][1]-FYM1_DD[0][1])*i2DA.y\n"
          "													    +( FZP1_DD[0][2]-FZM1_DD[0][2])*i2DA.z);\n"
          "E_U[gPosition]"CY UPDATE_D_Y" (-FXP1_DD[0][1]+FXM1_DD[0][1])*i2DA.x\n"
          "													    +( FZP1_DD[1][2]-FZM1_DD[1][2])*i2DA.z);\n"
          "E_U[gPosition]"CZ UPDATE_D_Z" (-FXP1_DD[0][2]+FXM1_DD[0][2])*i2DA.x\n"
          "													    +(-FYP1_DD[1][2]+FYM1_DD[1][2])*i2DA.y);\n"
        #endif
        #if EQUATION==_01
          "E_U[gPosition].x"C_UPDATE"(d_D__lambda[0]-2*A_D[gPosition].x*lambda[gPosition]);\n"
          "E_U[gPosition].y"C_UPDATE"(d_D__lambda[1]-2*A_D[gPosition].y*lambda[gPosition]);\n"
          "E_U[gPosition].z"C_UPDATE"(d_D__lambda[2]-2*A_D[gPosition].z*lambda[gPosition]);\n"
        #elif EQUATION==_012_KG || EQUATION==_012_C_KG
          S_REAL_OR_COMPLEX" Phi2=∎Phi[gPosition]⋅Phi[gPosition]∎;\n"
          "E_U[gPosition]"CX C_UPDATE"∎(Phi2⋅(d_D__lambda[0]-2*A_D[gPosition]"CX"⋅lambda[gPosition]))∎;\n"
          "E_U[gPosition]"CY C_UPDATE"∎(Phi2⋅(d_D__lambda[1]-2*A_D[gPosition]"CY"⋅lambda[gPosition]))∎;\n"
          "E_U[gPosition]"CZ C_UPDATE"∎(Phi2⋅(d_D__lambda[2]-2*A_D[gPosition]"CZ"⋅lambda[gPosition]))∎;\n"
        #elif EQUATION==_51
            //compute d_a psi_0r
          COMPUTE__d_D__psi0R

            //compute d_a psi_0i
          COMPUTE__d_D__psi0I

          #if PARTICLES>=2
              //compute d_a psi_1r
            COMPUTE__d_D__psi1R

              //compute d_a psi_1i
            COMPUTE__d_D__psi1I
          #endif

          #if PARTICLES>=3
              //compute d_a psi_2r
            COMPUTE__d_D__psi2R

              //compute d_a psi_2i
            COMPUTE__d_D__psi2I
          #endif

            //update E^a
          S_REAL" factor=("QUOTE_VALUE(SIGMA)")*("QUOTE_VALUE(Q_0)")/("QUOTE_VALUE(M_0)"),\n"
          "       sum   =factor*("QUOTE_VALUE(Q_0)")*(psi0R[gPosition]*psi0R[gPosition]+psi0I[gPosition]*psi0I[gPosition]);\n"
          "E_U[gPosition].x"C_UPDATE"factor*(psi0I[gPosition]*d_D__psi0R[0]-psi0R[gPosition]*d_D__psi0I[0]);\n"
          "E_U[gPosition].y"C_UPDATE"factor*(psi0I[gPosition]*d_D__psi0R[1]-psi0R[gPosition]*d_D__psi0I[1]);\n"
          "E_U[gPosition].z"C_UPDATE"factor*(psi0I[gPosition]*d_D__psi0R[2]-psi0R[gPosition]*d_D__psi0I[2]);\n"
          #if PARTICLES>=2
            "factor =("QUOTE_VALUE(SIGMA)")*("QUOTE_VALUE(Q_1)")/("QUOTE_VALUE(M_1)");\n"
            "sum   +=factor*("QUOTE_VALUE(Q_1)")*(psi1R[gPosition]*psi1R[gPosition]+psi1I[gPosition]*psi1I[gPosition]);\n"
            "E_U[gPosition].x"C_UPDATE"factor*(psi1I[gPosition]*d_D__psi1R[0]-psi1R[gPosition]*d_D__psi1I[0]);\n"
            "E_U[gPosition].y"C_UPDATE"factor*(psi1I[gPosition]*d_D__psi1R[1]-psi1R[gPosition]*d_D__psi1I[1]);\n"
            "E_U[gPosition].z"C_UPDATE"factor*(psi1I[gPosition]*d_D__psi1R[2]-psi1R[gPosition]*d_D__psi1I[2]);\n"
          #endif
          #if PARTICLES>=3
            "factor =("QUOTE_VALUE(SIGMA)")*("QUOTE_VALUE(Q_2)")/("QUOTE_VALUE(M_2)");\n"
            "sum   +=factor*("QUOTE_VALUE(Q_2)")*(psi2R[gPosition]*psi2R[gPosition]+psi2I[gPosition]*psi2I[gPosition]);\n"
            "E_U[gPosition].x"C_UPDATE"factor*(psi2I[gPosition]*d_D__psi2R[0]-psi2R[gPosition]*d_D__psi2I[0]);\n"
            "E_U[gPosition].y"C_UPDATE"factor*(psi2I[gPosition]*d_D__psi2R[1]-psi2R[gPosition]*d_D__psi2I[1]);\n"
            "E_U[gPosition].z"C_UPDATE"factor*(psi2I[gPosition]*d_D__psi2R[2]-psi2R[gPosition]*d_D__psi2I[2]);\n"
          #endif
          "E_U[gPosition]"C_UPDATE"(-1)*A_D[gPosition]*sum;\n"
        #endif
        #if EQUATION==_12_EM || (EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012) && UPDATE__E_U==0
            //compute gammaBar^ab at gXP1YZ,gXM1YZ,gXYP1Z,gXYM1Z,gXYZP1,gXYZM1
          COMPUTE__gammaBar1_UU

            //compute e^(-2*B)
          #ifndef USE_IMAGINARY_PART
            S_REAL"    eM2BgXP1YZ=exp(-2*B[gXP1YZ]),\n"
            "          eM2BgXM1YZ=exp(-2*B[gXM1YZ]),\n"
            "          eM2BgXYP1Z=exp(-2*B[gXYP1Z]),\n"
            "          eM2BgXYM1Z=exp(-2*B[gXYM1Z]),\n"
            "          eM2BgXYZP1=exp(-2*B[gXYZP1]),\n"
            "          eM2BgXYZM1=exp(-2*B[gXYZM1]);\n"
          #else
            S_COMPLEX" eM2BgXP1YZ="E("-2*B[gXP1YZ].x","-2*B[gXP1YZ].y")",\n"
            "          eM2BgXM1YZ="E("-2*B[gXM1YZ].x","-2*B[gXM1YZ].y")",\n"
            "          eM2BgXYP1Z="E("-2*B[gXYP1Z].x","-2*B[gXYP1Z].y")",\n"
            "          eM2BgXYM1Z="E("-2*B[gXYM1Z].x","-2*B[gXYM1Z].y")",\n"
            "          eM2BgXYZP1="E("-2*B[gXYZP1].x","-2*B[gXYZP1].y")",\n"
            "          eM2BgXYZM1="E("-2*B[gXYZM1].x","-2*B[gXYZM1].y")";\n"
          #endif
          
            //update E^a (the evaluation method below looks strange, because it is chosen to be constraint conservative, i.e. it conserves the constraint grad_a E^a=0 for _12_EM and _12)
          "E_U[gPosition]"CX UPDATE_D_X"∎ ( ( lhs_X[gXYP1Z]⋅beta_U[gXYP1Z]"CY"-lhs_Y[gXYP1Z]⋅beta_U[gXYP1Z]"CX"\n"
          "															     +alpha[gXYP1Z]⋅eM2BgXYP1Z⋅( (gammaBarYP1_UU[0][0]⋅gammaBarYP1_UU[1][1]-gammaBarYP1_UU[0][1]⋅gammaBarYP1_UU[1][0])⋅FYP1_DD[0][1]\n"
          "																 														  +(gammaBarYP1_UU[0][0]⋅gammaBarYP1_UU[1][2]-gammaBarYP1_UU[0][2]⋅gammaBarYP1_UU[1][0])⋅FYP1_DD[0][2]\n"
          "																														  +(gammaBarYP1_UU[0][1]⋅gammaBarYP1_UU[1][2]-gammaBarYP1_UU[0][2]⋅gammaBarYP1_UU[1][1])⋅FYP1_DD[1][2]))\n"
          "													       -( lhs_X[gXYM1Z]⋅beta_U[gXYM1Z]"CY"-lhs_Y[gXYM1Z]⋅beta_U[gXYM1Z]"CX"\n"
          "															     +alpha[gXYM1Z]⋅eM2BgXYM1Z⋅( (gammaBarYM1_UU[0][0]⋅gammaBarYM1_UU[1][1]-gammaBarYM1_UU[0][1]⋅gammaBarYM1_UU[1][0])⋅FYM1_DD[0][1]\n"
          "																													    +(gammaBarYM1_UU[0][0]⋅gammaBarYM1_UU[1][2]-gammaBarYM1_UU[0][2]⋅gammaBarYM1_UU[1][0])⋅FYM1_DD[0][2]\n"
          "																													    +(gammaBarYM1_UU[0][1]⋅gammaBarYM1_UU[1][2]-gammaBarYM1_UU[0][2]⋅gammaBarYM1_UU[1][1])⋅FYM1_DD[1][2])))*i2DA.y\n"
          "													     +( ( lhs_X[gXYZP1]⋅beta_U[gXYZP1]"CZ"-lhs_Z[gXYZP1]⋅beta_U[gXYZP1]"CX"\n"
          "															     +alpha[gXYZP1]⋅eM2BgXYZP1⋅( (gammaBarZP1_UU[0][0]⋅gammaBarZP1_UU[2][1]-gammaBarZP1_UU[0][1]⋅gammaBarZP1_UU[2][0])⋅FZP1_DD[0][1]\n"
          "																												 	    +(gammaBarZP1_UU[0][0]⋅gammaBarZP1_UU[2][2]-gammaBarZP1_UU[0][2]⋅gammaBarZP1_UU[2][0])⋅FZP1_DD[0][2]\n"
          "																													    +(gammaBarZP1_UU[0][1]⋅gammaBarZP1_UU[2][2]-gammaBarZP1_UU[0][2]⋅gammaBarZP1_UU[2][1])⋅FZP1_DD[1][2]))\n"
          "													       -( lhs_X[gXYZM1]⋅beta_U[gXYZM1]"CZ"-lhs_Z[gXYZM1]⋅beta_U[gXYZM1]"CX"\n"
          "															     +alpha[gXYZM1]⋅eM2BgXYZM1⋅( (gammaBarZM1_UU[0][0]⋅gammaBarZM1_UU[2][1]-gammaBarZM1_UU[0][1]⋅gammaBarZM1_UU[2][0])⋅FZM1_DD[0][1]\n"
          "																													    +(gammaBarZM1_UU[0][0]⋅gammaBarZM1_UU[2][2]-gammaBarZM1_UU[0][2]⋅gammaBarZM1_UU[2][0])⋅FZM1_DD[0][2]\n"
          "																													    +(gammaBarZM1_UU[0][1]⋅gammaBarZM1_UU[2][2]-gammaBarZM1_UU[0][2]⋅gammaBarZM1_UU[2][1])⋅FZM1_DD[1][2])))*i2DA.z∎);\n"
          "E_U[gPosition]"CY UPDATE_D_Y"∎ ( ( lhs_Y[gXP1YZ]⋅beta_U[gXP1YZ]"CX"-lhs_X[gXP1YZ]⋅beta_U[gXP1YZ]"CY"\n"
          "															     +alpha[gXP1YZ]⋅eM2BgXP1YZ⋅( (gammaBarXP1_UU[1][0]⋅gammaBarXP1_UU[0][1]-gammaBarXP1_UU[1][1]⋅gammaBarXP1_UU[0][0])⋅FXP1_DD[0][1]\n"
          "																													    +(gammaBarXP1_UU[1][0]⋅gammaBarXP1_UU[0][2]-gammaBarXP1_UU[1][2]⋅gammaBarXP1_UU[0][0])⋅FXP1_DD[0][2]\n"
          "																													    +(gammaBarXP1_UU[1][1]⋅gammaBarXP1_UU[0][2]-gammaBarXP1_UU[1][2]⋅gammaBarXP1_UU[0][1])⋅FXP1_DD[1][2]))\n"
          "													       -( lhs_Y[gXM1YZ]⋅beta_U[gXM1YZ]"CX"-lhs_X[gXM1YZ]⋅beta_U[gXM1YZ]"CY"\n"
          "															     +alpha[gXM1YZ]⋅eM2BgXM1YZ⋅( (gammaBarXM1_UU[1][0]⋅gammaBarXM1_UU[0][1]-gammaBarXM1_UU[1][1]⋅gammaBarXM1_UU[0][0])⋅FXM1_DD[0][1]\n"
          "																													    +(gammaBarXM1_UU[1][0]⋅gammaBarXM1_UU[0][2]-gammaBarXM1_UU[1][2]⋅gammaBarXM1_UU[0][0])⋅FXM1_DD[0][2]\n"
          "																													    +(gammaBarXM1_UU[1][1]⋅gammaBarXM1_UU[0][2]-gammaBarXM1_UU[1][2]⋅gammaBarXM1_UU[0][1])⋅FXM1_DD[1][2])))*i2DA.x\n"
          "													     +( ( lhs_Y[gXYZP1]⋅beta_U[gXYZP1]"CZ"-lhs_Z[gXYZP1]⋅beta_U[gXYZP1]"CY"\n"
          "															     +alpha[gXYZP1]⋅eM2BgXYZP1⋅( (gammaBarZP1_UU[1][0]⋅gammaBarZP1_UU[2][1]-gammaBarZP1_UU[1][1]⋅gammaBarZP1_UU[2][0])⋅FZP1_DD[0][1]\n"
          "																													    +(gammaBarZP1_UU[1][0]⋅gammaBarZP1_UU[2][2]-gammaBarZP1_UU[1][2]⋅gammaBarZP1_UU[2][0])⋅FZP1_DD[0][2]\n"
          "																													    +(gammaBarZP1_UU[1][1]⋅gammaBarZP1_UU[2][2]-gammaBarZP1_UU[1][2]⋅gammaBarZP1_UU[2][1])⋅FZP1_DD[1][2]))\n"
          "													       -( lhs_Y[gXYZM1]⋅beta_U[gXYZM1]"CZ"-lhs_Z[gXYZM1]⋅beta_U[gXYZM1]"CY"\n"
          "															     +alpha[gXYZM1]⋅eM2BgXYZM1⋅( (gammaBarZM1_UU[1][0]⋅gammaBarZM1_UU[2][1]-gammaBarZM1_UU[1][1]⋅gammaBarZM1_UU[2][0])⋅FZM1_DD[0][1]\n"
          "																													    +(gammaBarZM1_UU[1][0]⋅gammaBarZM1_UU[2][2]-gammaBarZM1_UU[1][2]⋅gammaBarZM1_UU[2][0])⋅FZM1_DD[0][2]\n"
          "																													    +(gammaBarZM1_UU[1][1]⋅gammaBarZM1_UU[2][2]-gammaBarZM1_UU[1][2]⋅gammaBarZM1_UU[2][1])⋅FZM1_DD[1][2])))*i2DA.z∎);\n"
          "E_U[gPosition]"CZ UPDATE_D_Z"∎ ( ( lhs_Z[gXP1YZ]⋅beta_U[gXP1YZ]"CX"-lhs_X[gXP1YZ]⋅beta_U[gXP1YZ]"CZ"\n"
          "															     +alpha[gXP1YZ]⋅eM2BgXP1YZ⋅( (gammaBarXP1_UU[2][0]⋅gammaBarXP1_UU[0][1]-gammaBarXP1_UU[2][1]⋅gammaBarXP1_UU[0][0])⋅FXP1_DD[0][1]\n"
          "																														  +(gammaBarXP1_UU[2][0]⋅gammaBarXP1_UU[0][2]-gammaBarXP1_UU[2][2]⋅gammaBarXP1_UU[0][0])⋅FXP1_DD[0][2]\n"
          "																														  +(gammaBarXP1_UU[2][1]⋅gammaBarXP1_UU[0][2]-gammaBarXP1_UU[2][2]⋅gammaBarXP1_UU[0][1])⋅FXP1_DD[1][2]))\n"
          "													       -( lhs_Z[gXM1YZ]⋅beta_U[gXM1YZ]"CX"-lhs_X[gXM1YZ]⋅beta_U[gXM1YZ]"CZ"\n"
          "															     +alpha[gXM1YZ]⋅eM2BgXM1YZ⋅( (gammaBarXM1_UU[2][0]⋅gammaBarXM1_UU[0][1]-gammaBarXM1_UU[2][1]⋅gammaBarXM1_UU[0][0])⋅FXM1_DD[0][1]\n"
          "																														  +(gammaBarXM1_UU[2][0]⋅gammaBarXM1_UU[0][2]-gammaBarXM1_UU[2][2]⋅gammaBarXM1_UU[0][0])⋅FXM1_DD[0][2]\n"
          "																														  +(gammaBarXM1_UU[2][1]⋅gammaBarXM1_UU[0][2]-gammaBarXM1_UU[2][2]⋅gammaBarXM1_UU[0][1])⋅FXM1_DD[1][2])))*i2DA.x\n"
          "													     +( ( lhs_Z[gXYP1Z]⋅beta_U[gXYP1Z]"CY"-lhs_Y[gXYP1Z]⋅beta_U[gXYP1Z]"CZ"\n"
          "															     +alpha[gXYP1Z]⋅eM2BgXYP1Z⋅( (gammaBarYP1_UU[2][0]⋅gammaBarYP1_UU[1][1]-gammaBarYP1_UU[2][1]⋅gammaBarYP1_UU[1][0])⋅FYP1_DD[0][1]\n"
          "																														  +(gammaBarYP1_UU[2][0]⋅gammaBarYP1_UU[1][2]-gammaBarYP1_UU[2][2]⋅gammaBarYP1_UU[1][0])⋅FYP1_DD[0][2]\n"
          "																														  +(gammaBarYP1_UU[2][1]⋅gammaBarYP1_UU[1][2]-gammaBarYP1_UU[2][2]⋅gammaBarYP1_UU[1][1])⋅FYP1_DD[1][2]))\n"
          "													       -( lhs_Z[gXYM1Z]⋅beta_U[gXYM1Z]"CY"-lhs_Y[gXYM1Z]⋅beta_U[gXYM1Z]"CZ"\n"
          "															     +alpha[gXYM1Z]⋅eM2BgXYM1Z⋅( (gammaBarYM1_UU[2][0]⋅gammaBarYM1_UU[1][1]-gammaBarYM1_UU[2][1]⋅gammaBarYM1_UU[1][0])⋅FYM1_DD[0][1]\n"
          "																														  +(gammaBarYM1_UU[2][0]⋅gammaBarYM1_UU[1][2]-gammaBarYM1_UU[2][2]⋅gammaBarYM1_UU[1][0])⋅FYM1_DD[0][2]\n"
          "																														  +(gammaBarYM1_UU[2][1]⋅gammaBarYM1_UU[1][2]-gammaBarYM1_UU[2][2]⋅gammaBarYM1_UU[1][1])⋅FYM1_DD[1][2])))*i2DA.y∎);\n"
        #endif
        #if (EQUATION==_012 || EQUATION==_C_012) && UPDATE__E_U==0
            //compute gammaBar^ab
          COMPUTE__gammaBar_UU__WITHOUT_ONE

            //compute e^(2*B)
          COMPUTE__e2B

            //update E^a
          S_REAL_OR_COMPLEX" divE    ="d_x("lhs_X","")"+"d_y("lhs_Y","")"+"d_z("lhs_Z","")",\n"
          "                  alphaE2B=∎alpha[gPosition]⋅e2B∎;\n"
          "E_U[gPosition]"CX C_UPDATE"∎( beta_U[gPosition]"CX"⋅divE\n"
          "													    +alphaE2B⋅( gammaBar_UU[0][0]⋅(d_D__lambda[0]-2*A_D[gPosition]"CX"⋅lambda[gPosition])\n"
          "														 					   +gammaBar_UU[0][1]⋅(d_D__lambda[1]-2*A_D[gPosition]"CY"⋅lambda[gPosition])\n"
          "																			   +gammaBar_UU[0][2]⋅(d_D__lambda[2]-2*A_D[gPosition]"CZ"⋅lambda[gPosition])))∎;\n"
          "E_U[gPosition]"CY C_UPDATE"∎( beta_U[gPosition]"CY"⋅divE\n"
          "													    +alphaE2B⋅( gammaBar_UU[1][0]⋅(d_D__lambda[0]-2*A_D[gPosition]"CX"⋅lambda[gPosition])\n"
          "																			   +gammaBar_UU[1][1]⋅(d_D__lambda[1]-2*A_D[gPosition]"CY"⋅lambda[gPosition])\n"
          "																			   +gammaBar_UU[1][2]⋅(d_D__lambda[2]-2*A_D[gPosition]"CZ"⋅lambda[gPosition])))∎;\n"
          "E_U[gPosition]"CZ C_UPDATE"∎( beta_U[gPosition]"CZ"⋅divE\n"
          "													    +alphaE2B⋅( gammaBar_UU[2][0]⋅(d_D__lambda[0]-2*A_D[gPosition]"CX"⋅lambda[gPosition])\n"
          "																			   +gammaBar_UU[2][1]⋅(d_D__lambda[1]-2*A_D[gPosition]"CY"⋅lambda[gPosition])\n"
          "																			   +gammaBar_UU[2][2]⋅(d_D__lambda[2]-2*A_D[gPosition]"CZ"⋅lambda[gPosition])))∎;\n"
        #endif
        #if (EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012) && UPDATE__E_U==1
          #if RADIATION_BOUNDARY
            MISSING //Cause a compiler error, because the radiation boundary condition is not implemented for UPDATE__E_U==1
          #endif

            //direct computation
          "compute__E_U(E_U,phi,A_D,B,gammaBar_xx,gammaBar_xy,gammaBar_xz,gammaBar_yy,gammaBar_yz,gammaBar_zz,K,ABar_xx,ABar_xy,ABar_xz,ABar_yy,ABar_yz,ABar_zz,GammaBar_U,i2DA);\n"
        #endif
      OPEN_CL_END_R_U_3D("E_U","0","0","0"),

    #endif //##########################################################################################################################################################################################
    #if EQUATION==_012_KG || EQUATION==_012_C_KG

        /*update Phi via (implemented for real and complex case)
            Phi+=dT*d_t Phi*/
      "__kernel void update__Phi(__global   "S_REAL_OR_COMPLEX" *Phi,\n"
                                 #if RADIATION_BOUNDARY || DISSIPATION==1
      "													   __global "S_REAL_OR_COMPLEX" *lhs,\n"
                                 #endif
      "													 __global   "S_REAL_OR_COMPLEX" *d_t__Phi,\n"
      "													 const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //i2DA for radiation boundary condition and iDA for numerical dissipation
      OPEN_CL_BEGIN_RD0_3D
        "Phi[gPosition]"UPDATE_D"d_t__Phi[gPosition]);\n"
      OPEN_CL_END_R_3D("Phi","("S_REAL_OR_COMPLEX")"QUOTE_VALUE((INFINITY__Phi)),"1"),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update d_t Phi via (see (@C63.1) and @N30f; implemented for real and complex case)
            d_t Phi+=dT*(Delta Phi+2*(...)+Phi*(...))*/
      "__kernel void update__d_t__Phi(__global   "S_REAL_OR_COMPLEX" *d_t__Phi,\n"
      "																__global   "S_REAL_OR_COMPLEX" *     lhs,\n"
      "																__global   "S_REAL_OR_COMPLEX" *     lambda,\n"
      "															  __global   "S_REAL_OR_COMPLEX" *     phi,\n"
      "																__global   "S_RC_VECTOR"       *     A_D,\n"
      "																__global   "S_REAL_OR_COMPLEX" *     Phi,\n"
      "															  const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA2,const "S_VECTOR" iDA)\n" //i2DA for radiation boundary condition and iDA for numerical dissipation
      OPEN_CL_BEGIN_RD1E_3D
          //compute d_a Phi
        COMPUTE__d_D__Phi

          //update d_t Phi
        ONE
        S_REAL_OR_COMPLEX" Phi2       =∎Phi[gPosition]⋅Phi[gPosition]∎,\n"
        "                  iPhi2      =∎one÷Phi2∎;\n"
        #if INTEGRATOR!=2
            //forward Euler and Runge-Kutta 4th order (see (@J02.1))
          "d_t__Phi[gPosition]"UPDATE_D"∎ "d_xx("Phi","")"+"d_yy("Phi","")"+"d_zz("Phi","")"\n"
          "	 													   +2*( phi[gPosition]⋅lhs[gPosition]⋅iPhi2\n"
          "																   +A_D[gPosition]"CX"⋅d_D__Phi[0]+A_D[gPosition]"CY"⋅d_D__Phi[1]+A_D[gPosition]"CZ"⋅d_D__Phi[2])\n"
          "														   +Phi[gPosition]⋅( A_D[gPosition]"CX"⋅A_D[gPosition]"CX"+A_D[gPosition]"CY"⋅A_D[gPosition]"CY"+A_D[gPosition]"CZ"⋅A_D[gPosition]"CZ"\n"
          "																							  -phi[gPosition]⋅phi[gPosition]⋅iPhi2⋅iPhi2\n"
          "																						    +2./3*lambda[gPosition]⋅Phi2)∎);\n"
        #else
            //backward Euler (see (@J02.1))
          "d_t__Phi[gPosition]=∎(lhs[gPosition]+dT*( "d_xx("Phi","")"+"d_yy("Phi","")"+"d_zz("Phi","")"\n"
          "           														  +2*(A_D[gPosition]"CX"⋅d_D__Phi[0]+A_D[gPosition]"CY"⋅d_D__Phi[1]+A_D[gPosition]"CZ"⋅d_D__Phi[2])\n"
          "												            		  +Phi[gPosition]⋅( A_D[gPosition]"CX"⋅A_D[gPosition]"CX"+A_D[gPosition]"CY"⋅A_D[gPosition]"CY"+A_D[gPosition]"CZ"⋅A_D[gPosition]"CZ"\n"
          "																		            					 -phi[gPosition]⋅phi[gPosition]⋅iPhi2⋅iPhi2\n"
          "																						               +2./3*lambda[gPosition]⋅Phi2)))÷\n"
          "										  (one-2*dT*phi[gPosition]⋅iPhi2)∎;\n"
        #endif
      OPEN_CL_END_R_3D("d_t__Phi","0","1"),

    #endif //##########################################################################################################################################################################################
    #if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012

        /*update alpha via geodesic (for alpha_initial=0) or 1+log slicing (see @D85 and @D88; implemented for real and complex case)
            alpha+=0
            alpha+=dT*(beta^a*grad_a alpha-2*alpha*K)*/
      "__kernel void update__alpha(__global "S_REAL_OR_COMPLEX" *alpha,\n"
      "														 __global "S_REAL_OR_COMPLEX" *lhs,\n"
      "                            __global "S_RC_VECTOR"       *beta_U,\n"
      "												     __global "S_REAL_OR_COMPLEX" *K,\n"
      "													   const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      #if SLICING__alpha==0
        OPEN_CL_BEGIN_R1_3D
      #else
        OPEN_CL_BEGIN_RD1_3D
      #endif
        #if SLICING__alpha==0
            //geodesic slicing
          "alpha[gPosition]"UPDATE"0;\n"
        #else
            //1+log slicing

            //compute d_a lhs
          COMPUTE__d_D__lhs

            //update alpha
          "alpha[gPosition]"UPDATE_D"∎ beta_U[gPosition]"CX"⋅d_D__lhs[0]+beta_U[gPosition]"CY"⋅d_D__lhs[1]+beta_U[gPosition]"CZ"⋅d_D__lhs[2]\n"
          "													  -2*lhs[gPosition]⋅K[gPosition]∎);\n"
        #endif

        #if EQUATION==_C_012 && RADIATION_BOUNDARY         
          MISSING /*Cause a compiler error, because I am no longer sure about the speed sqrt(alpha) used below, where a factor 2 may be missing and for the complex case anyway a thorough derivation would be
                    required.*/
        #endif 
      OPEN_CL_END_R_3D("alpha","1","sqrt(lhs[gPosition])"),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update beta^a via geodesic (for beta^a_initial=b^a_initial=0) or hyperbolic gamma driver slicing (see @D85 and @D88; implemented for real and complex case)
            beta^a+=0
            beta^a+=dT*b^a
            beta^a+=dT*(b^a+beta^b*grad_b beta^a)*/
      "__kernel void update__beta_U(__global   "S_RC_VECTOR"       *beta_U,\n"
                                    #if SLICING__beta_U==2 || RADIATION_BOUNDARY || DISSIPATION==1
      "	  												 	  __global "S_REAL_OR_COMPLEX" *lhs_X,__global "S_REAL_OR_COMPLEX" *lhs_Y,__global "S_REAL_OR_COMPLEX" *lhs_Z,\n"
                                    #endif
      "															__global   "S_RC_VECTOR"       *b_U,\n"
      "															const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      #if SLICING__beta_U==0
        OPEN_CL_BEGIN_R0_3D
      #elif SLICING__beta_U==1 || SLICING__beta_U==3
        OPEN_CL_BEGIN_RD0_3D
      #else
        OPEN_CL_BEGIN_RD1_3D
      #endif
        #if SLICING__beta_U==0
            //geodesic slicing
          "beta_U[gPosition].xyz"UPDATE"0;\n"
          #ifdef USE_IMAGINARY_PART
            "beta_U[gPosition].s456"UPDATE"0;\n"
          #endif
        #elif SLICING__beta_U==1 || SLICING__beta_U==3
            //hyperbolic gamma driver
          "beta_U[gPosition]"CX UPDATE_D_X"b_U[gPosition]"CX");\n"
          "beta_U[gPosition]"CY UPDATE_D_Y"b_U[gPosition]"CY");\n"
          "beta_U[gPosition]"CZ UPDATE_D_Z"b_U[gPosition]"CZ");\n"
        #else
            //advective hyperbolic Gamma driver

            //compute d_a lhs^b
          COMPUTE__d_D__lhs_U

            //update beta^a
          "beta_U[gPosition]"CX UPDATE_D_X"∎b_U[gPosition]"CX"+lhs_X[gPosition]⋅d_D__lhs_U[0][0]+lhs_Y[gPosition]⋅d_D__lhs_U[1][0]+lhs_Z[gPosition]⋅d_D__lhs_U[2][0]∎);\n"
          "beta_U[gPosition]"CY UPDATE_D_Y"∎b_U[gPosition]"CY"+lhs_X[gPosition]⋅d_D__lhs_U[0][1]+lhs_Y[gPosition]⋅d_D__lhs_U[1][1]+lhs_Z[gPosition]⋅d_D__lhs_U[2][1]∎);\n"
          "beta_U[gPosition]"CZ UPDATE_D_Z"∎b_U[gPosition]"CZ"+lhs_X[gPosition]⋅d_D__lhs_U[0][2]+lhs_Y[gPosition]⋅d_D__lhs_U[1][2]+lhs_Z[gPosition]⋅d_D__lhs_U[2][2]∎);\n"
        #endif
      OPEN_CL_END_R_U_3D("beta_U","0","0","0"),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update b^a via geodesic (for beta^a_initial=b^a_initial=0) or hyperbolic gamma driver slicing (see @D85 and @D88; implemented for real and complex case)
            b^a+=0
            b^a+=dT*(3/4*d_t GammaBar^a-eta*b^a)*/
      "__kernel void update__b_U(__global   "S_RC_VECTOR"       *b_U,\n"
                                 #if SLICING__beta_U==2 || RADIATION_BOUNDARY || DISSIPATION==1
      "													   __global "S_REAL_OR_COMPLEX" *lhs_X,__global "S_REAL_OR_COMPLEX" *lhs_Y,__global "S_REAL_OR_COMPLEX" *lhs_Z,\n"
                                 #else
      "													   __global "S_RC_VECTOR"       *lhs_U,\n"
                                 #endif
                                 #if SLICING__beta_U==2
      " 												   __global "S_RC_VECTOR"       *beta_U,\n"
                                 #endif
      "                          __global   "S_RC_VECTOR"       *d_t__GammaBar_U,\n"
      "											     const "S_REAL" eta,const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      #if SLICING__beta_U==0
        OPEN_CL_BEGIN_R0_3D
      #elif SLICING__beta_U==1 || SLICING__beta_U==3
        OPEN_CL_BEGIN_RD0_3D
      #else
        OPEN_CL_BEGIN_RD1_3D
      #endif
        #if SLICING__beta_U==0
            //geodesic slicing
          "b_U[gPosition].xyz"UPDATE"0;\n"
          #ifdef USE_IMAGINARY_PART
            "b_U[gPosition].s456"UPDATE"0;\n"
          #endif
        #else
            //ancillary definitions
          #if SLICING__beta_U==2 || RADIATION_BOUNDARY || DISSIPATION==1
            #define lhs_X "lhs_X[gPosition]"
            #define lhs_Y "lhs_Y[gPosition]"
            #define lhs_Z "lhs_Z[gPosition]"
          #else
            #define lhs_X "lhs_U[gPosition]"CX
            #define lhs_Y "lhs_U[gPosition]"CY
            #define lhs_Z "lhs_U[gPosition]"CZ
          #endif

            //update b^a
          #if SLICING__beta_U==1
              //hyperbolic Gamma driver
            "b_U[gPosition]"CX UPDATE_D_X".75*d_t__GammaBar_U[gPosition]"CX"-eta*"lhs_X");\n"
            "b_U[gPosition]"CY UPDATE_D_Y".75*d_t__GammaBar_U[gPosition]"CY"-eta*"lhs_Y");\n"
            "b_U[gPosition]"CZ UPDATE_D_Z".75*d_t__GammaBar_U[gPosition]"CZ"-eta*"lhs_Z");\n"
          #elif SLICING__beta_U==3
              //modified hyperbolic Gamma driver
            "b_U[gPosition]"CX UPDATE_D_X".1*d_t__GammaBar_U[gPosition]"CX"-eta*"lhs_X");\n"
            "b_U[gPosition]"CY UPDATE_D_Y".1*d_t__GammaBar_U[gPosition]"CY"-eta*"lhs_Y");\n"
            "b_U[gPosition]"CZ UPDATE_D_Z".1*d_t__GammaBar_U[gPosition]"CZ"-eta*"lhs_Z");\n"
          #else
              //compute d_a lhs^b
            COMPUTE__d_D__lhs_U

              //compute d_a d_t GammaBar^b
            COMPUTE__d_D__d_t__GammaBar_U

              //advective hyperbolic Gamma driver
            "b_U[gPosition]"CX UPDATE_D_X"∎ .75*( d_t__GammaBar_U[gPosition]"CX"-beta_U[gPosition]"CX"⋅d_D__d_t__GammaBar_U[0][0]\n"
            "														 					 											        -beta_U[gPosition]"CY"⋅d_D__d_t__GammaBar_U[1][0]\n"
            "																														        -beta_U[gPosition]"CZ"⋅d_D__d_t__GammaBar_U[2][0])\n"
            "													     +beta_U[gPosition]"CX"⋅d_D__lhs_U[0][0]+beta_U[gPosition]"CY"⋅d_D__lhs_U[1][0]+beta_U[gPosition]"CZ"⋅d_D__lhs_U[2][0]-eta*"lhs_X"∎);\n"
            "b_U[gPosition]"CY UPDATE_D_Y"∎ .75*( d_t__GammaBar_U[gPosition]"CY"-beta_U[gPosition]"CX"⋅d_D__d_t__GammaBar_U[0][1]\n"
            "														 															          -beta_U[gPosition]"CY"⋅d_D__d_t__GammaBar_U[1][1]\n"
            "																													          -beta_U[gPosition]"CZ"⋅d_D__d_t__GammaBar_U[2][1])\n"
            "													     +beta_U[gPosition]"CX"⋅d_D__lhs_U[0][1]+beta_U[gPosition]"CY"⋅d_D__lhs_U[1][1]+beta_U[gPosition]"CZ"⋅d_D__lhs_U[2][1]-eta*"lhs_Y"∎);\n"
            "b_U[gPosition]"CZ UPDATE_D_Z"∎ .75*( d_t__GammaBar_U[gPosition]"CZ"-beta_U[gPosition]"CX"⋅d_D__d_t__GammaBar_U[0][2]\n"
            "														 																        -beta_U[gPosition]"CY"⋅d_D__d_t__GammaBar_U[1][2]\n"
            "																														        -beta_U[gPosition]"CZ"⋅d_D__d_t__GammaBar_U[2][2])\n"
            "													     +beta_U[gPosition]"CX"⋅d_D__lhs_U[0][2]+beta_U[gPosition]"CY"⋅d_D__lhs_U[1][2]+beta_U[gPosition]"CZ"⋅d_D__lhs_U[2][2]-eta*"lhs_Z"∎);\n"
          #endif
        #endif
      OPEN_CL_END_R_U_3D("b_U","0","0","0"),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update B via (see @D85 and @D88; implemented for real and complex case)
            B+=dT*((grad_a beta^a-alpha*K)/6+beta^a*grad_a B)*/
      "__kernel void update__B(__global "S_REAL_OR_COMPLEX" *B,__global "S_REAL_OR_COMPLEX" *lhs,__global "S_REAL_OR_COMPLEX" *alpha,__global "S_RC_VECTOR" *beta_U,__global "S_REAL_OR_COMPLEX" *K,\n"
      "                        const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RD1_3D
          //compute d_a lhs
        COMPUTE__d_D__lhs

          //update B
        "B[gPosition]"UPDATE_D"∎ ( "d_x("beta_U",CX)"+"d_y("beta_U",CY)"+"d_z("beta_U",CZ)"\n"
        "											  	-alpha[gPosition]⋅K[gPosition])/6\n"
        "											  +beta_U[gPosition]"CX"⋅d_D__lhs[0]+beta_U[gPosition]"CY"⋅d_D__lhs[1]+beta_U[gPosition]"CZ"⋅d_D__lhs[2]∎);\n"
        OPEN_CL_END_R_3D("B","0","1"),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update gammaBar_ab via (see @D85 and @D88; implemented for real and complex case)
            gammaBar_ab+=dT*(-2*alpha*ABar_ab+...)*/
      "__kernel void update__gammaBar_DD(__global "S_REAL_OR_COMPLEX" *gammaBar_xx,__global "S_REAL_OR_COMPLEX" *gammaBar_xy,__global "S_REAL_OR_COMPLEX" *gammaBar_xz,\n"
      "													                                                   __global "S_REAL_OR_COMPLEX" *gammaBar_yy,__global "S_REAL_OR_COMPLEX" *gammaBar_yz,\n"
      "												                                                                                               __global "S_REAL_OR_COMPLEX" *gammaBar_zz,\n"
      "														       __global "S_REAL_OR_COMPLEX" *lhs_xx     ,__global "S_REAL_OR_COMPLEX" *lhs_xy     ,__global "S_REAL_OR_COMPLEX" *lhs_xz,\n"
      "					    							                                                 __global "S_REAL_OR_COMPLEX" *lhs_yy     ,__global "S_REAL_OR_COMPLEX" *lhs_yz,\n"
      " 							    																  					      							                                   __global "S_REAL_OR_COMPLEX" *lhs_zz,\n"
      "                                  __global "S_REAL_OR_COMPLEX" *alpha,\n"
      "    					                     __global "S_RC_VECTOR"       *beta_U,\n"
      "												           __global "S_REAL_OR_COMPLEX" *ABar_xx    ,__global "S_REAL_OR_COMPLEX" *ABar_xy    ,__global "S_REAL_OR_COMPLEX" *ABar_xz,\n"
      "													                                                   __global "S_REAL_OR_COMPLEX" *ABar_yy    ,__global "S_REAL_OR_COMPLEX" *ABar_yz,\n"
      "												                                                                                               __global "S_REAL_OR_COMPLEX" *ABar_zz,\n"
      "																   const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RD1_3D
          //compute d_a lhs_bc
        COMPUTE__d_D__lhs_DD

          //compute d_a beta^b
        COMPUTE__d_D__beta_U

          //compute 2./3*grad_a beta^a
        COMPUTE__FDivbeta_U

          //update gammaBar_ab
        "gammaBar_xx[gPosition]"UPDATE_D_xx"∎-2*alpha[gPosition]⋅ABar_xx[gPosition]-lhs_xx[gPosition]⋅fDivbeta_U\n"
        "																     +beta_U[gPosition]"CX"⋅d_D__lhs_DD[0][0][0]+2*lhs_xx[gPosition]⋅d_D__beta_U[0][0]\n"
        "																     +beta_U[gPosition]"CY"⋅d_D__lhs_DD[1][0][0]+2*lhs_xy[gPosition]⋅d_D__beta_U[0][1]\n"
        "																     +beta_U[gPosition]"CZ"⋅d_D__lhs_DD[2][0][0]+2*lhs_xz[gPosition]⋅d_D__beta_U[0][2]∎);\n"
        "gammaBar_yy[gPosition]"UPDATE_D_yy"∎-2*alpha[gPosition]⋅ABar_yy[gPosition]-lhs_yy[gPosition]⋅fDivbeta_U\n"
        "																     +beta_U[gPosition]"CX"⋅d_D__lhs_DD[0][1][1]+2*lhs_xy[gPosition]⋅d_D__beta_U[1][0]\n"
        "																     +beta_U[gPosition]"CY"⋅d_D__lhs_DD[1][1][1]+2*lhs_yy[gPosition]⋅d_D__beta_U[1][1]\n"
        "																     +beta_U[gPosition]"CZ"⋅d_D__lhs_DD[2][1][1]+2*lhs_yz[gPosition]⋅d_D__beta_U[1][2]∎);\n"
        "gammaBar_zz[gPosition]"UPDATE_D_zz"∎-2*alpha[gPosition]⋅ABar_zz[gPosition]-lhs_zz[gPosition]⋅fDivbeta_U\n"
        "																     +beta_U[gPosition]"CX"⋅d_D__lhs_DD[0][2][2]+2*lhs_xz[gPosition]⋅d_D__beta_U[2][0]\n"
        "																     +beta_U[gPosition]"CY"⋅d_D__lhs_DD[1][2][2]+2*lhs_yz[gPosition]⋅d_D__beta_U[2][1]\n"
        "																     +beta_U[gPosition]"CZ"⋅d_D__lhs_DD[2][2][2]+2*lhs_zz[gPosition]⋅d_D__beta_U[2][2]∎);\n"
        "gammaBar_xy[gPosition]"UPDATE_D_xy"∎-2*alpha[gPosition]⋅ABar_xy[gPosition]-lhs_xy[gPosition]⋅fDivbeta_U\n"
        "																     +beta_U[gPosition]"CX"⋅d_D__lhs_DD[0][0][1]+lhs_xx[gPosition]⋅d_D__beta_U[1][0]+lhs_xy[gPosition]⋅(d_D__beta_U[0][0]+d_D__beta_U[1][1])\n"
        "																     +beta_U[gPosition]"CY"⋅d_D__lhs_DD[1][0][1]																		+lhs_yy[gPosition]⋅ d_D__beta_U[0][1]\n"
        "																     +beta_U[gPosition]"CZ"⋅d_D__lhs_DD[2][0][1]+lhs_xz[gPosition]⋅d_D__beta_U[1][2]+lhs_yz[gPosition]⋅ d_D__beta_U[0][2]∎);\n"
        "gammaBar_xz[gPosition]"UPDATE_D_xz"∎-2*alpha[gPosition]⋅ABar_xz[gPosition]-lhs_xz[gPosition]⋅fDivbeta_U\n"
        "																     +beta_U[gPosition]"CX"⋅d_D__lhs_DD[0][0][2]+lhs_xx[gPosition]⋅d_D__beta_U[2][0]+lhs_xz[gPosition]⋅(d_D__beta_U[0][0]+d_D__beta_U[2][2])\n"
        "																     +beta_U[gPosition]"CY"⋅d_D__lhs_DD[1][0][2]+lhs_xy[gPosition]⋅d_D__beta_U[2][1]+lhs_yz[gPosition]⋅ d_D__beta_U[0][1]\n"
        "																     +beta_U[gPosition]"CZ"⋅d_D__lhs_DD[2][0][2]																		+lhs_zz[gPosition]⋅ d_D__beta_U[0][2]∎);\n"
        "gammaBar_yz[gPosition]"UPDATE_D_yz"∎-2*alpha[gPosition]⋅ABar_yz[gPosition]-lhs_yz[gPosition]⋅fDivbeta_U\n"
        "																     +beta_U[gPosition]"CX"⋅d_D__lhs_DD[0][1][2]+lhs_xy[gPosition]⋅d_D__beta_U[2][0]+lhs_xz[gPosition]⋅ d_D__beta_U[1][0]\n"
        "																     +beta_U[gPosition]"CY"⋅d_D__lhs_DD[1][1][2]+lhs_yy[gPosition]⋅d_D__beta_U[2][1]+lhs_yz[gPosition]⋅(d_D__beta_U[1][1]+d_D__beta_U[2][2])\n"
        "																     +beta_U[gPosition]"CZ"⋅d_D__lhs_DD[2][1][2]																		+lhs_zz[gPosition]⋅ d_D__beta_U[1][2]∎);\n"
      OPEN_CL_END_R_DD_3D("gammaBar",1,1,1,0,0,0),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update K via (see @D85 and @D88; implemented for real and complex case)
            K+=dT*(alpha*(ABar_ab*ABar^ab+K^2/3)+...)*/
      "__kernel void update__K(__global   "S_REAL_OR_COMPLEX" *K,\n"
      "												 __global   "S_REAL_OR_COMPLEX" *lhs,\n"
                               #if EQUATION==_012 || EQUATION==_C_012
      "											     __global "S_REAL_OR_COMPLEX" *lambda,\n"
                               #endif
                               #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      "											     __global "S_REAL_OR_COMPLEX" *phi,\n"
                               #endif
                               #if EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      "											     __global "S_RC_VECTOR"       *A_D,\n"
                               #endif
                               #if EQUATION==_12_EM
      "											     __global "S_VECTOR"          *E_U,\n"
                               #endif
      "                        __global   "S_REAL_OR_COMPLEX" *alpha,\n"
      "                        __global   "S_RC_VECTOR"       *beta_U,\n"
      "                        __global   "S_REAL_OR_COMPLEX" *B,\n"
      "												 __global   "S_REAL_OR_COMPLEX" *gammaBar_xx,__global "S_REAL_OR_COMPLEX" *gammaBar_xy,__global "S_REAL_OR_COMPLEX" *gammaBar_xz,\n"
      "													                                           __global "S_REAL_OR_COMPLEX" *gammaBar_yy,__global "S_REAL_OR_COMPLEX" *gammaBar_yz,\n"
      "												                                                                                       __global "S_REAL_OR_COMPLEX" *gammaBar_zz,\n"
      "												 __global   "S_REAL_OR_COMPLEX" *ABar_xx    ,__global "S_REAL_OR_COMPLEX" *ABar_xy    ,__global "S_REAL_OR_COMPLEX" *ABar_xz,\n"
      "													                                           __global "S_REAL_OR_COMPLEX" *ABar_yy    ,__global "S_REAL_OR_COMPLEX" *ABar_yz,\n"
      "												                                                                                       __global "S_REAL_OR_COMPLEX" *ABar_zz,\n"
      "                        __global   "S_RC_VECTOR"       *GammaBar_U,\n"
      "											   const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA2,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RD12_3D
          //compute d_a lhs
        COMPUTE__d_D__lhs

        #if EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
            //compute d_a A_b
          COMPUTE__d_D__A_D
        #endif

          //compute d_a alpha
        COMPUTE__d_D__alpha

          //compute d_a B
        COMPUTE__d_D__B

          //compute d_ab alpha
        COMPUTE__d_DD__alpha

          //compute gammaBar^ab
        COMPUTE__gammaBar_UU

        #if EQUATION==_12_EM
            //compute F^a_b
          COMPUTE__F_UD
        #endif

          //compute ABar^ab
        COMPUTE__ABar_UU

          //compute e^(-4*B)
        COMPUTE__eM4B

          //update K
        "K[gPosition]"UPDATE_D"∎ alpha[gPosition]⋅(    ABar_xx[gPosition]⋅ABar_UU[0][0]+ABar_yy[gPosition]⋅ABar_UU[1][1]+ABar_zz[gPosition]⋅ABar_UU[2][2]\n"
        "																				   +2*(ABar_xy[gPosition]⋅ABar_UU[0][1]+ABar_xz[gPosition]⋅ABar_UU[0][2]+ABar_yz[gPosition]⋅ABar_UU[1][2])\n"
        "																				   +lhs[gPosition]⋅lhs[gPosition]/3)\n"
        "											  +beta_U[gPosition]"CX"⋅d_D__lhs[0]+beta_U[gPosition]"CY"⋅d_D__lhs[1]+beta_U[gPosition]"CZ"⋅d_D__lhs[2]\n"
        "											  -eM4B⋅( gammaBar_UU[0][0]⋅(d_DD__alpha[0][0]+2* d_D__alpha[0]⋅d_D__B[0])\n"
        "														   +gammaBar_UU[1][1]⋅(d_DD__alpha[1][1]+2* d_D__alpha[1]⋅d_D__B[1])\n"
        "														   +gammaBar_UU[2][2]⋅(d_DD__alpha[2][2]+2* d_D__alpha[2]⋅d_D__B[2])\n"
        "														   +gammaBar_UU[0][1]⋅(d_DD__alpha[0][1]+2*(d_D__alpha[0]⋅d_D__B[1]+d_D__alpha[1]⋅d_D__B[0]))\n"
        "														   +gammaBar_UU[0][2]⋅(d_DD__alpha[0][2]+2*(d_D__alpha[0]⋅d_D__B[2]+d_D__alpha[2]⋅d_D__B[0]))\n"
        "														   +gammaBar_UU[1][2]⋅(d_DD__alpha[1][2]+2*(d_D__alpha[1]⋅d_D__B[2]+d_D__alpha[2]⋅d_D__B[1]))\n"
        "														   -GammaBar_U[gPosition]"CX"⋅d_D__alpha[0]-GammaBar_U[gPosition]"CY"⋅d_D__alpha[1]-GammaBar_U[gPosition]"CZ"⋅d_D__alpha[2])∎);\n"
        #if EQUATION==_12_EM
          "K[gPosition]"C_UPDATE"alpha[gPosition]*exp(-8*B[gPosition])*(     gammaBar_xx[gPosition]*E_U[gPosition].x*E_U[gPosition].x\n"
          "																																	+gammaBar_yy[gPosition]*E_U[gPosition].y*E_U[gPosition].y\n"
          "																																	+gammaBar_zz[gPosition]*E_U[gPosition].z*E_U[gPosition].z\n"
          "																															+2*( gammaBar_xy[gPosition]*E_U[gPosition].x*E_U[gPosition].y\n"
          "																																	+gammaBar_xz[gPosition]*E_U[gPosition].x*E_U[gPosition].z\n"
          "																																	+gammaBar_yz[gPosition]*E_U[gPosition].y*E_U[gPosition].z)\n"
          "																															-.5*( F_UD[0][0]*F_UD[0][0]+F_UD[0][1]*F_UD[1][0]+F_UD[0][2]*F_UD[2][0]\n"
          "																									 								 +F_UD[1][0]*F_UD[0][1]+F_UD[1][1]*F_UD[1][1]+F_UD[1][2]*F_UD[2][1]\n"
          "																									 								 +F_UD[2][0]*F_UD[0][2]+F_UD[2][1]*F_UD[1][2]+F_UD[2][2]*F_UD[2][2]));\n"
        #elif EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
          //compute e^(-6*B)
          COMPUTE__eM6B

          "K[gPosition]"C_UPDATE"∎2*alpha[gPosition]⋅( eM4B⋅( gammaBar_UU[0][0]⋅(d_D__A_D[0][0]							 +   A_D[gPosition]"CX"⋅(2*d_D__B[0]-A_D[gPosition]"CX"))\n"
          "																									 +gammaBar_UU[1][1]⋅(d_D__A_D[1][1]							 +   A_D[gPosition]"CY"⋅(2*d_D__B[1]-A_D[gPosition]"CY"))\n"
          "																									 +gammaBar_UU[2][2]⋅(d_D__A_D[2][2]							 +   A_D[gPosition]"CZ"⋅(2*d_D__B[2]-A_D[gPosition]"CZ"))\n"
          "																									 +gammaBar_UU[0][1]⋅(d_D__A_D[0][1]+d_D__A_D[1][0]+2*(A_D[gPosition]"CX"⋅(  d_D__B[1]-A_D[gPosition]"CY")+A_D[gPosition]"CY"⋅d_D__B[0]))\n"
          "																									 +gammaBar_UU[0][2]⋅(d_D__A_D[0][2]+d_D__A_D[2][0]+2*(A_D[gPosition]"CX"⋅(  d_D__B[2]-A_D[gPosition]"CZ")+A_D[gPosition]"CZ"⋅d_D__B[0]))\n"
          "																								 	 +gammaBar_UU[1][2]⋅(d_D__A_D[1][2]+d_D__A_D[2][1]+2*(A_D[gPosition]"CY"⋅(  d_D__B[2]-A_D[gPosition]"CZ")+A_D[gPosition]"CZ"⋅d_D__B[1]))\n"
          "																									 -GammaBar_U[gPosition]"CX"⋅A_D[gPosition]"CX"-GammaBar_U[gPosition]"CY"⋅A_D[gPosition]"CY"-GammaBar_U[gPosition]"CZ"⋅A_D[gPosition]"CZ")\n"
          "												                    -eM6B⋅phi[gPosition]⋅lhs[gPosition])∎;\n"
          #endif
        #if EQUATION==_012 || EQUATION==_C_012
          "K[gPosition]"C_UPDATE"∎(-alpha[gPosition]⋅lambda[gPosition])∎;\n"
        #endif
      OPEN_CL_END_R_3D("K","("S_REAL_OR_COMPLEX")"QUOTE_VALUE((INFINITY__K)),"1"),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update ABar_ab via (see @D85f and @D88; implemented for real and complex case)
            ABar_ab+=dT*(e^(-4*B)*(...)+...)*/
      "__kernel void update__ABar_DD(__global   "S_REAL_OR_COMPLEX" *ABar_xx    ,__global "S_REAL_OR_COMPLEX" *ABar_xy    ,__global "S_REAL_OR_COMPLEX" *ABar_xz,\n"
      "													                                                 __global "S_REAL_OR_COMPLEX" *ABar_yy    ,__global "S_REAL_OR_COMPLEX" *ABar_yz,\n"
      "												                                                                                             __global "S_REAL_OR_COMPLEX" *ABar_zz,\n"
      "														   __global   "S_REAL_OR_COMPLEX" *lhs_xx     ,__global "S_REAL_OR_COMPLEX" *lhs_xy     ,__global "S_REAL_OR_COMPLEX" *lhs_xz,\n"
      "					    							                                               __global "S_REAL_OR_COMPLEX" *lhs_yy     ,__global "S_REAL_OR_COMPLEX" *lhs_yz,\n"
      " 							    																  	  					                          							         __global "S_REAL_OR_COMPLEX" *lhs_zz,\n"
                                     #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      "												 	       __global "S_REAL_OR_COMPLEX" *phi,\n"
                                     #endif
                                     #if EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      "												 	       __global "S_RC_VECTOR"       *A_D,\n"
                                     #endif
                                     #if EQUATION==_12_EM
      "												 	       __global "S_VECTOR"          *E_U,\n"
                                     #endif
      "                              __global   "S_REAL_OR_COMPLEX" *alpha,\n"
      "                              __global   "S_RC_VECTOR"       *beta_U,\n"
      "                              __global   "S_REAL_OR_COMPLEX" *B,\n"
      "												       __global   "S_REAL_OR_COMPLEX" *gammaBar_xx,__global "S_REAL_OR_COMPLEX" *gammaBar_xy,__global "S_REAL_OR_COMPLEX" *gammaBar_xz,\n"
      "													                                                 __global "S_REAL_OR_COMPLEX" *gammaBar_yy,__global "S_REAL_OR_COMPLEX" *gammaBar_yz,\n"
      "												                                                                                             __global "S_REAL_OR_COMPLEX" *gammaBar_zz,\n"
      "                              __global   "S_REAL_OR_COMPLEX" *K,\n"
      "	  						    					 __global   "S_RC_VECTOR"       *GammaBar_U,\n"
      "											         const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA2,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RD12_3D
          //set lhs_ab (turned out to be a small optimization)
        S_REAL_OR_COMPLEX" lhs_DD[3][3];\n"
        "lhs_DD[0][0]=lhs_xx[gPosition]; lhs_DD[0][1]=lhs_xy[gPosition]; lhs_DD[0][2]=lhs_xz[gPosition];\n"
        "lhs_DD[1][0]=lhs_xy[gPosition]; lhs_DD[1][1]=lhs_yy[gPosition]; lhs_DD[1][2]=lhs_yz[gPosition];\n"
        "lhs_DD[2][0]=lhs_xz[gPosition]; lhs_DD[2][1]=lhs_yz[gPosition]; lhs_DD[2][2]=lhs_zz[gPosition];\n"

          //set gammaBar_ab (turned out to be a small optimization)
        S_REAL_OR_COMPLEX" gammaBar_DD[3][3];\n"
        "gammaBar_DD[0][0]=gammaBar_xx[gPosition]; gammaBar_DD[0][1]=gammaBar_xy[gPosition]; gammaBar_DD[0][2]=gammaBar_xz[gPosition];\n"
        "gammaBar_DD[1][0]=gammaBar_xy[gPosition]; gammaBar_DD[1][1]=gammaBar_yy[gPosition]; gammaBar_DD[1][2]=gammaBar_yz[gPosition];\n"
        "gammaBar_DD[2][0]=gammaBar_xz[gPosition]; gammaBar_DD[2][1]=gammaBar_yz[gPosition]; gammaBar_DD[2][2]=gammaBar_zz[gPosition];\n"

          //compute d_a lhs_bc
        COMPUTE__d_D__lhs_DD

        #if EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
            //compute d_a A_b
          COMPUTE__d_D__A_D
        #endif

          //compute d_a alpha
        COMPUTE__d_D__alpha

          //compute d_a beta^b
        COMPUTE__d_D__beta_U

          //compute d_ab alpha
        COMPUTE__d_DD__alpha

          //compute gammaBar^ab
        COMPUTE__gammaBar_UU

        #if EQUATION==_12_EM
            //compute E_a
          COMPUTE__E_D

            //compute F^a_b
          COMPUTE__F_UD
        #endif

          //compute ^3 R_ab
        COMPUTE__R_DD

          //compute ^3 R
        COMPUTE__R

          //compute 2./3*grad_a beta^a
        COMPUTE__FDivbeta_U

          //compute ABar_a^b
        S_REAL_OR_COMPLEX" ABar_DU[3][3];\n"
        "ABar_DU[0][0]=∎gammaBar_UU[0][0]⋅lhs_xx[gPosition]+gammaBar_UU[0][1]⋅lhs_xy[gPosition]+gammaBar_UU[0][2]⋅lhs_xz[gPosition]∎;\n"
        "ABar_DU[0][1]=∎gammaBar_UU[1][0]⋅lhs_xx[gPosition]+gammaBar_UU[1][1]⋅lhs_xy[gPosition]+gammaBar_UU[1][2]⋅lhs_xz[gPosition]∎;\n"
        "ABar_DU[0][2]=∎gammaBar_UU[2][0]⋅lhs_xx[gPosition]+gammaBar_UU[2][1]⋅lhs_xy[gPosition]+gammaBar_UU[2][2]⋅lhs_xz[gPosition]∎;\n"
        "ABar_DU[1][0]=∎gammaBar_UU[0][0]⋅lhs_xy[gPosition]+gammaBar_UU[0][1]⋅lhs_yy[gPosition]+gammaBar_UU[0][2]⋅lhs_yz[gPosition]∎;\n"
        "ABar_DU[1][1]=∎gammaBar_UU[1][0]⋅lhs_xy[gPosition]+gammaBar_UU[1][1]⋅lhs_yy[gPosition]+gammaBar_UU[1][2]⋅lhs_yz[gPosition]∎;\n"
        "ABar_DU[1][2]=∎gammaBar_UU[2][0]⋅lhs_xy[gPosition]+gammaBar_UU[2][1]⋅lhs_yy[gPosition]+gammaBar_UU[2][2]⋅lhs_yz[gPosition]∎;\n"
        "ABar_DU[2][0]=∎gammaBar_UU[0][0]⋅lhs_xz[gPosition]+gammaBar_UU[0][1]⋅lhs_yz[gPosition]+gammaBar_UU[0][2]⋅lhs_zz[gPosition]∎;\n"
        "ABar_DU[2][1]=∎gammaBar_UU[1][0]⋅lhs_xz[gPosition]+gammaBar_UU[1][1]⋅lhs_yz[gPosition]+gammaBar_UU[1][2]⋅lhs_zz[gPosition]∎;\n"
        "ABar_DU[2][2]=∎gammaBar_UU[2][0]⋅lhs_xz[gPosition]+gammaBar_UU[2][1]⋅lhs_yz[gPosition]+gammaBar_UU[2][2]⋅lhs_zz[gPosition]∎;\n"

        #if EQUATION==_12_EM
            //compute 2*alpha*e^(-8*B)
          S_REAL" f2alphaEM8B=2*alpha[gPosition]*exp(-8*B[gPosition]);\n"
        #endif

        #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
            //compute e^(-2*B)
          COMPUTE__eM2B
        #endif

          //compute scalar=gammaBar^ab*(d_ab alpha-4*d_a alpha*d_b B)-GammaBar^a*d_a alpha
        S_REAL_OR_COMPLEX" scalar=∎ gammaBar_UU[0][0]⋅(  d_DD__alpha[0][0]-4* d_D__alpha[0]⋅d_D__B[0])\n"
        "							             +gammaBar_UU[1][1]⋅(  d_DD__alpha[1][1]-4* d_D__alpha[1]⋅d_D__B[1])\n"
        "							             +gammaBar_UU[2][2]⋅(  d_DD__alpha[2][2]-4* d_D__alpha[2]⋅d_D__B[2])\n"
        "							             +gammaBar_UU[0][1]⋅(2*d_DD__alpha[0][1]-4*(d_D__alpha[0]⋅d_D__B[1]+d_D__alpha[1]⋅d_D__B[0]))\n"
        "							             +gammaBar_UU[0][2]⋅(2*d_DD__alpha[0][2]-4*(d_D__alpha[0]⋅d_D__B[2]+d_D__alpha[2]⋅d_D__B[0]))\n"
        "							             +gammaBar_UU[1][2]⋅(2*d_DD__alpha[1][2]-4*(d_D__alpha[1]⋅d_D__B[2]+d_D__alpha[2]⋅d_D__B[1]))\n"
        "							             -GammaBar_U[gPosition]"CX"⋅d_D__alpha[0]-GammaBar_U[gPosition]"CY"⋅d_D__alpha[1]-GammaBar_U[gPosition]"CZ"⋅d_D__alpha[2]∎;\n"

        #if EQUATION==_12_EM
            //compute scalar2=gammaBar_ab E^a E^b-gammaBar^ab*gammaBar^cd*F_ac*F_bd
          S_REAL" scalar2= E_D[0]*E_U[gPosition].x+E_D[1]*E_U[gPosition].y+E_D[2]*E_U[gPosition].z\n"
          " 							+F_UD[0][0]*F_UD[0][0]+F_UD[0][1]*F_UD[1][0]+F_UD[0][2]*F_UD[2][0]\n"
          "					 			+F_UD[1][0]*F_UD[0][1]+F_UD[1][1]*F_UD[1][1]+F_UD[1][2]*F_UD[2][1]\n"
          "					 			+F_UD[2][0]*F_UD[0][2]+F_UD[2][1]*F_UD[1][2]+F_UD[2][2]*F_UD[2][2];\n"
        #endif

        #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
            //compute scalar2=1./3*(gammaBar^ab*(d_a A_b-A_a*(4*d_b B+A_b))-GammaBar^a*A_a)
          S_REAL_OR_COMPLEX" scalar2=∎1./3*( gammaBar_UU[0][0]⋅(d_D__A_D[0][0]							 -   A_D[gPosition]"CX"⋅(4*d_D__B[0]+A_D[gPosition]"CX"))\n"
          "										              +gammaBar_UU[1][1]⋅(d_D__A_D[1][1]							 -   A_D[gPosition]"CY"⋅(4*d_D__B[1]+A_D[gPosition]"CY"))\n"
          "											            +gammaBar_UU[2][2]⋅(d_D__A_D[2][2]							 -   A_D[gPosition]"CZ"⋅(4*d_D__B[2]+A_D[gPosition]"CZ"))\n"
          "											            +gammaBar_UU[0][1]⋅(d_D__A_D[0][1]+d_D__A_D[1][0]-2*(A_D[gPosition]"CX"⋅(2*d_D__B[1]+A_D[gPosition]"CY")+2*A_D[gPosition]"CY"⋅d_D__B[0]))\n"
          "											            +gammaBar_UU[0][2]⋅(d_D__A_D[0][2]+d_D__A_D[2][0]-2*(A_D[gPosition]"CX"⋅(2*d_D__B[2]+A_D[gPosition]"CZ")+2*A_D[gPosition]"CZ"⋅d_D__B[0]))\n"
          "											            +gammaBar_UU[1][2]⋅(d_D__A_D[1][2]+d_D__A_D[2][1]-2*(A_D[gPosition]"CY"⋅(2*d_D__B[2]+A_D[gPosition]"CZ")+2*A_D[gPosition]"CZ"⋅d_D__B[1]))\n"
          "											            -GammaBar_U[gPosition]"CX"⋅A_D[gPosition]"CX"-GammaBar_U[gPosition]"CY"⋅A_D[gPosition]"CY"-GammaBar_U[gPosition]"CZ"⋅A_D[gPosition]"CZ")∎;\n"

            //compute factor1=2*alpha*e^(-4*B)
          S_REAL_OR_COMPLEX" factor1=∎2*alpha[gPosition]⋅eM4B∎;\n"

            //compute factor2=e^(-2*B)*phi
          S_REAL_OR_COMPLEX" factor2=∎eM2B⋅phi[gPosition]∎;\n"
        #endif

          //update ABar_ab
        "ABar_xx[gPosition]"UPDATE_D_xx"∎ eM4B⋅( alpha[gPosition]⋅R_DD[0][0]-d_DD__alpha[0][0]+4*d_D__alpha[0]⋅d_D__B[0]\n"
        "															          +GammaBar_UDD[0][0][0]⋅d_D__alpha[0]+GammaBar_UDD[1][0][0]⋅d_D__alpha[1]+GammaBar_UDD[2][0][0]⋅d_D__alpha[2]\n"
        "																	      +1./3*gammaBar_DD[0][0]⋅scalar)\n"
        "														     -1./3*gammaBar_DD[0][0]⋅alpha[gPosition]⋅R\n"
        "														     +alpha[gPosition]⋅( K[gPosition]⋅lhs_DD[0][0]\n"
        "														                        -2*(lhs_DD[0][0]⋅ABar_DU[0][0]+lhs_DD[0][1]⋅ABar_DU[0][1]+lhs_DD[0][2]⋅ABar_DU[0][2]))\n"
        "														     +beta_U[gPosition]"CX"⋅d_D__lhs_DD[0][0][0]+beta_U[gPosition]"CY"⋅d_D__lhs_DD[1][0][0]+beta_U[gPosition]"CZ"⋅d_D__lhs_DD[2][0][0]\n"
        "														     +2*(lhs_DD[0][0]⋅d_D__beta_U[0][0]+lhs_DD[0][1]⋅d_D__beta_U[0][1]+lhs_DD[0][2]⋅d_D__beta_U[0][2])\n"
        "														     -lhs_DD[0][0]⋅fDivbeta_U∎);\n"
        "ABar_yy[gPosition]"UPDATE_D_yy"∎ eM4B⋅( alpha[gPosition]⋅R_DD[1][1]-d_DD__alpha[1][1]+4*d_D__alpha[1]⋅d_D__B[1]\n"
        "															          +GammaBar_UDD[0][1][1]⋅d_D__alpha[0]+GammaBar_UDD[1][1][1]⋅d_D__alpha[1]+GammaBar_UDD[2][1][1]⋅d_D__alpha[2]\n"
        "																     	  +1./3*gammaBar_DD[1][1]⋅scalar)\n"
        "														     -1./3*gammaBar_DD[1][1]⋅alpha[gPosition]⋅R\n"
        "														     +alpha[gPosition]⋅( K[gPosition]⋅lhs_DD[1][1]\n"
        "														                        -2*(lhs_DD[1][0]⋅ABar_DU[1][0]+lhs_DD[1][1]⋅ABar_DU[1][1]+lhs_DD[1][2]⋅ABar_DU[1][2]))\n"
        "														     +beta_U[gPosition]"CX"⋅d_D__lhs_DD[0][1][1]+beta_U[gPosition]"CY"⋅d_D__lhs_DD[1][1][1]+beta_U[gPosition]"CZ"⋅d_D__lhs_DD[2][1][1]\n"
        "														     +2*(lhs_DD[1][0]⋅d_D__beta_U[1][0]+lhs_DD[1][1]⋅d_D__beta_U[1][1]+lhs_DD[1][2]⋅d_D__beta_U[1][2])\n"
        "														     -lhs_DD[1][1]⋅fDivbeta_U∎);\n"
        "ABar_zz[gPosition]"UPDATE_D_zz"∎ eM4B⋅( alpha[gPosition]⋅R_DD[2][2]-d_DD__alpha[2][2]+4*d_D__alpha[2]⋅d_D__B[2]\n"
        "															          +GammaBar_UDD[0][2][2]⋅d_D__alpha[0]+GammaBar_UDD[1][2][2]⋅d_D__alpha[1]+GammaBar_UDD[2][2][2]⋅d_D__alpha[2]\n"
        "																	      +1./3*gammaBar_DD[2][2]⋅scalar)\n"
        "														     -1./3*gammaBar_DD[2][2]⋅alpha[gPosition]⋅R\n"
        "														     +alpha[gPosition]⋅( K[gPosition]⋅lhs_DD[2][2]\n"
        "														                        -2*(lhs_DD[2][0]⋅ABar_DU[2][0]+lhs_DD[2][1]⋅ABar_DU[2][1]+lhs_DD[2][2]⋅ABar_DU[2][2]))\n"
        "														     +beta_U[gPosition]"CX"⋅d_D__lhs_DD[0][2][2]+beta_U[gPosition]"CY"⋅d_D__lhs_DD[1][2][2]+beta_U[gPosition]"CZ"⋅d_D__lhs_DD[2][2][2]\n"
        "														     +2*(lhs_DD[2][0]⋅d_D__beta_U[2][0]+lhs_DD[2][1]⋅d_D__beta_U[2][1]+lhs_DD[2][2]⋅d_D__beta_U[2][2])\n"
        "														     -lhs_DD[2][2]⋅fDivbeta_U∎);\n"
        "ABar_xy[gPosition]"UPDATE_D_xy"∎ eM4B⋅( alpha[gPosition]⋅R_DD[0][1]-d_DD__alpha[0][1]+2*(d_D__alpha[0]⋅d_D__B[1]+d_D__alpha[1]⋅d_D__B[0])\n"
        "															          +GammaBar_UDD[0][0][1]⋅d_D__alpha[0]+GammaBar_UDD[1][0][1]⋅d_D__alpha[1]+GammaBar_UDD[2][0][1]⋅d_D__alpha[2]\n"
        "																	      +1./3*gammaBar_DD[0][1]⋅scalar)\n"
        "														     -1./3*gammaBar_DD[0][1]⋅alpha[gPosition]⋅R\n"
        "														     +alpha[gPosition]⋅( K[gPosition]⋅lhs_DD[0][1]\n"
        "														                        -2*(lhs_DD[0][0]⋅ABar_DU[1][0]+lhs_DD[0][1]⋅ABar_DU[1][1]+lhs_DD[0][2]⋅ABar_DU[1][2]))\n"
        "														     +beta_U[gPosition]"CX"⋅d_D__lhs_DD[0][0][1]+beta_U[gPosition]"CY"⋅d_D__lhs_DD[1][0][1]+beta_U[gPosition]"CZ"⋅d_D__lhs_DD[2][0][1]\n"
        "														     +lhs_DD[0][0]⋅d_D__beta_U[1][0]+lhs_DD[0][1]⋅d_D__beta_U[1][1]+lhs_DD[0][2]⋅d_D__beta_U[1][2]\n"
        "														     +lhs_DD[1][0]⋅d_D__beta_U[0][0]+lhs_DD[1][1]⋅d_D__beta_U[0][1]+lhs_DD[1][2]⋅d_D__beta_U[0][2]\n"
        "														     -lhs_DD[0][1]⋅fDivbeta_U∎);\n"
        "ABar_xz[gPosition]"UPDATE_D_xz"∎ eM4B⋅( alpha[gPosition]⋅R_DD[0][2]-d_DD__alpha[0][2]+2*(d_D__alpha[0]⋅d_D__B[2]+d_D__alpha[2]⋅d_D__B[0])\n"
        "															          +GammaBar_UDD[0][0][2]⋅d_D__alpha[0]+GammaBar_UDD[1][0][2]⋅d_D__alpha[1]+GammaBar_UDD[2][0][2]⋅d_D__alpha[2]\n"
        "																	      +1./3*gammaBar_DD[0][2]⋅scalar)\n"
        "														     -1./3*gammaBar_DD[0][2]⋅alpha[gPosition]⋅R\n"
        "														     +alpha[gPosition]⋅( K[gPosition]⋅lhs_DD[0][2]\n"
        "														                        -2*(lhs_DD[0][0]⋅ABar_DU[2][0]+lhs_DD[0][1]⋅ABar_DU[2][1]+lhs_DD[0][2]⋅ABar_DU[2][2]))\n"
        "														     +beta_U[gPosition]"CX"⋅d_D__lhs_DD[0][0][2]+beta_U[gPosition]"CY"⋅d_D__lhs_DD[1][0][2]+beta_U[gPosition]"CZ"⋅d_D__lhs_DD[2][0][2]\n"
        "														     +lhs_DD[0][0]⋅d_D__beta_U[2][0]+lhs_DD[0][1]⋅d_D__beta_U[2][1]+lhs_DD[0][2]⋅d_D__beta_U[2][2]\n"
        "														     +lhs_DD[2][0]⋅d_D__beta_U[0][0]+lhs_DD[2][1]⋅d_D__beta_U[0][1]+lhs_DD[2][2]⋅d_D__beta_U[0][2]\n"
        "														     -lhs_DD[0][2]⋅fDivbeta_U∎);\n"
        "ABar_yz[gPosition]"UPDATE_D_yz"∎ eM4B⋅( alpha[gPosition]⋅R_DD[1][2]-d_DD__alpha[1][2]+2*(d_D__alpha[1]⋅d_D__B[2]+d_D__alpha[2]⋅d_D__B[1])\n"
        "															          +GammaBar_UDD[0][1][2]⋅d_D__alpha[0]+GammaBar_UDD[1][1][2]⋅d_D__alpha[1]+GammaBar_UDD[2][1][2]⋅d_D__alpha[2]\n"
        "																	      +1./3*gammaBar_DD[1][2]⋅scalar)\n"
        "														     -1./3*gammaBar_DD[1][2]⋅alpha[gPosition]⋅R\n"
        "														     +alpha[gPosition]⋅( K[gPosition]⋅lhs_DD[1][2]\n"
        "														                        -2*(lhs_DD[1][0]⋅ABar_DU[2][0]+lhs_DD[1][1]⋅ABar_DU[2][1]+lhs_DD[1][2]⋅ABar_DU[2][2]))\n"
        "														     +beta_U[gPosition]"CX"⋅d_D__lhs_DD[0][1][2]+beta_U[gPosition]"CY"⋅d_D__lhs_DD[1][1][2]+beta_U[gPosition]"CZ"⋅d_D__lhs_DD[2][1][2]\n"
        "														     +lhs_DD[1][0]⋅d_D__beta_U[2][0]+lhs_DD[1][1]⋅d_D__beta_U[2][1]+lhs_DD[1][2]⋅d_D__beta_U[2][2]\n"
        "														     +lhs_DD[2][0]⋅d_D__beta_U[1][0]+lhs_DD[2][1]⋅d_D__beta_U[1][1]+lhs_DD[2][2]⋅d_D__beta_U[1][2]\n"
        "														     -lhs_DD[1][2]⋅fDivbeta_U∎);\n"
        #if EQUATION==_12_EM
          "ABar_xx[gPosition]"C_UPDATE"f2alphaEM8B*( E_D[0]*E_D[0]-1./3*gammaBar_DD[0][0]*scalar2\n"
          "																																+F_UD[1][0]*F_DD[0][1]+F_UD[2][0]*F_DD[0][2]);\n"
          "ABar_yy[gPosition]"C_UPDATE"f2alphaEM8B*( E_D[1]*E_D[1]-1./3*gammaBar_DD[1][1]*scalar2\n"
          "																					+F_UD[0][1]*F_DD[1][0]											+F_UD[2][1]*F_DD[1][2]);\n"
          "ABar_zz[gPosition]"C_UPDATE"f2alphaEM8B*( E_D[2]*E_D[2]-1./3*gammaBar_DD[2][2]*scalar2\n"
          "																					+F_UD[0][2]*F_DD[2][0]+F_UD[1][2]*F_DD[2][1]											);\n"
          "ABar_xy[gPosition]"C_UPDATE"f2alphaEM8B*( E_D[0]*E_D[1]-1./3*gammaBar_DD[0][1]*scalar2\n"
          "																					+F_UD[0][0]*F_DD[1][0]											+F_UD[2][0]*F_DD[1][2]);\n"
          "ABar_xz[gPosition]"C_UPDATE"f2alphaEM8B*( E_D[0]*E_D[2]-1./3*gammaBar_DD[0][2]*scalar2\n"
          "																					+F_UD[0][0]*F_DD[2][0]+F_UD[1][0]*F_DD[2][1]											);\n"
          "ABar_yz[gPosition]"C_UPDATE"f2alphaEM8B*( E_D[1]*E_D[2]-1./3*gammaBar_DD[1][2]*scalar2\n"
          "																					+F_UD[0][1]*F_DD[2][0]+F_UD[1][1]*F_DD[2][1]											);\n"
        #elif EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
          "ABar_xx[gPosition]"C_UPDATE"∎factor1⋅( A_D[gPosition]"CX"⋅A_D[gPosition]"CX"-.5*(d_D__A_D[0][0]+d_D__A_D[0][0])+factor2⋅lhs_DD[0][0]\n"
          "																			 +gammaBar_DD[0][0]⋅scalar2\n"
          "		  																 +GammaBar_UDD[0][0][0]⋅A_D[gPosition]"CX"+GammaBar_UDD[1][0][0]⋅A_D[gPosition]"CY"+GammaBar_UDD[2][0][0]⋅A_D[gPosition]"CZ"\n"
          "																			 +2*(A_D[gPosition]"CX"⋅d_D__B[0]+A_D[gPosition]"CX"⋅d_D__B[0]))∎;\n"
          "ABar_yy[gPosition]"C_UPDATE"∎factor1⋅( A_D[gPosition]"CY"⋅A_D[gPosition]"CY"-.5*(d_D__A_D[1][1]+d_D__A_D[1][1])+factor2⋅lhs_DD[1][1]\n"
          "																			 +gammaBar_DD[1][1]⋅scalar2\n"
          "		  																 +GammaBar_UDD[0][1][1]⋅A_D[gPosition]"CX"+GammaBar_UDD[1][1][1]⋅A_D[gPosition]"CY"+GammaBar_UDD[2][1][1]⋅A_D[gPosition]"CZ"\n"
          "																			 +2*(A_D[gPosition]"CY"⋅d_D__B[1]+A_D[gPosition]"CY"⋅d_D__B[1]))∎;\n"
          "ABar_zz[gPosition]"C_UPDATE"∎factor1⋅( A_D[gPosition]"CZ"⋅A_D[gPosition]"CZ"-.5*(d_D__A_D[2][2]+d_D__A_D[2][2])+factor2⋅lhs_DD[2][2]\n"
          "																			 +gammaBar_DD[2][2]⋅scalar2\n"
          "		  																 +GammaBar_UDD[0][2][2]⋅A_D[gPosition]"CX"+GammaBar_UDD[1][2][2]⋅A_D[gPosition]"CY"+GammaBar_UDD[2][2][2]⋅A_D[gPosition]"CZ"\n"
          "																			 +2*(A_D[gPosition]"CZ"⋅d_D__B[2]+A_D[gPosition]"CZ"⋅d_D__B[2]))∎;\n"
          "ABar_xy[gPosition]"C_UPDATE"∎factor1⋅( A_D[gPosition]"CX"⋅A_D[gPosition]"CY"-.5*(d_D__A_D[0][1]+d_D__A_D[1][0])+factor2⋅lhs_DD[0][1]\n"
          "																			 +gammaBar_DD[0][1]⋅scalar2\n"
          "		  																 +GammaBar_UDD[0][0][1]⋅A_D[gPosition]"CX"+GammaBar_UDD[1][0][1]⋅A_D[gPosition]"CY"+GammaBar_UDD[2][0][1]⋅A_D[gPosition]"CZ"\n"
          "																			 +2*(A_D[gPosition]"CX"⋅d_D__B[1]+A_D[gPosition]"CY"⋅d_D__B[0]))∎;\n"
          "ABar_xz[gPosition]"C_UPDATE"∎factor1⋅( A_D[gPosition]"CX"⋅A_D[gPosition]"CZ"-.5*(d_D__A_D[0][2]+d_D__A_D[2][0])+factor2⋅lhs_DD[0][2]\n"
          "																			 +gammaBar_DD[0][2]⋅scalar2\n"
          "		  																 +GammaBar_UDD[0][0][2]⋅A_D[gPosition]"CX"+GammaBar_UDD[1][0][2]⋅A_D[gPosition]"CY"+GammaBar_UDD[2][0][2]⋅A_D[gPosition]"CZ"\n"
          "																			 +2*(A_D[gPosition]"CX"⋅d_D__B[2]+A_D[gPosition]"CZ"⋅d_D__B[0]))∎;\n"
          "ABar_yz[gPosition]"C_UPDATE"∎factor1⋅( A_D[gPosition]"CY"⋅A_D[gPosition]"CZ"-.5*(d_D__A_D[1][2]+d_D__A_D[2][1])+factor2⋅lhs_DD[1][2]\n"
          "																			 +gammaBar_DD[1][2]⋅scalar2\n"
          "		  																 +GammaBar_UDD[0][1][2]⋅A_D[gPosition]"CX"+GammaBar_UDD[1][1][2]⋅A_D[gPosition]"CY"+GammaBar_UDD[2][1][2]⋅A_D[gPosition]"CZ"\n"
          "																			 +2*(A_D[gPosition]"CY"⋅d_D__B[2]+A_D[gPosition]"CZ"⋅d_D__B[1]))∎;\n"
        #endif
      OPEN_CL_END_R_DD_3D("ABar",0,0,0,0,0,0),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*compute GammaBar^a via (see @D85 and @D87; implemented for real and complex case)
            GammaBar^a=gammaBar^ab*gammaBar^cd*GammaBar_bcd*/
      "__kernel void compute__GammaBar_U(__global "S_RC_VECTOR" *GammaBar_U,\n"
      "												  	 			 __global "S_REAL_OR_COMPLEX"   *gammaBar_xx,__global "S_REAL_OR_COMPLEX" *gammaBar_xy,__global "S_REAL_OR_COMPLEX" *gammaBar_xz,\n"
      "													                          					           			 __global "S_REAL_OR_COMPLEX" *gammaBar_yy,__global "S_REAL_OR_COMPLEX" *gammaBar_yz,\n"
      "								                                                                   								                       __global "S_REAL_OR_COMPLEX" *gammaBar_zz,\n"
      "																	 const "S_VECTOR" i2DA)\n"
      OPEN_CL_BEGIN_S1_3D
          //compute gammaBar^ab
        COMPUTE__gammaBar_UU

          //compute GammaBar^ab_c
        COMPUTE__GammaBar_UUD

          //compute GammaBar^a
        "GammaBar_U[gPosition]"CX"=GammaBar_UUD[0][0][0]+GammaBar_UUD[0][1][1]+GammaBar_UUD[0][2][2];\n"
        "GammaBar_U[gPosition]"CY"=GammaBar_UUD[1][0][0]+GammaBar_UUD[1][1][1]+GammaBar_UUD[1][2][2];\n"
        "GammaBar_U[gPosition]"CZ"=GammaBar_UUD[2][0][0]+GammaBar_UUD[2][1][1]+GammaBar_UUD[2][2][2];\n"
      OPEN_CL_END,

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update GammaBar^a via (see @D86 and @D89; implemented for real and complex case)
            GammaBar^a+=dT*(-2*ABar^ab*d_b alpha+...)*/
      "__kernel void update__GammaBar_U(__global   "S_RC_VECTOR"       *GammaBar_U,\n"
      "													 			  __global   "S_REAL_OR_COMPLEX" *lhs_X      ,__global "S_REAL_OR_COMPLEX" *lhs_Y      ,__global "S_REAL_OR_COMPLEX" *lhs_Z,\n"
      "                                 __global   "S_RC_VECTOR"       *d_t__GammaBar_U,\n"
                                        #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      "												 	      		__global "S_REAL_OR_COMPLEX" *phi,\n"
                                        #endif
                                        #if EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      "												 	      		__global "S_RC_VECTOR"       *A_D,\n"
      "												 	      		__global "S_RC_VECTOR"       *E_U,\n"
                                        #endif
      "                                 __global   "S_REAL_OR_COMPLEX" *alpha,\n"
      "                                 __global   "S_RC_VECTOR"       *beta_U,\n"
      "                                 __global   "S_REAL_OR_COMPLEX" *B,\n"
      "												          __global   "S_REAL_OR_COMPLEX" *gammaBar_xx,__global "S_REAL_OR_COMPLEX" *gammaBar_xy,__global "S_REAL_OR_COMPLEX" *gammaBar_xz,\n"
      "													                                                    __global "S_REAL_OR_COMPLEX" *gammaBar_yy,__global "S_REAL_OR_COMPLEX" *gammaBar_yz,\n"
      "												                                                                                                __global "S_REAL_OR_COMPLEX" *gammaBar_zz,\n"
      "                                 __global   "S_REAL_OR_COMPLEX" *K,\n"
      "												          __global   "S_REAL_OR_COMPLEX" *ABar_xx    ,__global "S_REAL_OR_COMPLEX" *ABar_xy    ,__global "S_REAL_OR_COMPLEX" *ABar_xz,\n"
      "													                                                    __global "S_REAL_OR_COMPLEX" *ABar_yy    ,__global "S_REAL_OR_COMPLEX" *ABar_yz,\n"
      "												                                                                                                __global "S_REAL_OR_COMPLEX" *ABar_zz,\n"
      "											            const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA2,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RD12_3D
          //compute d_a lhs^b
        COMPUTE__d_D__lhs_U

        #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
            //compute d_a phi
          COMPUTE__d_D__phi
        #endif

        #if EQUATION==_12_EM
            //compute d_a A_b
          COMPUTE__d_D__A_D
        #endif

          //compute d_a alpha
        COMPUTE__d_D__alpha

          //compute d_a beta^b
        COMPUTE__d_D__beta_U

          //compute d_a B
        COMPUTE__d_D__B

          //compute d_a K
        COMPUTE__d_D__K

          //compute d_ab beta^c
        COMPUTE__d_DD__beta_U

          //compute gammaBar^ab
        COMPUTE__gammaBar_UU

        #if EQUATION==_12_EM
            //compute F^a_b
          COMPUTE__F_UD
        #endif

          //compute GammaBar^a_bc
        COMPUTE__GammaBar_UDD

          //compute ABar^ab
        COMPUTE__ABar_UU

          //compute grad_a beta^a
        S_REAL_OR_COMPLEX" divbeta=d_D__beta_U[0][0]+d_D__beta_U[1][1]+d_D__beta_U[2][2];\n"

        #if EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012        
            //compute e^(-6*B)
          COMPUTE__eM6B
        #endif

        #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
            //compute 2*alpha*e^(-2*B)
          COMPUTE__eM2B
          S_REAL_OR_COMPLEX" f2alphaEM2B=∎2*alpha[gPosition]⋅eM2B∎;\n"
        #endif

          //compute d_t GammaBar^a
        "d_t__GammaBar_U[gPosition]"CX"=∎-2*(ABar_UU[0][0]⋅d_D__alpha[0]+ABar_UU[0][1]⋅d_D__alpha[1]+ABar_UU[0][2]⋅d_D__alpha[2])\n"
        "											 				   +2*alpha[gPosition]⋅(       GammaBar_UDD[0][0][0]⋅ABar_UU[0][0]+GammaBar_UDD[0][1][1]⋅ABar_UU[1][1]+GammaBar_UDD[0][2][2]⋅ABar_UU[2][2]\n"
        "																   									  +2   *(GammaBar_UDD[0][0][1]⋅ABar_UU[0][1]+GammaBar_UDD[0][0][2]⋅ABar_UU[0][2]+GammaBar_UDD[0][1][2]⋅ABar_UU[1][2])\n"
        "																	  								  -2./3*(gammaBar_UU[0][0]⋅d_D__K[0]+gammaBar_UU[0][1]⋅d_D__K[1]+gammaBar_UU[0][2]⋅d_D__K[2])\n"
        "																		  							  +6   *(ABar_UU    [0][0]⋅d_D__B[0]+ABar_UU    [0][1]⋅d_D__B[1]+ABar_UU    [0][2]⋅d_D__B[2]))\n"
        "											 				   +beta_U[gPosition]"CX"⋅d_D__lhs_U [0][0]+beta_U[gPosition]"CY"⋅d_D__lhs_U [1][0]+beta_U[gPosition]"CZ"⋅d_D__lhs_U [2][0]\n"
        "											 				   -lhs_X[gPosition]     ⋅d_D__beta_U[0][0]-lhs_Y[gPosition]     ⋅d_D__beta_U[1][0]-lhs_Z[gPosition]     ⋅d_D__beta_U[2][0]\n"
        "											 				   +2./3*lhs_X[gPosition]⋅divbeta\n"
        "											 				   +1./3*( gammaBar_UU[0][0]⋅(d_DD__beta_U[0][0][0]+d_DD__beta_U[0][1][1]+d_DD__beta_U[0][2][2])\n"
        "																  		  +gammaBar_UU[0][1]⋅(d_DD__beta_U[1][0][0]+d_DD__beta_U[1][1][1]+d_DD__beta_U[1][2][2])\n"
        "																	  	  +gammaBar_UU[0][2]⋅(d_DD__beta_U[2][0][0]+d_DD__beta_U[2][1][1]+d_DD__beta_U[2][2][2]))\n"
        "											 				   +   gammaBar_UU[0][0]⋅d_DD__beta_U[0][0][0]+gammaBar_UU[1][1]⋅d_DD__beta_U[1][1][0]+gammaBar_UU[2][2]⋅d_DD__beta_U[2][2][0]\n"
        "											 				   +2*(gammaBar_UU[0][1]⋅d_DD__beta_U[0][1][0]+gammaBar_UU[0][2]⋅d_DD__beta_U[0][2][0]+gammaBar_UU[1][2]⋅d_DD__beta_U[1][2][0])∎;\n"
        "d_t__GammaBar_U[gPosition]"CY"=∎-2*(ABar_UU[1][0]⋅d_D__alpha[0]+ABar_UU[1][1]⋅d_D__alpha[1]+ABar_UU[1][2]⋅d_D__alpha[2])\n"
        "											 				   +2*alpha[gPosition]⋅(       GammaBar_UDD[1][0][0]⋅ABar_UU[0][0]+GammaBar_UDD[1][1][1]⋅ABar_UU[1][1]+GammaBar_UDD[1][2][2]⋅ABar_UU[2][2]\n"
        "																  									  +2   *(GammaBar_UDD[1][0][1]⋅ABar_UU[0][1]+GammaBar_UDD[1][0][2]⋅ABar_UU[0][2]+GammaBar_UDD[1][1][2]⋅ABar_UU[1][2])\n"
        "																	  								  -2./3*(gammaBar_UU[1][0]⋅d_D__K[0]+gammaBar_UU[1][1]⋅d_D__K[1]+gammaBar_UU[1][2]⋅d_D__K[2])\n"
        "																		  							  +6   *(ABar_UU    [1][0]⋅d_D__B[0]+ABar_UU    [1][1]⋅d_D__B[1]+ABar_UU    [1][2]⋅d_D__B[2]))\n"
        "											 				   +beta_U[gPosition]"CX"⋅d_D__lhs_U [0][1]+beta_U[gPosition]"CY"⋅d_D__lhs_U [1][1]+beta_U[gPosition]"CZ"⋅d_D__lhs_U [2][1]\n"
        "											 			  	 -lhs_X[gPosition]     ⋅d_D__beta_U[0][1]-lhs_Y[gPosition]     ⋅d_D__beta_U[1][1]-lhs_Z[gPosition]     ⋅d_D__beta_U[2][1]\n"
        "											 		  		 +2./3*lhs_Y[gPosition]⋅divbeta\n"
        "											 		  		 +1./3*( gammaBar_UU[1][0]⋅(d_DD__beta_U[0][0][0]+d_DD__beta_U[0][1][1]+d_DD__beta_U[0][2][2])\n"
        "														  				  +gammaBar_UU[1][1]⋅(d_DD__beta_U[1][0][0]+d_DD__beta_U[1][1][1]+d_DD__beta_U[1][2][2])\n"
        "															  			  +gammaBar_UU[1][2]⋅(d_DD__beta_U[2][0][0]+d_DD__beta_U[2][1][1]+d_DD__beta_U[2][2][2]))\n"
        "											 			  	 +   gammaBar_UU[0][0]⋅d_DD__beta_U[0][0][1]+gammaBar_UU[1][1]⋅d_DD__beta_U[1][1][1]+gammaBar_UU[2][2]⋅d_DD__beta_U[2][2][1]\n"
        "											 			  	 +2*(gammaBar_UU[0][1]⋅d_DD__beta_U[0][1][1]+gammaBar_UU[0][2]⋅d_DD__beta_U[0][2][1]+gammaBar_UU[1][2]⋅d_DD__beta_U[1][2][1])∎;\n"
        "d_t__GammaBar_U[gPosition]"CZ"=∎-2*(ABar_UU[2][0]⋅d_D__alpha[0]+ABar_UU[2][1]⋅d_D__alpha[1]+ABar_UU[2][2]⋅d_D__alpha[2])\n"
        "											 				   +2*alpha[gPosition]⋅(       GammaBar_UDD[2][0][0]⋅ABar_UU[0][0]+GammaBar_UDD[2][1][1]⋅ABar_UU[1][1]+GammaBar_UDD[2][2][2]⋅ABar_UU[2][2]\n"
        "																  									  +2   *(GammaBar_UDD[2][0][1]⋅ABar_UU[0][1]+GammaBar_UDD[2][0][2]⋅ABar_UU[0][2]+GammaBar_UDD[2][1][2]⋅ABar_UU[1][2])\n"
        "																	  								  -2./3*(gammaBar_UU[2][0]⋅d_D__K[0]+gammaBar_UU[2][1]⋅d_D__K[1]+gammaBar_UU[2][2]⋅d_D__K[2])\n"
        "																		  							  +6   *(ABar_UU    [2][0]⋅d_D__B[0]+ABar_UU    [2][1]⋅d_D__B[1]+ABar_UU    [2][2]⋅d_D__B[2]))\n"
        "											 	  			 +beta_U[gPosition]"CX"⋅d_D__lhs_U [0][2]+beta_U[gPosition]"CY"⋅d_D__lhs_U [1][2]+beta_U[gPosition]"CZ"⋅d_D__lhs_U [2][2]\n"
        "											 		  		 -lhs_X[gPosition]     ⋅d_D__beta_U[0][2]-lhs_Y[gPosition]     ⋅d_D__beta_U[1][2]-lhs_Z[gPosition]     ⋅d_D__beta_U[2][2]\n"
        "											 			  	 +2./3*lhs_Z[gPosition]⋅divbeta\n"
        "											 				   +1./3*( gammaBar_UU[2][0]⋅(d_DD__beta_U[0][0][0]+d_DD__beta_U[0][1][1]+d_DD__beta_U[0][2][2])\n"
        "																  		  +gammaBar_UU[2][1]⋅(d_DD__beta_U[1][0][0]+d_DD__beta_U[1][1][1]+d_DD__beta_U[1][2][2])\n"
        "																	  	  +gammaBar_UU[2][2]⋅(d_DD__beta_U[2][0][0]+d_DD__beta_U[2][1][1]+d_DD__beta_U[2][2][2]))\n"
        "											 			  	 +   gammaBar_UU[0][0]⋅d_DD__beta_U[0][0][2]+gammaBar_UU[1][1]⋅d_DD__beta_U[1][1][2]+gammaBar_UU[2][2]⋅d_DD__beta_U[2][2][2]\n"
        "											 		  		 +2*(gammaBar_UU[0][1]⋅d_DD__beta_U[0][1][2]+gammaBar_UU[0][2]⋅d_DD__beta_U[0][2][2]+gammaBar_UU[1][2]⋅d_DD__beta_U[1][2][2])∎;\n"
        #if EQUATION==_12_EM
          "d_t__GammaBar_U[gPosition].x+=-4*alpha[gPosition]*eM6B*(F_UD[0][0]*E_U[gPosition].x+F_UD[0][1]*E_U[gPosition].y+F_UD[0][2]*E_U[gPosition].z);\n"
          "d_t__GammaBar_U[gPosition].y+=-4*alpha[gPosition]*eM6B*(F_UD[1][0]*E_U[gPosition].x+F_UD[1][1]*E_U[gPosition].y+F_UD[1][2]*E_U[gPosition].z);\n"
          "d_t__GammaBar_U[gPosition].z+=-4*alpha[gPosition]*eM6B*(F_UD[2][0]*E_U[gPosition].x+F_UD[2][1]*E_U[gPosition].y+F_UD[2][2]*E_U[gPosition].z);\n"
        #elif EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
          "d_t__GammaBar_U[gPosition]"CX"+=∎ 4*alpha[gPosition]⋅( eM6B⋅( gammaBar_UU[0][0]⋅(phi[gPosition]⋅(A_D[gPosition]"CX"+6*d_D__B[0])-d_D__phi[0])\n"
          "																	   								  			  +gammaBar_UU[0][1]⋅(phi[gPosition]⋅(A_D[gPosition]"CY"+6*d_D__B[1])-d_D__phi[1])\n"
          "																									  			    +gammaBar_UU[0][2]⋅(phi[gPosition]⋅(A_D[gPosition]"CZ"+6*d_D__B[2])-d_D__phi[2]))\n"
          "																						 				   +(ABar_UU[0][0]+K[gPosition]/3⋅gammaBar_UU[0][0])⋅A_D[gPosition]"CX"\n"
          "																						 				   +(ABar_UU[0][1]+K[gPosition]/3⋅gammaBar_UU[0][1])⋅A_D[gPosition]"CY"\n"
          "																						 				   +(ABar_UU[0][2]+K[gPosition]/3⋅gammaBar_UU[0][2])⋅A_D[gPosition]"CZ")\n"
          "  														    -f2alphaEM2B⋅E_U[gPosition]"CX"∎;\n"
          "d_t__GammaBar_U[gPosition]"CY"+=∎ 4*alpha[gPosition]⋅( eM6B⋅( gammaBar_UU[1][0]⋅(phi[gPosition]⋅(A_D[gPosition]"CX"+6*d_D__B[0])-d_D__phi[0])\n"
          "																									  			    +gammaBar_UU[1][1]⋅(phi[gPosition]⋅(A_D[gPosition]"CY"+6*d_D__B[1])-d_D__phi[1])\n"
          "																									  			    +gammaBar_UU[1][2]⋅(phi[gPosition]⋅(A_D[gPosition]"CZ"+6*d_D__B[2])-d_D__phi[2]))\n"
          "																						 			   	 +(ABar_UU[1][0]+K[gPosition]/3⋅gammaBar_UU[1][0])⋅A_D[gPosition]"CX"\n"
          "																						 				   +(ABar_UU[1][1]+K[gPosition]/3⋅gammaBar_UU[1][1])⋅A_D[gPosition]"CY"\n"
          "																						 				   +(ABar_UU[1][2]+K[gPosition]/3⋅gammaBar_UU[1][2])⋅A_D[gPosition]"CZ")\n"
          "  														    -f2alphaEM2B⋅E_U[gPosition]"CY"∎;\n"
          "d_t__GammaBar_U[gPosition]"CZ"+=∎ 4*alpha[gPosition]⋅( eM6B⋅( gammaBar_UU[2][0]⋅(phi[gPosition]⋅(A_D[gPosition]"CX"+6*d_D__B[0])-d_D__phi[0])\n"
          "																									  			    +gammaBar_UU[2][1]⋅(phi[gPosition]⋅(A_D[gPosition]"CY"+6*d_D__B[1])-d_D__phi[1])\n"
          "																									  			    +gammaBar_UU[2][2]⋅(phi[gPosition]⋅(A_D[gPosition]"CZ"+6*d_D__B[2])-d_D__phi[2]))\n"
          "																						 				   +(ABar_UU[2][0]+K[gPosition]/3⋅gammaBar_UU[2][0])⋅A_D[gPosition]"CX"\n"
          "																						 				   +(ABar_UU[2][1]+K[gPosition]/3⋅gammaBar_UU[2][1])⋅A_D[gPosition]"CY"\n"
          "																						 				   +(ABar_UU[2][2]+K[gPosition]/3⋅gammaBar_UU[2][2])⋅A_D[gPosition]"CZ")\n"
          "  														    -f2alphaEM2B⋅E_U[gPosition]"CZ"∎;\n"
        #endif

          //update GammaBar^a
        "GammaBar_U[gPosition]"CX UPDATE_D_X"d_t__GammaBar_U[gPosition]"CX");\n"
        "GammaBar_U[gPosition]"CY UPDATE_D_Y"d_t__GammaBar_U[gPosition]"CY");\n"
        "GammaBar_U[gPosition]"CZ UPDATE_D_Z"d_t__GammaBar_U[gPosition]"CZ");\n"
      OPEN_CL_END_R_U_3D("GammaBar_U","0","0","0"),

    #endif //##########################################################################################################################################################################################
    #if EQUATION==_3

        /*update phi via (see (@F19.1))
            phi^A+=-dT*grad_a B^A_a*/
        "__kernel void update__phi_U(__global   "S_VECTOR" *phi_U,\n"
                                     #if RADIATION_BOUNDARY || DISSIPATION==1
        "													 	   __global "S_REAL"   *lhs_X,__global "S_REAL"   *lhs_Y,__global "S_REAL"   *lhs_Z,\n"
                                     #endif
        " 													 __global   "S_VECTOR" *B1_D ,__global "S_VECTOR" *B2_D ,__global "S_VECTOR" *B3_D,\n"
        "													   const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RD1_3D
          "phi_U[gPosition].x"UPDATE_D_X"-"d_x("B1_D",".x")"-"d_y("B1_D",".y")"-"d_z("B1_D",".z")");\n"
          "phi_U[gPosition].y"UPDATE_D_Y"-"d_x("B2_D",".x")"-"d_y("B2_D",".y")"-"d_z("B2_D",".z")");\n"
          "phi_U[gPosition].z"UPDATE_D_Z"-"d_x("B3_D",".x")"-"d_y("B3_D",".y")"-"d_z("B3_D",".z")");\n"
      OPEN_CL_END_R_U_3D("phi_U","0","0","0"),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update B^A_a via (see (@F19.1))
            B^A_a+=-dT*(E^Aa+grad_a phi^A+epsilon^ABC*B^B_a*phi^C)*/
        "__kernel void update__B1_D(__global   "S_VECTOR" *B1_D,\n"
                                    #if RADIATION_BOUNDARY || DISSIPATION==1
        "													 	  __global "S_REAL"   *lhs_x,__global "S_REAL"  *lhs_y,__global "S_REAL"  *lhs_z,\n"
                                    #endif
        "														__global   "S_VECTOR" *phi_U,\n"
        "   												                             __global "S_VECTOR" *B2_D ,__global "S_VECTOR" *B3_D,\n"
        "   												__global   "S_VECTOR" *E1_U,\n"
        "													  const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RD1_3D
          "B1_D[gPosition].x"UPDATE_D_x"-E1_U[gPosition].x-"d_x("phi_U",".x")"-B2_D[gPosition].x*phi_U[gPosition].z+B3_D[gPosition].x*phi_U[gPosition].y);\n"
          "B1_D[gPosition].y"UPDATE_D_y"-E1_U[gPosition].y-"d_y("phi_U",".x")"-B2_D[gPosition].y*phi_U[gPosition].z+B3_D[gPosition].y*phi_U[gPosition].y);\n"
          "B1_D[gPosition].z"UPDATE_D_z"-E1_U[gPosition].z-"d_z("phi_U",".x")"-B2_D[gPosition].z*phi_U[gPosition].z+B3_D[gPosition].z*phi_U[gPosition].y);\n"
      OPEN_CL_END_R_D_3D("B1_D","0","0","0"),
        "__kernel void update__B2_D(__global   "S_VECTOR" *B2_D,\n"
                                    #if RADIATION_BOUNDARY || DISSIPATION==1
        "													 	  __global "S_REAL"   *lhs_x,__global "S_REAL"  *lhs_y,__global "S_REAL"  *lhs_z,\n"
                                    #endif
        "														__global   "S_VECTOR" *phi_U,\n"
        "   												__global   "S_VECTOR" *B1_D                           ,__global "S_VECTOR" *B3_D,\n"
        "   												                             __global "S_VECTOR" *E2_U,\n"
        "													  const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RD1_3D
          "B2_D[gPosition].x"UPDATE_D_x"-E2_U[gPosition].x-"d_x("phi_U",".y")"-B3_D[gPosition].x*phi_U[gPosition].x+B1_D[gPosition].x*phi_U[gPosition].z);\n"
          "B2_D[gPosition].y"UPDATE_D_y"-E2_U[gPosition].y-"d_y("phi_U",".y")"-B3_D[gPosition].y*phi_U[gPosition].x+B1_D[gPosition].y*phi_U[gPosition].z);\n"
          "B2_D[gPosition].z"UPDATE_D_z"-E2_U[gPosition].z-"d_z("phi_U",".y")"-B3_D[gPosition].z*phi_U[gPosition].x+B1_D[gPosition].z*phi_U[gPosition].z);\n"
      OPEN_CL_END_R_D_3D("B2_D","0","0","0"),
        "__kernel void update__B3_D(__global   "S_VECTOR" *B3_D,\n"
                                    #if RADIATION_BOUNDARY || DISSIPATION==1
        "													 	  __global "S_REAL"   *lhs_x,__global "S_REAL"  *lhs_y,__global "S_REAL"  *lhs_z,\n"
                                    #endif
        "														__global   "S_VECTOR" *phi_U,\n"
        "   												__global   "S_VECTOR" *B1_D,__global "S_VECTOR" *B2_D ,\n"
        "   												                             													 __global "S_VECTOR" *E3_U,\n"
        "													  const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RD1_3D
          "B3_D[gPosition].x"UPDATE_D_x"-E3_U[gPosition].x-"d_x("phi_U",".z")"-B1_D[gPosition].x*phi_U[gPosition].y+B2_D[gPosition].x*phi_U[gPosition].x);\n"
          "B3_D[gPosition].y"UPDATE_D_y"-E3_U[gPosition].y-"d_y("phi_U",".z")"-B1_D[gPosition].y*phi_U[gPosition].y+B2_D[gPosition].y*phi_U[gPosition].x);\n"
          "B3_D[gPosition].z"UPDATE_D_z"-E3_U[gPosition].z-"d_z("phi_U",".z")"-B1_D[gPosition].z*phi_U[gPosition].y+B2_D[gPosition].z*phi_U[gPosition].x);\n"
      OPEN_CL_END_R_D_3D("B3_D","0","0","0"),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update E^Aa via (see (@F19.1))
            E^Aa+=dT*(grad_b(grad_a B^A_b-grad_b B^A_a)+...)*/
        "__kernel void update__E1_U(__global   "S_VECTOR" *E1_U,\n"
                                    #if RADIATION_BOUNDARY || DISSIPATION==1
        "													 	  __global "S_REAL"   *lhs_X,__global "S_REAL"   *lhs_Y,__global "S_REAL"   *lhs_Z,\n"
                                    #endif
        "														__global   "S_VECTOR" *phi_U,\n"
        " 													__global   "S_VECTOR" *B1_D ,__global "S_VECTOR" *B2_D ,__global "S_VECTOR" *B3_D,\n"
        "   												                             __global "S_VECTOR" *E2_U ,__global "S_VECTOR" *E3_U,\n"
        "													  const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA2,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RD12_3D
          "E1_U[gPosition].x"UPDATE_D_X" "d_xx("B1_D",".x")"+"d_xy("B1_D",".y")"+"d_xz("B1_D",".z")"-"d_xx("B1_D",".x")"-"d_yy("B1_D",".x")"-"d_zz("B1_D",".x")"\n"
          "													    +B1_D[gPosition].x*(B1_D[gPosition].x*B1_D[gPosition].x-B1_D[gPosition].x*B1_D[gPosition].x)\n"
          "													    +B1_D[gPosition].y*(B1_D[gPosition].y*B1_D[gPosition].x-B1_D[gPosition].y*B1_D[gPosition].x)\n"
          "													    +B1_D[gPosition].z*(B1_D[gPosition].z*B1_D[gPosition].x-B1_D[gPosition].z*B1_D[gPosition].x)\n"
          "													    +B2_D[gPosition].x*(B2_D[gPosition].x*B1_D[gPosition].x-B1_D[gPosition].x*B2_D[gPosition].x)\n"
          "													    +B2_D[gPosition].y*(B2_D[gPosition].y*B1_D[gPosition].x-B1_D[gPosition].y*B2_D[gPosition].x)\n"
          "													    +B2_D[gPosition].z*(B2_D[gPosition].z*B1_D[gPosition].x-B1_D[gPosition].z*B2_D[gPosition].x)\n"
          "													    +B3_D[gPosition].x*(B3_D[gPosition].x*B1_D[gPosition].x-B1_D[gPosition].x*B3_D[gPosition].x)\n"
          "													    +B3_D[gPosition].y*(B3_D[gPosition].y*B1_D[gPosition].x-B1_D[gPosition].y*B3_D[gPosition].x)\n"
          "													    +B3_D[gPosition].z*(B3_D[gPosition].z*B1_D[gPosition].x-B1_D[gPosition].z*B3_D[gPosition].x)\n"
          "													    +  phi_U[gPosition].y*E3_U[gPosition].x+B2_D[gPosition].x*("d_x("B3_D",".x")"+"d_y("B3_D",".y")"+"d_z("B3_D",".z")")\n"
          "														    +B2_D[gPosition].x*("d_x("B3_D",".x")"-2*"d_x("B3_D",".x")")\n"
          "														    +B2_D[gPosition].y*("d_x("B3_D",".y")"-2*"d_y("B3_D",".x")")\n"
          "														    +B2_D[gPosition].z*("d_x("B3_D",".z")"-2*"d_z("B3_D",".x")")\n"
          "													    -( phi_U[gPosition].z*E2_U[gPosition].x+B3_D[gPosition].x*("d_x("B2_D",".x")"+"d_y("B2_D",".y")"+"d_z("B2_D",".z")")\n"
          "														    +B3_D[gPosition].x*("d_x("B2_D",".x")"-2*"d_x("B2_D",".x")")\n"
          "														    +B3_D[gPosition].y*("d_x("B2_D",".y")"-2*"d_y("B2_D",".x")")\n"
          "														    +B3_D[gPosition].z*("d_x("B2_D",".z")"-2*"d_z("B2_D",".x")")));\n"
          "E1_U[gPosition].y"UPDATE_D_Y" "d_xy("B1_D",".x")"+"d_yy("B1_D",".y")"+"d_yz("B1_D",".z")"-"d_xx("B1_D",".y")"-"d_yy("B1_D",".y")"-"d_zz("B1_D",".y")"\n"
          "													    +B1_D[gPosition].x*(B1_D[gPosition].x*B1_D[gPosition].y-B1_D[gPosition].x*B1_D[gPosition].y)\n"
          "													    +B1_D[gPosition].y*(B1_D[gPosition].y*B1_D[gPosition].y-B1_D[gPosition].y*B1_D[gPosition].y)\n"
          "													    +B1_D[gPosition].z*(B1_D[gPosition].z*B1_D[gPosition].y-B1_D[gPosition].z*B1_D[gPosition].y)\n"
          "													    +B2_D[gPosition].x*(B2_D[gPosition].x*B1_D[gPosition].y-B1_D[gPosition].x*B2_D[gPosition].y)\n"
          "													    +B2_D[gPosition].y*(B2_D[gPosition].y*B1_D[gPosition].y-B1_D[gPosition].y*B2_D[gPosition].y)\n"
          "													    +B2_D[gPosition].z*(B2_D[gPosition].z*B1_D[gPosition].y-B1_D[gPosition].z*B2_D[gPosition].y)\n"
          "													    +B3_D[gPosition].x*(B3_D[gPosition].x*B1_D[gPosition].y-B1_D[gPosition].x*B3_D[gPosition].y)\n"
          "													    +B3_D[gPosition].y*(B3_D[gPosition].y*B1_D[gPosition].y-B1_D[gPosition].y*B3_D[gPosition].y)\n"
          "													    +B3_D[gPosition].z*(B3_D[gPosition].z*B1_D[gPosition].y-B1_D[gPosition].z*B3_D[gPosition].y)\n"
          "													    +  phi_U[gPosition].y*E3_U[gPosition].y+B2_D[gPosition].y*("d_x("B3_D",".x")"+"d_y("B3_D",".y")"+"d_z("B3_D",".z")")\n"
          "														    +B2_D[gPosition].x*("d_y("B3_D",".x")"-2*"d_x("B3_D",".y")")\n"
          "														    +B2_D[gPosition].y*("d_y("B3_D",".y")"-2*"d_y("B3_D",".y")")\n"
          "														    +B2_D[gPosition].z*("d_y("B3_D",".z")"-2*"d_z("B3_D",".y")")\n"
          "													    -( phi_U[gPosition].z*E2_U[gPosition].y+B3_D[gPosition].y*("d_x("B2_D",".x")"+"d_y("B2_D",".y")"+"d_z("B2_D",".z")")\n"
          "														    +B3_D[gPosition].x*("d_y("B2_D",".x")"-2*"d_x("B2_D",".y")")\n"
          "														    +B3_D[gPosition].y*("d_y("B2_D",".y")"-2*"d_y("B2_D",".y")")\n"
          "														    +B3_D[gPosition].z*("d_y("B2_D",".z")"-2*"d_z("B2_D",".y")")));\n"
          "E1_U[gPosition].z"UPDATE_D_Z" "d_xz("B1_D",".x")"+"d_yz("B1_D",".y")"+"d_zz("B1_D",".z")"-"d_xx("B1_D",".z")"-"d_yy("B1_D",".z")"-"d_zz("B1_D",".z")"\n"
          "													    +B1_D[gPosition].x*(B1_D[gPosition].x*B1_D[gPosition].z-B1_D[gPosition].x*B1_D[gPosition].z)\n"
          "													    +B1_D[gPosition].y*(B1_D[gPosition].y*B1_D[gPosition].z-B1_D[gPosition].y*B1_D[gPosition].z)\n"
          "													    +B1_D[gPosition].z*(B1_D[gPosition].z*B1_D[gPosition].z-B1_D[gPosition].z*B1_D[gPosition].z)\n"
          "													    +B2_D[gPosition].x*(B2_D[gPosition].x*B1_D[gPosition].z-B1_D[gPosition].x*B2_D[gPosition].z)\n"
          "													    +B2_D[gPosition].y*(B2_D[gPosition].y*B1_D[gPosition].z-B1_D[gPosition].y*B2_D[gPosition].z)\n"
          "													    +B2_D[gPosition].z*(B2_D[gPosition].z*B1_D[gPosition].z-B1_D[gPosition].z*B2_D[gPosition].z)\n"
          "													    +B3_D[gPosition].x*(B3_D[gPosition].x*B1_D[gPosition].z-B1_D[gPosition].x*B3_D[gPosition].z)\n"
          "													    +B3_D[gPosition].y*(B3_D[gPosition].y*B1_D[gPosition].z-B1_D[gPosition].y*B3_D[gPosition].z)\n"
          "													    +B3_D[gPosition].z*(B3_D[gPosition].z*B1_D[gPosition].z-B1_D[gPosition].z*B3_D[gPosition].z)\n"
          "													    +  phi_U[gPosition].y*E3_U[gPosition].z+B2_D[gPosition].z*("d_x("B3_D",".x")"+"d_y("B3_D",".y")"+"d_z("B3_D",".z")")\n"
          "														    +B2_D[gPosition].x*("d_z("B3_D",".x")"-2*"d_x("B3_D",".z")")\n"
          "														    +B2_D[gPosition].y*("d_z("B3_D",".y")"-2*"d_y("B3_D",".z")")\n"
          "														    +B2_D[gPosition].z*("d_z("B3_D",".z")"-2*"d_z("B3_D",".z")")\n"
          "													    -( phi_U[gPosition].z*E2_U[gPosition].z+B3_D[gPosition].z*("d_x("B2_D",".x")"+"d_y("B2_D",".y")"+"d_z("B2_D",".z")")\n"
          "														    +B3_D[gPosition].x*("d_z("B2_D",".x")"-2*"d_x("B2_D",".z")")\n"
          "														    +B3_D[gPosition].y*("d_z("B2_D",".y")"-2*"d_y("B2_D",".z")")\n"
          "														    +B3_D[gPosition].z*("d_z("B2_D",".z")"-2*"d_z("B2_D",".z")")));\n"
      OPEN_CL_END_R_U_3D("E1_U","0","0","0"),
        "__kernel void update__E2_U(__global   "S_VECTOR" *E2_U,\n"
                                    #if RADIATION_BOUNDARY || DISSIPATION==1
        "													 	  __global "S_REAL"   *lhs_X,__global "S_REAL"   *lhs_Y,__global "S_REAL"   *lhs_Z,\n"
                                    #endif
        "														__global   "S_VECTOR" *phi_U,\n"
        " 													__global   "S_VECTOR" *B1_D ,__global "S_VECTOR" *B2_D ,__global "S_VECTOR" *B3_D,\n"
        "   												__global   "S_VECTOR" *E1_U                            ,__global "S_VECTOR" *E3_U,\n"
        "													  const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA2,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RD12_3D
          "E2_U[gPosition].x"UPDATE_D_X" "d_xx("B2_D",".x")"+"d_xy("B2_D",".y")"+"d_xz("B2_D",".z")"-"d_xx("B2_D",".x")"-"d_yy("B2_D",".x")"-"d_zz("B2_D",".x")"\n"
          "													    +B1_D[gPosition].x*(B1_D[gPosition].x*B2_D[gPosition].x-B2_D[gPosition].x*B1_D[gPosition].x)\n"
          "													    +B1_D[gPosition].y*(B1_D[gPosition].y*B2_D[gPosition].x-B2_D[gPosition].y*B1_D[gPosition].x)\n"
          "													    +B1_D[gPosition].z*(B1_D[gPosition].z*B2_D[gPosition].x-B2_D[gPosition].z*B1_D[gPosition].x)\n"
          "													    +B2_D[gPosition].x*(B2_D[gPosition].x*B2_D[gPosition].x-B2_D[gPosition].x*B2_D[gPosition].x)\n"
          "													    +B2_D[gPosition].y*(B2_D[gPosition].y*B2_D[gPosition].x-B2_D[gPosition].y*B2_D[gPosition].x)\n"
          "													    +B2_D[gPosition].z*(B2_D[gPosition].z*B2_D[gPosition].x-B2_D[gPosition].z*B2_D[gPosition].x)\n"
          "													    +B3_D[gPosition].x*(B3_D[gPosition].x*B2_D[gPosition].x-B2_D[gPosition].x*B3_D[gPosition].x)\n"
          "													    +B3_D[gPosition].y*(B3_D[gPosition].y*B2_D[gPosition].x-B2_D[gPosition].y*B3_D[gPosition].x)\n"
          "													    +B3_D[gPosition].z*(B3_D[gPosition].z*B2_D[gPosition].x-B2_D[gPosition].z*B3_D[gPosition].x)\n"
          "													    +  phi_U[gPosition].z*E1_U[gPosition].x+B3_D[gPosition].x*("d_x("B1_D",".x")"+"d_y("B1_D",".y")"+"d_z("B1_D",".z")")\n"
          "														    +B3_D[gPosition].x*("d_x("B1_D",".x")"-2*"d_x("B1_D",".x")")\n"
          "														    +B3_D[gPosition].y*("d_x("B1_D",".y")"-2*"d_y("B1_D",".x")")\n"
          "														    +B3_D[gPosition].z*("d_x("B1_D",".z")"-2*"d_z("B1_D",".x")")\n"
          "													    -( phi_U[gPosition].x*E3_U[gPosition].x+B1_D[gPosition].x*("d_x("B3_D",".x")"+"d_y("B3_D",".y")"+"d_z("B3_D",".z")")\n"
          "														    +B1_D[gPosition].x*("d_x("B3_D",".x")"-2*"d_x("B3_D",".x")")\n"
          "														    +B1_D[gPosition].y*("d_x("B3_D",".y")"-2*"d_y("B3_D",".x")")\n"
          "														    +B1_D[gPosition].z*("d_x("B3_D",".z")"-2*"d_z("B3_D",".x")")));\n"
          "E2_U[gPosition].y"UPDATE_D_Y" "d_xy("B2_D",".x")"+"d_yy("B2_D",".y")"+"d_yz("B2_D",".z")"-"d_xx("B2_D",".y")"-"d_yy("B2_D",".y")"-"d_zz("B2_D",".y")"\n"
          "													    +B1_D[gPosition].x*(B1_D[gPosition].x*B2_D[gPosition].y-B2_D[gPosition].x*B1_D[gPosition].y)\n"
          "													    +B1_D[gPosition].y*(B1_D[gPosition].y*B2_D[gPosition].y-B2_D[gPosition].y*B1_D[gPosition].y)\n"
          "													    +B1_D[gPosition].z*(B1_D[gPosition].z*B2_D[gPosition].y-B2_D[gPosition].z*B1_D[gPosition].y)\n"
          "													    +B2_D[gPosition].x*(B2_D[gPosition].x*B2_D[gPosition].y-B2_D[gPosition].x*B2_D[gPosition].y)\n"
          "													    +B2_D[gPosition].y*(B2_D[gPosition].y*B2_D[gPosition].y-B2_D[gPosition].y*B2_D[gPosition].y)\n"
          "													    +B2_D[gPosition].z*(B2_D[gPosition].z*B2_D[gPosition].y-B2_D[gPosition].z*B2_D[gPosition].y)\n"
          "													    +B3_D[gPosition].x*(B3_D[gPosition].x*B2_D[gPosition].y-B2_D[gPosition].x*B3_D[gPosition].y)\n"
          "													    +B3_D[gPosition].y*(B3_D[gPosition].y*B2_D[gPosition].y-B2_D[gPosition].y*B3_D[gPosition].y)\n"
          "													    +B3_D[gPosition].z*(B3_D[gPosition].z*B2_D[gPosition].y-B2_D[gPosition].z*B3_D[gPosition].y)\n"
          "													    +  phi_U[gPosition].z*E1_U[gPosition].y+B3_D[gPosition].y*("d_x("B1_D",".x")"+"d_y("B1_D",".y")"+"d_z("B1_D",".z")")\n"
          "														    +B3_D[gPosition].x*("d_y("B1_D",".x")"-2*"d_x("B1_D",".y")")\n"
          "														    +B3_D[gPosition].y*("d_y("B1_D",".y")"-2*"d_y("B1_D",".y")")\n"
          "														    +B3_D[gPosition].z*("d_y("B1_D",".z")"-2*"d_z("B1_D",".y")")\n"
          "													    -( phi_U[gPosition].x*E3_U[gPosition].y+B1_D[gPosition].y*("d_x("B3_D",".x")"+"d_y("B3_D",".y")"+"d_z("B3_D",".z")")\n"
          "														    +B1_D[gPosition].x*("d_y("B3_D",".x")"-2*"d_x("B3_D",".y")")\n"
          "														    +B1_D[gPosition].y*("d_y("B3_D",".y")"-2*"d_y("B3_D",".y")")\n"
          "														    +B1_D[gPosition].z*("d_y("B3_D",".z")"-2*"d_z("B3_D",".y")")));\n"
          "E2_U[gPosition].z"UPDATE_D_Z" "d_xz("B2_D",".x")"+"d_yz("B2_D",".y")"+"d_zz("B2_D",".z")"-"d_xx("B2_D",".z")"-"d_yy("B2_D",".z")"-"d_zz("B2_D",".z")"\n"
          "													    +B1_D[gPosition].x*(B1_D[gPosition].x*B2_D[gPosition].z-B2_D[gPosition].x*B1_D[gPosition].z)\n"
          "													    +B1_D[gPosition].y*(B1_D[gPosition].y*B2_D[gPosition].z-B2_D[gPosition].y*B1_D[gPosition].z)\n"
          "													    +B1_D[gPosition].z*(B1_D[gPosition].z*B2_D[gPosition].z-B2_D[gPosition].z*B1_D[gPosition].z)\n"
          "													    +B2_D[gPosition].x*(B2_D[gPosition].x*B2_D[gPosition].z-B2_D[gPosition].x*B2_D[gPosition].z)\n"
          "													    +B2_D[gPosition].y*(B2_D[gPosition].y*B2_D[gPosition].z-B2_D[gPosition].y*B2_D[gPosition].z)\n"
          "													    +B2_D[gPosition].z*(B2_D[gPosition].z*B2_D[gPosition].z-B2_D[gPosition].z*B2_D[gPosition].z)\n"
          "													    +B3_D[gPosition].x*(B3_D[gPosition].x*B2_D[gPosition].z-B2_D[gPosition].x*B3_D[gPosition].z)\n"
          "													    +B3_D[gPosition].y*(B3_D[gPosition].y*B2_D[gPosition].z-B2_D[gPosition].y*B3_D[gPosition].z)\n"
          "													    +B3_D[gPosition].z*(B3_D[gPosition].z*B2_D[gPosition].z-B2_D[gPosition].z*B3_D[gPosition].z)\n"
          "													    +  phi_U[gPosition].z*E1_U[gPosition].z+B3_D[gPosition].z*("d_x("B1_D",".x")"+"d_y("B1_D",".y")"+"d_z("B1_D",".z")")\n"
          "														    +B3_D[gPosition].x*("d_z("B1_D",".x")"-2*"d_x("B1_D",".z")")\n"
          "														    +B3_D[gPosition].y*("d_z("B1_D",".y")"-2*"d_y("B1_D",".z")")\n"
          "														    +B3_D[gPosition].z*("d_z("B1_D",".z")"-2*"d_z("B1_D",".z")")\n"
          "													    -( phi_U[gPosition].x*E3_U[gPosition].z+B1_D[gPosition].z*("d_x("B3_D",".x")"+"d_y("B3_D",".y")"+"d_z("B3_D",".z")")\n"
          "														    +B1_D[gPosition].x*("d_z("B3_D",".x")"-2*"d_x("B3_D",".z")")\n"
          "														    +B1_D[gPosition].y*("d_z("B3_D",".y")"-2*"d_y("B3_D",".z")")\n"
          "														    +B1_D[gPosition].z*("d_z("B3_D",".z")"-2*"d_z("B3_D",".z")")));\n"
      OPEN_CL_END_R_U_3D("E2_U","0","0","0"),
        "__kernel void update__E3_U(__global   "S_VECTOR" *E3_U,\n"
                                    #if RADIATION_BOUNDARY || DISSIPATION==1
        "													 	  __global "S_REAL"   *lhs_X,__global "S_REAL"   *lhs_Y,__global "S_REAL"   *lhs_Z,\n"
                                    #endif
        "														__global   "S_VECTOR" *phi_U,\n"
        " 													__global   "S_VECTOR" *B1_D ,__global "S_VECTOR" *B2_D ,__global "S_VECTOR" *B3_D,\n"
        "   												__global   "S_VECTOR" *E1_U ,__global "S_VECTOR" *E2_U ,\n"
        "													  const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA2,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RD12_3D
          "E3_U[gPosition].x"UPDATE_D_X" "d_xx("B3_D",".x")"+"d_xy("B3_D",".y")"+"d_xz("B3_D",".z")"-"d_xx("B3_D",".x")"-"d_yy("B3_D",".x")"-"d_zz("B3_D",".x")"\n"
          "													    +B1_D[gPosition].x*(B1_D[gPosition].x*B3_D[gPosition].x-B3_D[gPosition].x*B1_D[gPosition].x)\n"
          "													    +B1_D[gPosition].y*(B1_D[gPosition].y*B3_D[gPosition].x-B3_D[gPosition].y*B1_D[gPosition].x)\n"
          "													    +B1_D[gPosition].z*(B1_D[gPosition].z*B3_D[gPosition].x-B3_D[gPosition].z*B1_D[gPosition].x)\n"
          "													    +B2_D[gPosition].x*(B2_D[gPosition].x*B3_D[gPosition].x-B3_D[gPosition].x*B2_D[gPosition].x)\n"
          "													    +B2_D[gPosition].y*(B2_D[gPosition].y*B3_D[gPosition].x-B3_D[gPosition].y*B2_D[gPosition].x)\n"
          "													    +B2_D[gPosition].z*(B2_D[gPosition].z*B3_D[gPosition].x-B3_D[gPosition].z*B2_D[gPosition].x)\n"
          "													    +B3_D[gPosition].x*(B3_D[gPosition].x*B3_D[gPosition].x-B3_D[gPosition].x*B3_D[gPosition].x)\n"
          "													    +B3_D[gPosition].y*(B3_D[gPosition].y*B3_D[gPosition].x-B3_D[gPosition].y*B3_D[gPosition].x)\n"
          "													    +B3_D[gPosition].z*(B3_D[gPosition].z*B3_D[gPosition].x-B3_D[gPosition].z*B3_D[gPosition].x)\n"
          "													    +  phi_U[gPosition].x*E2_U[gPosition].x+B1_D[gPosition].x*("d_x("B2_D",".x")"+"d_y("B2_D",".y")"+"d_z("B2_D",".z")")\n"
          "														    +B1_D[gPosition].x*("d_x("B2_D",".x")"-2*"d_x("B2_D",".x")")\n"
          "														    +B1_D[gPosition].y*("d_x("B2_D",".y")"-2*"d_y("B2_D",".x")")\n"
          "														    +B1_D[gPosition].z*("d_x("B2_D",".z")"-2*"d_z("B2_D",".x")")\n"
          "													    -( phi_U[gPosition].y*E1_U[gPosition].x+B2_D[gPosition].x*("d_x("B1_D",".x")"+"d_y("B1_D",".y")"+"d_z("B1_D",".z")")\n"
          "														    +B2_D[gPosition].x*("d_x("B1_D",".x")"-2*"d_x("B1_D",".x")")\n"
          "														    +B2_D[gPosition].y*("d_x("B1_D",".y")"-2*"d_y("B1_D",".x")")\n"
          "														    +B2_D[gPosition].z*("d_x("B1_D",".z")"-2*"d_z("B1_D",".x")")));\n"
          "E3_U[gPosition].y"UPDATE_D_Y" "d_xy("B3_D",".x")"+"d_yy("B3_D",".y")"+"d_yz("B3_D",".z")"-"d_xx("B3_D",".y")"-"d_yy("B3_D",".y")"-"d_zz("B3_D",".y")"\n"
          "													    +B1_D[gPosition].x*(B1_D[gPosition].x*B3_D[gPosition].y-B3_D[gPosition].x*B1_D[gPosition].y)\n"
          "													    +B1_D[gPosition].y*(B1_D[gPosition].y*B3_D[gPosition].y-B3_D[gPosition].y*B1_D[gPosition].y)\n"
          "													    +B1_D[gPosition].z*(B1_D[gPosition].z*B3_D[gPosition].y-B3_D[gPosition].z*B1_D[gPosition].y)\n"
          "													    +B2_D[gPosition].x*(B2_D[gPosition].x*B3_D[gPosition].y-B3_D[gPosition].x*B2_D[gPosition].y)\n"
          "													    +B2_D[gPosition].y*(B2_D[gPosition].y*B3_D[gPosition].y-B3_D[gPosition].y*B2_D[gPosition].y)\n"
          "													    +B2_D[gPosition].z*(B2_D[gPosition].z*B3_D[gPosition].y-B3_D[gPosition].z*B2_D[gPosition].y)\n"
          "													    +B3_D[gPosition].x*(B3_D[gPosition].x*B3_D[gPosition].y-B3_D[gPosition].x*B3_D[gPosition].y)\n"
          "													    +B3_D[gPosition].y*(B3_D[gPosition].y*B3_D[gPosition].y-B3_D[gPosition].y*B3_D[gPosition].y)\n"
          "													    +B3_D[gPosition].z*(B3_D[gPosition].z*B3_D[gPosition].y-B3_D[gPosition].z*B3_D[gPosition].y)\n"
          "													    +  phi_U[gPosition].x*E2_U[gPosition].y+B1_D[gPosition].y*("d_x("B2_D",".x")"+"d_y("B2_D",".y")"+"d_z("B2_D",".z")")\n"
          "														    +B1_D[gPosition].x*("d_y("B2_D",".x")"-2*"d_x("B2_D",".y")")\n"
          "														    +B1_D[gPosition].y*("d_y("B2_D",".y")"-2*"d_y("B2_D",".y")")\n"
          "														    +B1_D[gPosition].z*("d_y("B2_D",".z")"-2*"d_z("B2_D",".y")")\n"
          "													    -( phi_U[gPosition].y*E1_U[gPosition].y+B2_D[gPosition].y*("d_x("B1_D",".x")"+"d_y("B1_D",".y")"+"d_z("B1_D",".z")")\n"
          "														    +B2_D[gPosition].x*("d_y("B1_D",".x")"-2*"d_x("B1_D",".y")")\n"
          "														    +B2_D[gPosition].y*("d_y("B1_D",".y")"-2*"d_y("B1_D",".y")")\n"
          "														    +B2_D[gPosition].z*("d_y("B1_D",".z")"-2*"d_z("B1_D",".y")")));\n"
          "E3_U[gPosition].z"UPDATE_D_Z" "d_xz("B3_D",".x")"+"d_yz("B3_D",".y")"+"d_zz("B3_D",".z")"-"d_xx("B3_D",".z")"-"d_yy("B3_D",".z")"-"d_zz("B3_D",".z")"\n"
          "													    +B1_D[gPosition].x*(B1_D[gPosition].x*B3_D[gPosition].z-B3_D[gPosition].x*B1_D[gPosition].z)\n"
          "													    +B1_D[gPosition].y*(B1_D[gPosition].y*B3_D[gPosition].z-B3_D[gPosition].y*B1_D[gPosition].z)\n"
          "													    +B1_D[gPosition].z*(B1_D[gPosition].z*B3_D[gPosition].z-B3_D[gPosition].z*B1_D[gPosition].z)\n"
          "													    +B2_D[gPosition].x*(B2_D[gPosition].x*B3_D[gPosition].z-B3_D[gPosition].x*B2_D[gPosition].z)\n"
          "													    +B2_D[gPosition].y*(B2_D[gPosition].y*B3_D[gPosition].z-B3_D[gPosition].y*B2_D[gPosition].z)\n"
          "													    +B2_D[gPosition].z*(B2_D[gPosition].z*B3_D[gPosition].z-B3_D[gPosition].z*B2_D[gPosition].z)\n"
          "													    +B3_D[gPosition].x*(B3_D[gPosition].x*B3_D[gPosition].z-B3_D[gPosition].x*B3_D[gPosition].z)\n"
          "													    +B3_D[gPosition].y*(B3_D[gPosition].y*B3_D[gPosition].z-B3_D[gPosition].y*B3_D[gPosition].z)\n"
          "													    +B3_D[gPosition].z*(B3_D[gPosition].z*B3_D[gPosition].z-B3_D[gPosition].z*B3_D[gPosition].z)\n"
          "													    +  phi_U[gPosition].x*E2_U[gPosition].z+B1_D[gPosition].z*("d_x("B2_D",".x")"+"d_y("B2_D",".y")"+"d_z("B2_D",".z")")\n"
          "														    +B1_D[gPosition].x*("d_z("B2_D",".x")"-2*"d_x("B2_D",".z")")\n"
          "														    +B1_D[gPosition].y*("d_z("B2_D",".y")"-2*"d_y("B2_D",".z")")\n"
          "														    +B1_D[gPosition].z*("d_z("B2_D",".z")"-2*"d_z("B2_D",".z")")\n"
          "													    -( phi_U[gPosition].y*E1_U[gPosition].z+B2_D[gPosition].z*("d_x("B1_D",".x")"+"d_y("B1_D",".y")"+"d_z("B1_D",".z")")\n"
          "														    +B2_D[gPosition].x*("d_z("B1_D",".x")"-2*"d_x("B1_D",".z")")\n"
          "														    +B2_D[gPosition].y*("d_z("B1_D",".y")"-2*"d_y("B1_D",".z")")\n"
          "														    +B2_D[gPosition].z*("d_z("B1_D",".z")"-2*"d_z("B1_D",".z")")));\n"
      OPEN_CL_END_R_U_3D("E3_U","0","0","0"),

    #endif //##########################################################################################################################################################################################
    #if EQUATION==_4

        /*update rho via (see (@H86.1))
            rho+=-dT*div(rho*v^a)*/
      "__kernel void update__rho(__global "S_REAL"   *rho,\n"
      "													 __global "S_REAL"   *lhs,\n"
      "													 __global "S_VECTOR" *v_U,\n"
      "													 const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RD1_3D
          //constraint conservative form, i.e. it conserves the constraint int_d^3x rho=const
        "rho[gPosition]"UPDATE_D"-(lhs[gXP1YZ]*v_U[gXP1YZ].x-lhs[gXM1YZ]*v_U[gXM1YZ].x)*i2DA.x\n"
        "												 -(lhs[gXYP1Z]*v_U[gXYP1Z].y-lhs[gXYM1Z]*v_U[gXYM1Z].y)*i2DA.y\n"
        "												 -(lhs[gXYZP1]*v_U[gXYZP1].z-lhs[gXYZM1]*v_U[gXYZM1].z)*i2DA.z);\n"
      OPEN_CL_END_R_3D("rho",QUOTE_VALUE(OFFSET__rho),"1"),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update v^a via (see (@I28.2))
            v^a+=dT*(-v^b*grad_b v^a-1/rho*grad p+2*eta/rho(1/3*grad_a*div v^a+Delta v^a))
          where the choice m=1 has anyway no influence*/
      "__kernel void update__v_U(__global "S_VECTOR" *v_U,\n"
      "											 	   __global "S_REAL"   *lhs_X,__global "S_REAL"*lhs_Y,__global "S_REAL"*lhs_Z,\n"
      "													 __global "S_REAL"   *rho,\n"
      "													 __global "S_REAL"   *p,\n"
      "													 const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA2,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RD12_3D
        "v_U[gPosition].x"UPDATE_D_X"-lhs_X[gPosition]*"d_x("lhs_X","")"\n"
        "												     -lhs_Y[gPosition]*"d_y("lhs_X","")"\n"
        "													   -lhs_Z[gPosition]*"d_z("lhs_X","")"\n"
        "													   +(-"d_x("p","")"\n"
        "  													   +2*"QUOTE_VALUE(ETA)"*( ("d_xx("lhs_X","")"+"d_xy("lhs_Y","")"+"d_xz("lhs_Z","")")/3\n"
        "														                          + "d_xx("lhs_X","")"+"d_yy("lhs_X","")"+"d_zz("lhs_X","")"))/rho[gPosition]);\n"
        "v_U[gPosition].y"UPDATE_D_Y"-lhs_X[gPosition]*"d_x("lhs_Y","")"\n"
        "													   -lhs_Y[gPosition]*"d_y("lhs_Y","")"\n"
        "													   -lhs_Z[gPosition]*"d_z("lhs_Y","")"\n"
        "													   +(-"d_y("p","")"\n"
        "														   +2*"QUOTE_VALUE(ETA)"*( ("d_xy("lhs_X","")"+"d_yy("lhs_Y","")"+"d_yz("lhs_Z","")")/3\n"
        "																									    + "d_xx("lhs_Y","")"+"d_yy("lhs_Y","")"+"d_zz("lhs_Y","")"))/rho[gPosition]);\n"
        "v_U[gPosition].z"UPDATE_D_Z"-lhs_X[gPosition]*"d_x("lhs_Z","")"\n"
        "													   -lhs_Y[gPosition]*"d_y("lhs_Z","")"\n"
        "													   -lhs_Z[gPosition]*"d_z("lhs_Z","")"\n"
        "													   +(-"d_z("p","")"\n"
        "														   +2*"QUOTE_VALUE(ETA)"*( ("d_xz("lhs_X","")"+"d_yz("lhs_Y","")"+"d_zz("lhs_Z","")")/3\n"
        "																									    + "d_xx("lhs_Z","")"+"d_yy("lhs_Z","")"+"d_zz("lhs_Z","")"))/rho[gPosition]);\n"
      OPEN_CL_END_R_U_3D("v_U","0","0","0"),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update p via (see (@I28.3))
            p+=dT*(-v^a*grad_a p-5/3*p*div v^a+4/3*eta*(grad_a v^b+grad_b v^a-2/3*delta_ab*div v^c)*grad_a v^b)*/
      "__kernel void update__p(__global "S_REAL"     *p,\n"
                               #if EQUATION_OF_STATE==0
      "											     __global "S_REAL"   *lhs,\n"
                               #endif
                               #if EQUATION_OF_STATE==1
      "												   __global "S_REAL"   *rho,\n"
                               #endif
                               #if EQUATION_OF_STATE==0
      "												   __global "S_VECTOR" *v_U,\n"
                               #endif
      "												 const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      #if EQUATION_OF_STATE==0
        OPEN_CL_BEGIN_RD1_3D
      #else
        OPEN_CL_BEGIN_R1_3D
      #endif
        #if EQUATION_OF_STATE==0
            //compute div v^a
          S_REAL" divv=("d_x("v_U",".x")"+"d_y("v_U",".y")"+"d_z("v_U",".z")");\n"

            //update p
          "p[gPosition]"UPDATE_D"-v_U[gPosition].x*"d_x("lhs","")"\n"
          "											 -v_U[gPosition].y*"d_y("lhs","")"\n"
          "											 -v_U[gPosition].z*"d_z("lhs","")"\n"
          "											 -5./3*lhs[gPosition]*("d_x("v_U",".x")"+"d_y("v_U",".y")"+"d_z("v_U",".z")")\n"
          "											 +4/3*"QUOTE_VALUE(ETA)"*( ("d_x("v_U",".x")"+"d_x("v_U",".x")")*"d_x("v_U",".x")"\n"
          "																							  +("d_x("v_U",".y")"+"d_y("v_U",".x")")*"d_x("v_U",".y")"\n"
          "																							  +("d_x("v_U",".z")"+"d_z("v_U",".x")")*"d_x("v_U",".z")"\n"
          "																							  +("d_y("v_U",".x")"+"d_x("v_U",".y")")*"d_y("v_U",".x")"\n"
          "																							  +("d_y("v_U",".y")"+"d_y("v_U",".y")")*"d_y("v_U",".y")"\n"
          "																							  +("d_y("v_U",".z")"+"d_z("v_U",".y")")*"d_y("v_U",".z")"\n"
          "																							  +("d_z("v_U",".x")"+"d_x("v_U",".z")")*"d_z("v_U",".x")"\n"
          "																							  +("d_z("v_U",".y")"+"d_y("v_U",".z")")*"d_z("v_U",".y")"\n"
          "																							  +("d_z("v_U",".z")"+"d_z("v_U",".z")")*"d_z("v_U",".z")"\n"
          "																                -2/3*divv*divv));\n"
        #else
          "p[gPosition]="QUOTE_VALUE(OFFSET__p)"*rho[gPosition]/"QUOTE_VALUE(OFFSET__rho)";\n"
        #endif
      OPEN_CL_END_R_3D("p",QUOTE_VALUE(OFFSET__p),"1"),

    #endif //##########################################################################################################################################################################################
    #if EQUATION==_51

        /*update psi_pr via (see (@M48.0))
            psi_pr+=-dT*d_t__psi_pr*/
      "__kernel void update__psiR(__global   "S_REAL" *psiPR,\n"
                                  #if RADIATION_BOUNDARY || DISSIPATION==1
      "													    __global "S_REAL" *lhs,\n"
                                  #endif
      "													  __global "S_REAL"   *d_t__psiPR,\n"
      "													  const "S_REAL" dT,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RD0_3D
          //update psi_pr
        "psiPR[gPosition]"UPDATE_D"d_t__psiPR[gPosition]);\n"
      OPEN_CL_END_R_3D("psiPR","0","1"),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update psi_pi via (see (@M48.0))
            psi_pi+=-dT*d_t__psi_pi*/
      "__kernel void update__psiI(__global   "S_REAL" *psiPI,\n"
                                  #if RADIATION_BOUNDARY || DISSIPATION==1
      "													    __global "S_REAL" *lhs,\n"
                                  #endif
      "													  __global "S_REAL"   *d_t__psiPI,\n"
      "													  const "S_REAL" dT,const "S_VECTOR" iDA)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RD0_3D
          //update psi_pi
        "psiPI[gPosition]"UPDATE_D"d_t__psiPI[gPosition]);\n"
      OPEN_CL_END_R_3D("psiPI","0","1"),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update d_t psi_pr via (see (@M48.0))
            d_t psi_pr+=(delta-..)*psi_pr-...*/
      "__kernel void update__d_t__psiR(__global   "S_REAL" *d_t__psiPR,\n"
                                       #if RADIATION_BOUNDARY || DISSIPATION==1
      "													         __global "S_REAL" *lhs,\n"
                                       #endif
      "													       __global "S_REAL"   *psiPR,\n"
      "													       __global "S_REAL"   *psiPI,\n"
      "													       __global "S_REAL"   *d_t__psiPI,\n"
      "						  				 	      	 __global "S_REAL"   *phi,\n"
      "												 	       __global "S_VECTOR" *A_D,\n"
      "													       const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA2,const "S_VECTOR" iDA,int p)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RDE_3D
          //mass and charge
        S_REAL" M,Q;\n"
        "if (p==0)\n"
        "{\n"
        "  M="QUOTE_VALUE(M_0)";\n"
        "  Q="QUOTE_VALUE(Q_0)";\n"
        "} else\n"
        "if (p==1)\n"
        "{\n"
        "  M="QUOTE_VALUE(M_1)";\n"
        "  Q="QUOTE_VALUE(Q_1)";\n"
        "}\n"
        "else\n"
        "{\n"
        "  M="QUOTE_VALUE(M_2)";\n"
        "  Q="QUOTE_VALUE(Q_2)";\n"
        "}\n"

          //compute d_a psi_pi
        COMPUTE__d_D__psiPI

          //update d_t psi_pr
        "d_t__psiPR[gPosition]"UPDATE_D" "d_xx("psiPR","")"+"d_yy("psiPR","")"+"d_zz("psiPR","")"\n"
        "																-(Q*Q*( A_D[gPosition].x*A_D[gPosition].x+A_D[gPosition].y*A_D[gPosition].y+A_D[gPosition].z*A_D[gPosition].z\n"
        "																			 -phi[gPosition]*phi[gPosition])+M*M)*psiPR[gPosition]\n"
        "																-2*Q*( phi[gPosition]*d_t__psiPI[gPosition]\n"
        "																			+A_D[gPosition].x*d_D__psiPI[0]+A_D[gPosition].y*d_D__psiPI[1]+A_D[gPosition].z*d_D__psiPI[2]));\n"
      OPEN_CL_END_R_3D("d_t__psiPR","0","1"),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update d_t psi_pi via (see (@M48.0))
            d_t psi_pi+=(delta-..)*psi_pi-...*/
      "__kernel void update__d_t__psiI(__global   "S_REAL" *d_t__psiPI,\n"
                                       #if RADIATION_BOUNDARY || DISSIPATION==1
      "													         __global "S_REAL" *lhs,\n"
                                       #endif
      "													       __global "S_REAL"   *psiPR,\n"
      "													       __global "S_REAL"   *psiPI,\n"
      "													       __global "S_REAL"   *d_t__psiPR,\n"
      "						  				 	      	 __global "S_REAL"   *phi,\n"
      "												 	       __global "S_VECTOR" *A_D,\n"
      "													       const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA2,const "S_VECTOR" iDA,int p)\n" //iDA for numerical dissipation
      OPEN_CL_BEGIN_RDE_3D
          //mass and charge
        S_REAL" M,Q;\n"
        "if (p==0)\n"
        "{\n"
        "  M="QUOTE_VALUE(M_0)";\n"
        "  Q="QUOTE_VALUE(Q_0)";\n"
        "} else\n"
        "if (p==1)\n"
        "{\n"
        "  M="QUOTE_VALUE(M_1)";\n"
        "  Q="QUOTE_VALUE(Q_1)";\n"
        "}\n"
        "else\n"
        "{\n"
        "  M="QUOTE_VALUE(M_2)";\n"
        "  Q="QUOTE_VALUE(Q_2)";\n"
        "}\n"

          //compute d_a psi_pr
        COMPUTE__d_D__psiPR

          //update d_t psi_pi
        "d_t__psiPI[gPosition]"UPDATE_D" "d_xx("psiPI","")"+"d_yy("psiPI","")"+"d_zz("psiPI","")"\n"
        "																-(Q*Q*( A_D[gPosition].x*A_D[gPosition].x+A_D[gPosition].y*A_D[gPosition].y+A_D[gPosition].z*A_D[gPosition].z\n"
        "																			 -phi[gPosition]*phi[gPosition])+M*M)*psiPI[gPosition]\n"
        "																+2*Q*( phi[gPosition]*d_t__psiPR[gPosition]\n"
        "																			+A_D[gPosition].x*d_D__psiPR[0]+A_D[gPosition].y*d_D__psiPR[1]+A_D[gPosition].z*d_D__psiPR[2]));\n"
      OPEN_CL_END_R_3D("d_t__psiPI","0","1"),

    #endif
  #else //#############################################################################################################################################################################################
    #if EQUATION==0

        /*update x via
            x+=dT*v*/
      "__kernel void update__x(__global "S_VECTOR" *x,__global "S_REAL" *v,const "S_REAL" dT)\n"
      OPEN_CL_BEGIN_0_1D
          //update x
        "x[gPosition].x"UPDATE"v[gPosition];\n"
        #if INTEGRATOR==1
          "x[gPosition].y"UPDATE"0;\n"
          "x[gPosition].z"UPDATE"0;\n"
        #endif

            //periodic boundary conditions (must be separated to work for INTEGRATOR=1)
        OPEN_CL_END,
          "__kernel void limit__x(__global "S_VECTOR" *x)\n"
        OPEN_CL_BEGIN_0_1D
        S_REAL" limit="QUOTE_VALUE(WIDTH)"*(1+1/("QUOTE_VALUE(XS)"-1.))/2;\n"
        "while (x[gPosition].x<-limit) x[gPosition].x+=2*limit;\n"
        "while (x[gPosition].x> limit) x[gPosition].x-=2*limit;\n"
      OPEN_CL_END,

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update v via
            v+=dT*(random acceleration caused by vacuum)*/
      "__kernel void update__v(__global "S_REAL" *v,__global "S_REAL" *rand0To1,const "S_REAL" dT)\n"
      OPEN_CL_BEGIN_0_1D
          //update v
        "v[gPosition]"UPDATE".0000008*atanh(-.99+1.98*rand0To1[gPosition]);\n"

          //radiation loss (must be separated to work for INTEGRATOR=1)
        OPEN_CL_END,
          "__kernel void damp__v(__global "S_REAL" *v)\n"
        OPEN_CL_BEGIN_0_1D
        "v[gPosition]*=.98;\n"
      OPEN_CL_END,

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update psiR via (see (@G46.1))
            psiR+=-dT/2*d_xx psiI*/
      "__kernel void update__psiR(__global "S_REAL" *psiR,__global "S_REAL" *psiI,const "S_REAL" dT,const "S_REAL" i2DA,const "S_REAL" iDA2)\n"
      OPEN_CL_BEGIN_RE_1D
        "psiR[gPosition]"UPDATE"(-1)*"d_xx("psiI","")"/2;\n"
      OPEN_CL_END_R_1D("psiR","0","1"),

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update psiI via (see (@G46.1))
            psiI+=dT/2*d_xx psiR*/
      "__kernel void update__psiI(__global "S_REAL" *psiI,__global "S_REAL" *psiR,const "S_REAL" dT,const "S_REAL" i2DA,const "S_REAL" iDA2)\n"
      OPEN_CL_BEGIN_RE_1D
        "psiI[gPosition]"UPDATE""d_xx("psiR","")"/2;\n"
      OPEN_CL_END_R_1D("psiI","0","1"),

    #endif //##########################################################################################################################################################################################
    #if EQUATION==1

        /*update x via
            x+=dT*v*/
      "__kernel void update__x(__global "S_VECTOR" *x,__global "S_REAL" *v,const "S_REAL" dT)\n"
      OPEN_CL_BEGIN_0_1D
        "x[gPosition].x"UPDATE"v[gPosition];\n"
        #if INTEGRATOR==1
          "x[gPosition].y"UPDATE"0;\n"
          "x[gPosition].z"UPDATE"0;\n"
        #endif
      OPEN_CL_END,

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*update v via
            v+=-dT*d_x V=-dT*(v_1+v_2*x)*/
      "__kernel void update__v(__global "S_REAL"     *v,\n"
      "												 __global "S_VECTOR"   *x,\n"
                               #if POTENTIAL>0
      "												   __global "S_VECTOR" *rand0To1,\n"
                               #endif
      "												 const "S_REAL" v_1,const "S_REAL" v_2,const "S_REAL" dT)\n"
      OPEN_CL_BEGIN_0_1D
        #if POTENTIAL==0
          "v[gPosition]"UPDATE"(-v_1-v_2*x[gPosition].x);\n"
        #elif POTENTIAL==1
            //compute potential
          S_REAL" dX =-600  +1200      *rand0To1[gPosition].x,\n"
          "       vP_2=      .000000001*rand0To1[gPosition].y,\n"
          "   		vP_1=-v_2*dX;\n"

            //update v
          "v[gPosition]"UPDATE"(-vP_1-vP_2*x[gPosition].x);\n"
        #else
            //compute spatial position
          S_REAL" limit="QUOTE_VALUE(WIDTH)"*(1+1/("QUOTE_VALUE(XS)"-1.))/2;\n"
          S_INT"  gP   =.5*(1+x[gPosition].x/limit)*"QUOTE_VALUE(XS)";\n"
          "if (gP< 0                ) gP=0;\n"
          "if (gP>="QUOTE_VALUE(XS)") gP="QUOTE_VALUE(XS)"-1;\n"

            //compute potential
          S_REAL" dX =-600  +1200      *rand0To1[gP].x,\n"
          "       vP_2=      .000000001*rand0To1[gP].y,\n"
          "   		vP_1=-v_2*dX;\n"

            //update v
          "v[gPosition]"UPDATE"(-vP_1-vP_2*x[gPosition].x);\n"
        #endif
      OPEN_CL_END,

    #endif
  #endif

  //###################################################################################################################################################################################################
  //###################################################################################################################################################################################################

    //additional computations
  #if CARRIER==1
    #if EQUATION==_1 || EQUATION==_01 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_012 || EQUATION==_C_012 || EQUATION==_51

        /*compute B^a via (see (@C45.1); implemented for real and complex case)
            B^a=rot A_a*/
      "__kernel void compute__B_U(__global "S_RC_VECTOR" *B_U,__global "S_RC_VECTOR" *A_D,const "S_VECTOR" i2DA)\n"
      OPEN_CL_BEGIN_S1_3D
          //compute d_a A_b
        COMPUTE__d_D__A_D

          //compute B^a
        "B_U[gPosition]"CX"=d_D__A_D[1][2]-d_D__A_D[2][1];\n"
        "B_U[gPosition]"CY"=d_D__A_D[2][0]-d_D__A_D[0][2];\n"
        "B_U[gPosition]"CZ"=d_D__A_D[0][1]-d_D__A_D[1][0];\n"
      OPEN_CL_END,

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*compute (see (@C63.2) as the motivation; implemented for real and complex case)
            grad_a E^a*/
      "__kernel void compute__divE(__global "S_REAL_OR_COMPLEX" *divE,__global "S_RC_VECTOR" *E_U,const "S_VECTOR" i2DA)\n"
      OPEN_CL_BEGIN_S1_3D
        #if RADIATION_BOUNDARY
          "if (gX>1 && gY>1 && gZ>1 && gX<sizeX-2 && gY<sizeY-2 && gZ<sizeZ-2)\n"
        #endif
        "divE[gPosition]="d_x("E_U",CX)"+"d_y("E_U",CY)"+"d_z("E_U",CZ)";\n"
        #if RADIATION_BOUNDARY
          "else divE[gPosition]=0;\n" //hide the charge created by the radiation boundary condition on the outer two grid planes
        #endif
      OPEN_CL_END,

    #endif //##########################################################################################################################################################################################
    #if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012

        /*compute Phi via (see (@D31.2); implemented for real and complex case)
            Phi=|alpha|^(1/4)*e^(3./2*B) <- real    case
            Phi= alpha ^(1/4)*e^(3./2*B) <- complex case*/
      "__kernel void compute__Phi(__global "S_REAL_OR_COMPLEX" *Phi,__global "S_REAL_OR_COMPLEX" *alpha,__global "S_REAL_OR_COMPLEX" *B)\n"
      OPEN_CL_BEGIN_0_3D
        #if PRECISION==0
          #define F "f"
        #else
          #define F
        #endif

        #ifndef USE_IMAGINARY_PART
            //compute |alpha|^(1/4)
          S_REAL" factor=pow(fabs(alpha[gPosition]),.25"F");\n"
        #else
            //compute alpha^(1/4)
          S_REAL" length       =sqrt(alpha[gPosition].x*alpha[gPosition].x+alpha[gPosition].y*alpha[gPosition].y),\n"
          "       angle        =atan2(alpha[gPosition].y,alpha[gPosition].x),\n"
          "       factor_length=pow(length,.25"F"),\n"
          "       factor_angle =angle/4;\n"
          S_COMPLEX" factor    =factor_length*("S_COMPLEX")(cos(factor_angle),sin(factor_angle));\n"
        #endif

          //compute e^(1.5*B)
        #ifndef USE_IMAGINARY_PART
          S_REAL"    e1d5B=exp(1.5"F"*B[gPosition]);\n"
        #else
          S_COMPLEX" e1d5B="E("1.5"F"*B[gPosition].x","1.5"F"*B[gPosition].y")";\n"
        #endif
      
        "Phi[gPosition]=factor*e1d5B;\n"
      OPEN_CL_END,

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*compute gammaBar via (see @D85 and @D87 as well as (@A03.2); implemented for real and complex case)
            gammaBar=det gammaBar_ab*/
      "__kernel void compute__gammaBar(__global "S_REAL_OR_COMPLEX" *gammaBar,\n"
      "												  			 __global "S_REAL_OR_COMPLEX" *gammaBar_xx,__global "S_REAL_OR_COMPLEX" *gammaBar_xy,__global "S_REAL_OR_COMPLEX" *gammaBar_xz,\n"
      "													                                             		 __global "S_REAL_OR_COMPLEX" *gammaBar_yy,__global "S_REAL_OR_COMPLEX" *gammaBar_yz,\n"
      "												                                                                    	                       __global "S_REAL_OR_COMPLEX" *gammaBar_zz)\n"
      OPEN_CL_BEGIN_0_3D
        "gammaBar[gPosition]=∎   gammaBar_xx[gPosition]⋅gammaBar_yy[gPosition]⋅gammaBar_zz[gPosition]\n"
        "                		  +2*gammaBar_xy[gPosition]⋅gammaBar_yz[gPosition]⋅gammaBar_xz[gPosition]\n"
        "                		  -  gammaBar_xx[gPosition]⋅gammaBar_yz[gPosition]⋅gammaBar_yz[gPosition]\n"
        "                		  -  gammaBar_yy[gPosition]⋅gammaBar_xz[gPosition]⋅gammaBar_xz[gPosition]\n"
        "                		  -  gammaBar_zz[gPosition]⋅gammaBar_xy[gPosition]⋅gammaBar_xy[gPosition]∎;\n"
      OPEN_CL_END,

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*compute ABar via (see @D85 and @D87; implemented for real and complex case)
            ABar=gammaBar^ab*ABar_ab*/
      "__kernel void compute__ABar(__global "S_REAL_OR_COMPLEX" *ABar,\n"
      "												  	 __global "S_REAL_OR_COMPLEX" *gammaBar_xx,__global "S_REAL_OR_COMPLEX" *gammaBar_xy,__global "S_REAL_OR_COMPLEX" *gammaBar_xz,\n"
      "													                                             __global "S_REAL_OR_COMPLEX" *gammaBar_yy,__global "S_REAL_OR_COMPLEX" *gammaBar_yz,\n"
      "												                                                                                         __global "S_REAL_OR_COMPLEX" *gammaBar_zz,\n"
      "												  	 __global "S_REAL_OR_COMPLEX" *ABar_xx    ,__global "S_REAL_OR_COMPLEX" *ABar_xy    ,__global "S_REAL_OR_COMPLEX" *ABar_xz,\n"
      "													                                             __global "S_REAL_OR_COMPLEX" *ABar_yy    ,__global "S_REAL_OR_COMPLEX" *ABar_yz,\n"
      "												                                                                                         __global "S_REAL_OR_COMPLEX" *ABar_zz)\n"
      OPEN_CL_BEGIN_0_3D
          //compute gammaBar^ab
        COMPUTE__gammaBar_UU

          //compute Abar
        "ABar[gPosition]=∎    gammaBar_UU[0][0]⋅ABar_xx[gPosition]+gammaBar_UU[1][1]⋅ABar_yy[gPosition]+gammaBar_UU[2][2]⋅ABar_zz[gPosition]\n"
        "								  +2*(gammaBar_UU[0][1]⋅ABar_xy[gPosition]+gammaBar_UU[0][2]⋅ABar_xz[gPosition]+gammaBar_UU[1][2]⋅ABar_yz[gPosition])∎;\n"
      OPEN_CL_END,

      //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*compute deviationGammaBar^a via (see @D85 and @D87; implemented for real and complex case)
            deviationGammaBar^a=GammaBar^a-gammaBar^ab*gammaBar^cd*GammaBar_bcd*/
      "__kernel void compute__deviationGammaBar_U(__global "S_RC_VECTOR"       *deviationGammaBar_U,\n"
      "												  	 								__global "S_REAL_OR_COMPLEX" *gammaBar_xx,__global "S_REAL_OR_COMPLEX" *gammaBar_xy,__global "S_REAL_OR_COMPLEX" *gammaBar_xz,\n"
      "													                                  							            __global "S_REAL_OR_COMPLEX" *gammaBar_yy,__global "S_REAL_OR_COMPLEX" *gammaBar_yz,\n"
      "												                                                                 								                      	__global "S_REAL_OR_COMPLEX" *gammaBar_zz,\n"
      "	  						    												__global "S_RC_VECTOR"       *GammaBar_U,\n"
      "																						const "S_VECTOR" i2DA)\n"
      OPEN_CL_BEGIN_S1_3D
          //compute gammaBar^ab
        COMPUTE__gammaBar_UU

          //compute GammaBar^ab_c
        COMPUTE__GammaBar_UUD

          //compute deviationGammaBar^a
        "deviationGammaBar_U[gPosition]"CX"=GammaBar_U[gPosition]"CX"-(GammaBar_UUD[0][0][0]+GammaBar_UUD[0][1][1]+GammaBar_UUD[0][2][2]);\n"
        "deviationGammaBar_U[gPosition]"CY"=GammaBar_U[gPosition]"CY"-(GammaBar_UUD[1][0][0]+GammaBar_UUD[1][1][1]+GammaBar_UUD[1][2][2]);\n"
        "deviationGammaBar_U[gPosition]"CZ"=GammaBar_U[gPosition]"CZ"-(GammaBar_UUD[2][0][0]+GammaBar_UUD[2][1][1]+GammaBar_UUD[2][2][2]);\n"
      OPEN_CL_END,

    #endif //------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    #if EQUATION==_2 || EQUATION==_12_EM  || EQUATION==_12 || (EQUATION==_012 || EQUATION==_C_012) && UPDATE__lambda==0

        /*compute Hamiltonian constraint via (see @D85 and @D87; implemented for real and complex case)
            H=4*e^(-4*B)*(...)-...-e^(-8*B)*(...)   (_2  and _12_EM)
            H=e^(-4*B)*(...)+1./3*K^2-...-lambda    (_12, _012 and 0_C_012)*/
      "__kernel void compute__H(__global   "S_REAL_OR_COMPLEX" *H,\n"
                                #if EQUATION==_012 || EQUATION==_C_012
      "                           __global "S_REAL_OR_COMPLEX" *lambda,\n"
                                #endif
                                #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      "                           __global "S_REAL_OR_COMPLEX" *phi,\n"
                                #endif
                                #if EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      "												 	  __global "S_RC_VECTOR"       *A_D,\n"
                                #endif
                                #if EQUATION==_12_EM
      "												 	  __global "S_VECTOR"          *E_U,\n"
                                #endif
      "                         __global   "S_REAL_OR_COMPLEX" *B,\n"
      "												  __global   "S_REAL_OR_COMPLEX" *gammaBar_xx,__global "S_REAL_OR_COMPLEX" *gammaBar_xy,__global "S_REAL_OR_COMPLEX" *gammaBar_xz,\n"
      "													                                            __global "S_REAL_OR_COMPLEX" *gammaBar_yy,__global "S_REAL_OR_COMPLEX" *gammaBar_yz,\n"
      "												                                                                                        __global "S_REAL_OR_COMPLEX" *gammaBar_zz,\n"
      "                         __global   "S_REAL_OR_COMPLEX" *K,\n"
      "												  __global   "S_REAL_OR_COMPLEX" *ABar_xx    ,__global "S_REAL_OR_COMPLEX" *ABar_xy    ,__global "S_REAL_OR_COMPLEX" *ABar_xz,\n"
      "													                                            __global "S_REAL_OR_COMPLEX" *ABar_yy    ,__global "S_REAL_OR_COMPLEX" *ABar_yz,\n"
      "												                                                                                        __global "S_REAL_OR_COMPLEX" *ABar_zz,\n"
      "	  						    			__global   "S_RC_VECTOR"       *GammaBar_U,\n"
      "											    const "S_REAL" dT,const "S_VECTOR" i2DA,const "S_VECTOR" iDA2)\n"
      OPEN_CL_BEGIN_S12_3D
        #if EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
            //compute d_a A_b
          COMPUTE__d_D__A_D
        #endif

          //compute d_a B
        COMPUTE__d_D__B

          //compute d_ab B
        COMPUTE__d_DD__B

          //compute gammaBar^ab
        COMPUTE__gammaBar_UU

        #if EQUATION==_12_EM
            //compute F^a_b
          COMPUTE__F_UD
        #endif

          //compute ABar^ab
        COMPUTE__ABar_UU

          //compute RBar
        COMPUTE__RBar

          //compute e^(-4*B)
        COMPUTE__eM4B

        #if EQUATION==_12_EM
            //compute e^(-8*B)
          COMPUTE__eM8B
        #endif

          //compute Hamiltonian constraint H
        "H[gPosition]=∎ eM4B⋅( .5*RBar\n"
        "							 	 	    +4*(GammaBar_U[gPosition]"CX"⋅d_D__B[0]+GammaBar_U[gPosition]"CY"⋅d_D__B[1]+GammaBar_U[gPosition]"CZ"⋅d_D__B[2]))\n"
        "							 +K[gPosition]⋅K[gPosition]/3\n"
        "							 -.5*(ABar_xx[gPosition]⋅ABar_UU[0][0]+ABar_yy[gPosition]⋅ABar_UU[1][1]+ABar_zz[gPosition]⋅ABar_UU[2][2])\n"
        "						   -    ABar_xy[gPosition]⋅ABar_UU[0][1]-ABar_xz[gPosition]⋅ABar_UU[0][2]-ABar_yz[gPosition]⋅ABar_UU[1][2]\n"
        "              -4*eM4B⋅(     gammaBar_UU[0][0]⋅(d_DD__B[0][0]+d_D__B[0]⋅d_D__B[0])\n"
        "											  +    gammaBar_UU[1][1]⋅(d_DD__B[1][1]+d_D__B[1]⋅d_D__B[1])\n"
        "											  +    gammaBar_UU[2][2]⋅(d_DD__B[2][2]+d_D__B[2]⋅d_D__B[2])\n"
        "										    +2*( gammaBar_UU[0][1]⋅(d_DD__B[0][1]+d_D__B[0]⋅d_D__B[1])\n"
        "											      +gammaBar_UU[0][2]⋅(d_DD__B[0][2]+d_D__B[0]⋅d_D__B[2])\n"
        "													  +gammaBar_UU[1][2]⋅(d_DD__B[1][2]+d_D__B[1]⋅d_D__B[2])))∎;\n"
        #if EQUATION==_12_EM
          "H[gPosition]+=eM8B*( .5*( F_UD[0][0]*F_UD[0][0]+F_UD[0][1]*F_UD[1][0]+F_UD[0][2]*F_UD[2][0]\n"
          "												  +F_UD[1][0]*F_UD[0][1]+F_UD[1][1]*F_UD[1][1]+F_UD[1][2]*F_UD[2][1]\n"
          "												  +F_UD[2][0]*F_UD[0][2]+F_UD[2][1]*F_UD[1][2]+F_UD[2][2]*F_UD[2][2])\n"
          "							       -    gammaBar_xx[gPosition]*E_U[gPosition].x*E_U[gPosition].x\n"
          "										 -    gammaBar_yy[gPosition]*E_U[gPosition].y*E_U[gPosition].y\n"
          "										 -    gammaBar_zz[gPosition]*E_U[gPosition].z*E_U[gPosition].z\n"
          "									   -2*( gammaBar_xy[gPosition]*E_U[gPosition].x*E_U[gPosition].y\n"
          "												 +gammaBar_xz[gPosition]*E_U[gPosition].x*E_U[gPosition].z\n"
          "												 +gammaBar_yz[gPosition]*E_U[gPosition].y*E_U[gPosition].z));\n"
        #endif
        #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
            //compute e^(-6*B)
          COMPUTE__eM6B

          "H[gPosition]+=∎ eM4B⋅( 2*(GammaBar_U[gPosition]"CX"⋅A_D[gPosition]"CX"+GammaBar_U[gPosition]"CY"⋅A_D[gPosition]"CY"+GammaBar_U[gPosition]"CZ"⋅A_D[gPosition]"CZ")\n"
          "                      -gammaBar_UU[0][0]⋅(2*d_D__A_D[0][0]								  +A_D[gPosition]"CX"⋅(4*d_D__B[0]+A_D[gPosition]"CX"))\n"
          "									 		 -gammaBar_UU[1][1]⋅(2*d_D__A_D[1][1]								  +A_D[gPosition]"CY"⋅(4*d_D__B[1]+A_D[gPosition]"CY"))\n"
          "									 		 -gammaBar_UU[2][2]⋅(2*d_D__A_D[2][2]								  +A_D[gPosition]"CZ"⋅(4*d_D__B[2]+A_D[gPosition]"CZ"))\n"
          "									 		 -gammaBar_UU[0][1]⋅(2*(d_D__A_D[0][1]+d_D__A_D[1][0])+A_D[gPosition]"CX"⋅(4*d_D__B[1]+A_D[gPosition]"CY")+A_D[gPosition]"CY"⋅(4*d_D__B[0]+A_D[gPosition]"CX"))\n"
          "											 -gammaBar_UU[0][2]⋅(2*(d_D__A_D[0][2]+d_D__A_D[2][0])+A_D[gPosition]"CX"⋅(4*d_D__B[2]+A_D[gPosition]"CZ")+A_D[gPosition]"CZ"⋅(4*d_D__B[0]+A_D[gPosition]"CX"))\n"
          "											 -gammaBar_UU[1][2]⋅(2*(d_D__A_D[1][2]+d_D__A_D[2][1])+A_D[gPosition]"CY"⋅(4*d_D__B[2]+A_D[gPosition]"CZ")+A_D[gPosition]"CZ"⋅(4*d_D__B[1]+A_D[gPosition]"CY")))\n"
          "							  +phi[gPosition]⋅eM6B⋅(3*eM6B⋅phi[gPosition]+2*K[gPosition])∎;\n"
        #endif
        #if EQUATION==_012 || EQUATION==_C_012
          "H[gPosition]-=lambda[gPosition];\n"
        #endif
      OPEN_CL_END,

    #endif //------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    #if EQUATION==_2 || EQUATION==_12_EM || (EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012) && UPDATE__E_U==0

        /*compute momentum constraint via (see @D85 and (@E51.1); implemented for real and complex case)
            H_a=gammaBar^bc*(...)-2./3*grad_a K+...-2*e^(-6*B)*F_ab*E^b
            H_a=gammaBar^bc*(...)-2./3*grad_a K+...-e^(-2*B)*gammaBar_ab*E^b+2*(...)*/
      "__kernel void compute__H_D(__global   "S_RC_VECTOR"       *H_D,\n"
                                  #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      "                           __global   "S_REAL_OR_COMPLEX" *phi,\n"
                                  #endif
                                  #if EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      "												 	    __global "S_RC_VECTOR"       *A_D,\n"
      "												 	    __global "S_RC_VECTOR"       *E_U,\n"
                                  #endif
      "                           __global   "S_REAL_OR_COMPLEX" *B,\n"
      "												    __global   "S_REAL_OR_COMPLEX" *gammaBar_xx,__global "S_REAL_OR_COMPLEX" *gammaBar_xy,__global "S_REAL_OR_COMPLEX" *gammaBar_xz,\n"
      "													                                              __global "S_REAL_OR_COMPLEX" *gammaBar_yy,__global "S_REAL_OR_COMPLEX" *gammaBar_yz,\n"
      "												                                                                                          __global "S_REAL_OR_COMPLEX" *gammaBar_zz,\n"
      "                           __global   "S_REAL_OR_COMPLEX" *K,\n"
      "												    __global   "S_REAL_OR_COMPLEX" *ABar_xx    ,__global "S_REAL_OR_COMPLEX" *ABar_xy    ,__global "S_REAL_OR_COMPLEX" *ABar_xz,\n"
      "													                                              __global "S_REAL_OR_COMPLEX" *ABar_yy    ,__global "S_REAL_OR_COMPLEX" *ABar_yz,\n"
      "												                                                                                          __global "S_REAL_OR_COMPLEX" *ABar_zz,\n"
      "	  						    			  __global   "S_RC_VECTOR"       *GammaBar_U,\n"
      "											      const "S_REAL" dT,const "S_VECTOR" i2DA)\n"
      OPEN_CL_BEGIN_S1_3D
        #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
            //compute d_a phi
          COMPUTE__d_D__phi
        #endif

        #if EQUATION==_12_EM
            //compute d_a A_b
          COMPUTE__d_D__A_D
        #endif

          //compute d_a B
        COMPUTE__d_D__B

          //compute d_a K
        COMPUTE__d_D__K

          //compute d_a ABar_bc
        COMPUTE__d_D__ABar_DD

          //compute gammaBar^ab
        COMPUTE__gammaBar_UU

        #if EQUATION==_12_EM
            //compute F_ab
          COMPUTE__F_DD
        #endif

          //compute GammaBar_abc
        COMPUTE__GammaBar_DDD

          //compute ABar^ab
        COMPUTE__ABar_UU

        #if EQUATION==_12_EM
            //compute 2*e^(-6*B)
          S_REAL" f2EM6B=2*exp(-6*B[gPosition]);\n"
        #endif

        #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
            //compute e^(-2*B)
          COMPUTE__eM2B

            //compute e^(-6*B)
          S_REAL_OR_COMPLEX" eM6B=∎eM2B⋅eM2B⋅eM2B∎;\n"
        #endif

          //compute momentum constraint H_a
        "H_D[gPosition]"CX"=∎ gammaBar_UU[0][0]⋅d_D__ABar_DD[0][0][0]+gammaBar_UU[1][1]⋅d_D__ABar_DD[1][1][0]+gammaBar_UU[2][2]⋅d_D__ABar_DD[2][2][0]\n"
        "				 					   +gammaBar_UU[0][1]⋅(d_D__ABar_DD[0][1][0]+d_D__ABar_DD[1][0][0])\n"
        "				 					   +gammaBar_UU[0][2]⋅(d_D__ABar_DD[0][2][0]+d_D__ABar_DD[2][0][0])\n"
        "				 					   +gammaBar_UU[1][2]⋅(d_D__ABar_DD[1][2][0]+d_D__ABar_DD[2][1][0])\n"
        "        					   -ABar_UU[0][0]⋅GammaBar_DDD[0][0][0]-ABar_UU[1][1]⋅GammaBar_DDD[1][1][0]-ABar_UU[2][2]⋅GammaBar_DDD[2][2][0]\n"
        "        					   -ABar_UU[0][1]⋅(GammaBar_DDD[0][1][0]+GammaBar_DDD[1][0][0])\n"
        "				 					   -ABar_UU[0][2]⋅(GammaBar_DDD[0][2][0]+GammaBar_DDD[2][0][0])\n"
        "				 					   -ABar_UU[1][2]⋅(GammaBar_DDD[1][2][0]+GammaBar_DDD[2][1][0])\n"
        "				 					   -GammaBar_U[gPosition]"CX"⋅ABar_xx[gPosition]-GammaBar_U[gPosition]"CY"⋅ABar_xy[gPosition]-GammaBar_U[gPosition]"CZ"⋅ABar_xz[gPosition]\n"
        "				 					   -2./3*d_D__K[0]\n"
        "				 					   +6*(ABar_DU[0][0]⋅d_D__B[0]+ABar_DU[0][1]⋅d_D__B[1]+ABar_DU[0][2]⋅d_D__B[2])∎;\n"
        "H_D[gPosition]"CY"=∎ gammaBar_UU[0][0]⋅d_D__ABar_DD[0][0][1]+gammaBar_UU[1][1]⋅d_D__ABar_DD[1][1][1]+gammaBar_UU[2][2]⋅d_D__ABar_DD[2][2][1]\n"
        "				 					   +gammaBar_UU[0][1]⋅(d_D__ABar_DD[0][1][1]+d_D__ABar_DD[1][0][1])\n"
        "				 					   +gammaBar_UU[0][2]⋅(d_D__ABar_DD[0][2][1]+d_D__ABar_DD[2][0][1])\n"
        "				 					   +gammaBar_UU[1][2]⋅(d_D__ABar_DD[1][2][1]+d_D__ABar_DD[2][1][1])\n"
        "       				     -ABar_UU[0][0]⋅GammaBar_DDD[0][0][1]-ABar_UU[1][1]⋅GammaBar_DDD[1][1][1]-ABar_UU[2][2]⋅GammaBar_DDD[2][2][1]\n"
        "					           -ABar_UU[0][1]⋅(GammaBar_DDD[0][1][1]+GammaBar_DDD[1][0][1])\n"
        "									   -ABar_UU[0][2]⋅(GammaBar_DDD[0][2][1]+GammaBar_DDD[2][0][1])\n"
        "				 					   -ABar_UU[1][2]⋅(GammaBar_DDD[1][2][1]+GammaBar_DDD[2][1][1])\n"
        "				 					   -GammaBar_U[gPosition]"CX"⋅ABar_xy[gPosition]-GammaBar_U[gPosition]"CY"⋅ABar_yy[gPosition]-GammaBar_U[gPosition]"CZ"⋅ABar_yz[gPosition]\n"
        "				 					   -2./3*d_D__K[1]\n"
        "				 					   +6*(ABar_DU[1][0]⋅d_D__B[0]+ABar_DU[1][1]⋅d_D__B[1]+ABar_DU[1][2]⋅d_D__B[2])∎;\n"
        "H_D[gPosition]"CZ"=∎ gammaBar_UU[0][0]⋅d_D__ABar_DD[0][0][2]+gammaBar_UU[1][1]⋅d_D__ABar_DD[1][1][2]+gammaBar_UU[2][2]⋅d_D__ABar_DD[2][2][2]\n"
        "				 					   +gammaBar_UU[0][1]⋅(d_D__ABar_DD[0][1][2]+d_D__ABar_DD[1][0][2])\n"
        "				 					   +gammaBar_UU[0][2]⋅(d_D__ABar_DD[0][2][2]+d_D__ABar_DD[2][0][2])\n"
        "				 					   +gammaBar_UU[1][2]⋅(d_D__ABar_DD[1][2][2]+d_D__ABar_DD[2][1][2])\n"
        "        					   -ABar_UU[0][0]⋅GammaBar_DDD[0][0][2]-ABar_UU[1][1]⋅GammaBar_DDD[1][1][2]-ABar_UU[2][2]⋅GammaBar_DDD[2][2][2]\n"
        "        					   -ABar_UU[0][1]⋅(GammaBar_DDD[0][1][2]+GammaBar_DDD[1][0][2])\n"
        "				 					   -ABar_UU[0][2]⋅(GammaBar_DDD[0][2][2]+GammaBar_DDD[2][0][2])\n"
        "				 					   -ABar_UU[1][2]⋅(GammaBar_DDD[1][2][2]+GammaBar_DDD[2][1][2])\n"
        "				 					   -GammaBar_U[gPosition]"CX"⋅ABar_xz[gPosition]-GammaBar_U[gPosition]"CY"⋅ABar_yz[gPosition]-GammaBar_U[gPosition]"CZ"⋅ABar_zz[gPosition]\n"
        "				 					   -2./3*d_D__K[2]\n"
        "				 					   +6*(ABar_DU[2][0]⋅d_D__B[0]+ABar_DU[2][1]⋅d_D__B[1]+ABar_DU[2][2]⋅d_D__B[2])∎;\n"
        #if EQUATION==_12_EM
          "H_D[gPosition].x+=-f2EM6B*(                            F_DD[0][1]*E_U[gPosition].y+F_DD[0][2]*E_U[gPosition].z);\n"
          "H_D[gPosition].y+=-f2EM6B*(F_DD[1][0]*E_U[gPosition].x                            +F_DD[1][2]*E_U[gPosition].z);\n"
          "H_D[gPosition].z+=-f2EM6B*(F_DD[2][0]*E_U[gPosition].x+F_DD[2][1]*E_U[gPosition].y                            );\n"
        #endif
        #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
          "H_D[gPosition]"CX"-=∎ eM2B⋅(gammaBar_xx[gPosition]⋅E_U[gPosition]"CX"+gammaBar_xy[gPosition]⋅E_U[gPosition]"CY"+gammaBar_xz[gPosition]⋅E_U[gPosition]"CZ")\n"
          "									    -2*( eM6B⋅(phi[gPosition]⋅(A_D[gPosition]"CX"+6*d_D__B[0])-d_D__phi[0])\n"
          "									        +ABar_DU[0][0]⋅A_D[gPosition]"CX"+ABar_DU[0][1]⋅A_D[gPosition]"CY"+ABar_DU[0][2]⋅A_D[gPosition]"CZ"\n"
          "											    +K[gPosition]/3⋅A_D[gPosition]"CX")∎;\n"
          "H_D[gPosition]"CY"-=∎ eM2B⋅(gammaBar_xy[gPosition]⋅E_U[gPosition]"CX"+gammaBar_yy[gPosition]⋅E_U[gPosition]"CY"+gammaBar_yz[gPosition]⋅E_U[gPosition]"CZ")\n"
          "									    -2*( eM6B⋅(phi[gPosition]⋅(A_D[gPosition]"CY"+6*d_D__B[1])-d_D__phi[1])\n"
          "									        +ABar_DU[1][0]⋅A_D[gPosition]"CX"+ABar_DU[1][1]⋅A_D[gPosition]"CY"+ABar_DU[1][2]⋅A_D[gPosition]"CZ"\n"
          "											    +K[gPosition]/3⋅A_D[gPosition]"CY")∎;\n"
          "H_D[gPosition]"CZ"-=∎ eM2B⋅(gammaBar_xz[gPosition]⋅E_U[gPosition]"CX"+gammaBar_yz[gPosition]⋅E_U[gPosition]"CY"+gammaBar_zz[gPosition]⋅E_U[gPosition]"CZ")\n"
          "									    -2*( eM6B⋅(phi[gPosition]⋅(A_D[gPosition]"CZ"+6*d_D__B[2])-d_D__phi[2])\n"
          "									        +ABar_DU[2][0]⋅A_D[gPosition]"CX"+ABar_DU[2][1]⋅A_D[gPosition]"CY"+ABar_DU[2][2]⋅A_D[gPosition]"CZ"\n"
          "											    +K[gPosition]/3⋅A_D[gPosition]"CZ")∎;\n"
        #endif
      OPEN_CL_END,

    #endif //------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    #if EQUATION==_3

        /*compute (see (@F19.1))
            grad_a E^Aa_initial+epsilon^ABC*B^B_a*E^Ca*/
      "__kernel void compute__constraint_U(__global "S_VECTOR" *constraint_U,\n"
      " 																	 __global "S_VECTOR" *B1_D,__global "S_VECTOR" *B2_D,__global "S_VECTOR" *B3_D,\n"
      " 																	 __global "S_VECTOR" *E1_U,__global "S_VECTOR" *E2_U,__global "S_VECTOR" *E3_U,\n"
      "																		 const "S_VECTOR" i2DA)\n"
      OPEN_CL_BEGIN_S1_3D
        #if RADIATION_BOUNDARY
          "if (gX>1 && gY>1 && gZ>1 && gX<sizeX-2 && gY<sizeY-2 && gZ<sizeZ-2)\n"
          "{\n"
        #endif
        "constraint_U[gPosition].x= "d_x("E1_U",".x")"+"d_y("E1_U",".y")"+"d_z("E1_U",".z")"\n"
        "													 + B2_D[gPosition].x*E3_U[gPosition].x+B2_D[gPosition].y*E3_U[gPosition].y+B2_D[gPosition].z*E3_U[gPosition].z\n"
        "													 -(B3_D[gPosition].x*E2_U[gPosition].x+B3_D[gPosition].y*E2_U[gPosition].y+B3_D[gPosition].z*E2_U[gPosition].z);\n"
        "constraint_U[gPosition].y= "d_x("E2_U",".x")"+"d_y("E2_U",".y")"+"d_z("E2_U",".z")"\n"
        "													 + B3_D[gPosition].x*E1_U[gPosition].x+B3_D[gPosition].y*E1_U[gPosition].y+B3_D[gPosition].z*E1_U[gPosition].z\n"
        "													 -(B1_D[gPosition].x*E3_U[gPosition].x+B1_D[gPosition].y*E3_U[gPosition].y+B1_D[gPosition].z*E3_U[gPosition].z);\n"
        "constraint_U[gPosition].z= "d_x("E3_U",".x")"+"d_y("E3_U",".y")"+"d_z("E3_U",".z")"\n"
        "													 + B1_D[gPosition].x*E2_U[gPosition].x+B1_D[gPosition].y*E2_U[gPosition].y+B1_D[gPosition].z*E2_U[gPosition].z\n"
        "													 -(B2_D[gPosition].x*E1_U[gPosition].x+B2_D[gPosition].y*E1_U[gPosition].y+B2_D[gPosition].z*E1_U[gPosition].z);\n"
        #if RADIATION_BOUNDARY
          "}\n"
          "else constraint_U[gPosition].xyz=0;\n"
        #endif
      OPEN_CL_END,

    #endif //##########################################################################################################################################################################################
    #if EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG

        //compute blur of fabs(phi)
      "__kernel void compute__blur(__global "S_REAL" *blur,__global "S_REAL_OR_COMPLEX" *phi,const "S_REAL_OR_COMPLEX" infinity__phi)\n"
      OPEN_CL_BEGIN_0_3D
        #if EQUATION!=_012_C_KG
          "blur[gPosition]="QUOTE_VALUE(FACTOR_BLUR)"*blur[gPosition]+(1-"QUOTE_VALUE(FACTOR_BLUR)")*fabs(phi[gPosition]-infinity__phi);\n"
        #else
          "blur[gPosition]="QUOTE_VALUE(FACTOR_BLUR)"*blur[gPosition]+(1-"QUOTE_VALUE(FACTOR_BLUR)")*fabs( sqrt(phi[gPosition].x*phi[gPosition].x+phi[gPosition].y*phi[gPosition].y)\n"
          "																																																-sqrt( infinity__phi.x* infinity__phi.x+ infinity__phi.y* infinity__phi.y));\n"
        #endif
      OPEN_CL_END,

    #endif
  #elif CARRIER==2 //##################################################################################################################################################################################
    #if EQUATION<=1

        /*compute moment from counter
            moment(x)=counter*(normalization constant such that integral of 0th moment rho becomes unity)*/
      "__kernel void compute__momentFromCounter(__global "S_REAL" *moment,__global long *counter)\n"
      OPEN_CL_BEGIN_0_1D
          //ancillary computations
        S_REAL" dX           ="QUOTE_VALUE(WIDTH)"/("QUOTE_VALUE(XS)"-1.),\n"
        "       normalization=1/(dX*"QUOTE_VALUE(PARTICLES)"*1000000);\n" //the 1000000 is required, because we want a .000001-accuracy for the 1st and 2nd moments

          //compute moment
        "moment[gPosition]=normalization*counter[gPosition];\n"
      OPEN_CL_END,

    #endif //##########################################################################################################################################################################################
    #if EQUATION==0

        /*compute rho (see (@G46.1))
            rho=psi_r^2+psi_i^2*/
      "__kernel void compute__rho__from__psi(__global "S_REAL" *rho,__global "S_REAL" *psiR,__global "S_REAL" *psiI)\n"
      OPEN_CL_BEGIN_0_1D
        "rho[gPosition]=psiR[gPosition]*psiR[gPosition]+psiI[gPosition]*psiI[gPosition];\n"
      OPEN_CL_END,

      //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*compute V (see (@G46.1))
            V=psi_r*d_x psi_i-psi_i*d_x psi_r*/
      "__kernel void compute__V__from__psi(__global "S_REAL" *V,__global "S_REAL" *psiR,__global "S_REAL" *psiI,const "S_REAL" i2DA)\n"
      OPEN_CL_BEGIN_S1_1D
        "V[gPosition]=psiR[gPosition]*"d_x("psiI","")"-psiI[gPosition]*"d_x("psiR","")";\n"
      OPEN_CL_END,

      //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*compute counter of rho via (usually the output argument is at the first position, but here we have to put the input argument first, because we use its dimensions)
            counter(x)=number of particles in [x-dX,x+dX]*/
      "__kernel void compute__rho__counterFromParticles(__global "S_VECTOR" *x,__global long *counter)\n"
      OPEN_CL_BEGIN_0_1D
          //ancillary computations
        S_REAL" limit="QUOTE_VALUE(WIDTH)"*(1+1/("QUOTE_VALUE(XS)"-1.))/2;\n"
        S_INT"  gP   =.5*(1+x[gPosition].x/limit)*"QUOTE_VALUE(XS)";\n"

          //increase counter
        "atomic_add(&counter[gP],1000000);\n"
      OPEN_CL_END,

      //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*compute counter of V via (usually the output argument is at the first position, but here we have to put the input argument first, because we use its dimensions)
            counter(x)=(number of particles in [x-dX,x+dX])*<v>*/
      "__kernel void compute__V__counterFromParticles(__global "S_VECTOR" *x,__global long *counter,__global "S_REAL" *v)\n"
      OPEN_CL_BEGIN_0_1D
          //ancillary computations
        S_REAL" limit="QUOTE_VALUE(WIDTH)"*(1+1/("QUOTE_VALUE(XS)"-1.))/2;\n"
        S_INT"  gP   =.5*(1+x[gPosition].x/limit)*"QUOTE_VALUE(XS)";\n"

          //increase counter
        "atomic_add(&counter[gP],v[gPosition]*1000000);\n"
      OPEN_CL_END,

      //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*compute counter of V2 via (usually the output argument is at the first position, but here we have to put the input argument first, because we use its dimensions)
            counter(x)=(number of particles in [x-dX,x+dX])*<v^2>*/
      "__kernel void compute__V2__counterFromParticles(__global "S_VECTOR" *x,__global long *counter,__global "S_REAL" *v)\n"
      OPEN_CL_BEGIN_0_1D
          //ancillary computations
        S_REAL" limit="QUOTE_VALUE(WIDTH)"*(1+1/("QUOTE_VALUE(XS)"-1.))/2;\n"
        S_INT"  gP   =.5*(1+x[gPosition].x/limit)*"QUOTE_VALUE(XS)";\n"

          //increase counter
        "atomic_add(&counter[gP],v[gPosition]*v[gPosition]*1000000);\n"
      OPEN_CL_END,

      //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*compute V2 (see (@G04.1))
            V2=((d_x rho)^2/rho-d_xx rho)/4+V*V/rho*/
      "__kernel void compute__V2(__global "S_REAL" *V2,__global "S_REAL" *rho,__global "S_REAL" *V,const "S_REAL" i2DA,const "S_REAL" iDA2)\n"
      OPEN_CL_BEGIN_S12_1D
        "V2[gPosition]=-.25*"d_xx("rho","")"+(.25*"d_x("rho","")"*"d_x("rho","")"+V[gPosition]*V[gPosition])/rho[gPosition];\n"
      OPEN_CL_END,

    #endif //##########################################################################################################################################################################################
    #if EQUATION==1

        /*compute counter of rho via (usually the output argument is at the first position, but here we have to put the input argument first, because we use its dimensions)
            counter(x)=number of particles in [x-dX,x+dX]*/
      "__kernel void compute__rho__counterFromParticles(__global "S_VECTOR" *x,__global long *counter)\n"
      OPEN_CL_BEGIN_0_1D
          //ancillary computations
        S_REAL" limit="QUOTE_VALUE(WIDTH)"*(1+1/("QUOTE_VALUE(XS)"-1.))/2;\n"
        S_INT"  gP   =.5*(1+x[gPosition].x/limit)*"QUOTE_VALUE(XS)";\n"

          //increase counter
        "if (gP>=0 && gP<"QUOTE_VALUE(XS)") atomic_add(&counter[gP],1000000);\n"
      OPEN_CL_END,

      //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        /*compute V
            V=v_0+v_1*x+.5*v_2*x^2*/
      "__kernel void compute__V(__global "S_REAL" *V,const "S_REAL" v_0,const "S_REAL" v_1,const "S_REAL" v_2,const "S_REAL" i2DA)\n"
      OPEN_CL_BEGIN_0_1D
          //compute x
        S_REAL" x=(gPosition+1-("QUOTE_VALUE(XS)"+1)/2.)*.5/i2DA;\n"

          //compute V
        "V[gPosition]=v_0+v_1*x+.5*v_2*x*x;\n"
      OPEN_CL_END,

    #endif
  #endif
};
const char **tVariables::source(DWORD &kernels) {kernels=sizeof(variableSource)/8; return variableSource;}

//#####################################################################################################################################################################################################

  //initial configuration
void initialConfiguration()
{
  /*CONSTRAINT VIOLATIONS
      Restricing ourselves to
        A_a_initial        =0
        E^a_initial        =0
        gammaBar_ab_initial=diag(1,1,1)   (except if gravitational waves are present)
        K_initial          =0
        ABar_ab_initial    =0
      below, we maximally get the constraint violations mentioned at the beginning of directComputations(...).*/

  #if CARRIER==0
    #if EQUATION==0
      #pragma omp parallel for
      F_P
      {
          //x_initial
        COUT_P("x^a = random")
        COUT_P("x^w = 1")
        variables->x[p].x=randomX(0,50);
        variables->x[p].y=randomY();
        variables->x[p].z=randomZ();
        variables->x[p].w=1;

          //v_initial
        COUT_P("v^a = const * x^a")
        variables->v[p].x=.23*variables->x[p].x;
        variables->v[p].y=.23*variables->x[p].y;
        variables->v[p].z=.23*variables->x[p].z;
      }
    #else
      static bool first=true;
      #pragma omp parallel for
      F_P
      {
          //x_initial
        COUT_P("x^a = random")
        COUT_P("x^w = 1")
        variables->x[p].x=randomX(0,50);
        variables->x[p].y=randomY();
        variables->x[p].z=randomZ();
        variables->x[p].w=1;

          //v_initial
        COUT_P("v^a = 0")
        variables->v[p].x=0;
        variables->v[p].y=0;
        variables->v[p].z=0;
      }

        //allows testing a single hydrogen atom for PARTICLES=2
      if (PARTICLES==2)
      {
        COUT("overwrite x^a with hydrogen atom")
        variables->x[0].x=0;
        variables->x[0].y=0;
        variables->x[0].z=0;
        variables->x[1].x=0;
        variables->x[1].y=0;
        variables->x[1].z=100;
      }
    #endif
  #elif CARRIER==1
    #if EQUATION==_51
      #pragma omp parallel for
      F_GRID
      {
          //phi_0r_initial
        variables->psiR[0][gZ][gY][gX]=EXP(1e0,-.0004*R2_N);
        COUT_GRID_EXPONENTIALS("psi_0r      = ","")

          //phi_0i_initial
        variables->psiI[0][gZ][gY][gX]=EXP(1e0,-.0008*R2_N);
        COUT_GRID_EXPONENTIALS("psi_0i      = ","")

        #if PARTICLES>=2
            //phi_1r_initial
          variables->psiR[1][gZ][gY][gX]=EXP(1e0,-.0004*R2_P);
          COUT_GRID_EXPONENTIALS("psi_1r      = ","")

            //phi_1i_initial
          variables->psiI[1][gZ][gY][gX]=EXP(1e0,-.0008*R2_P);
          COUT_GRID_EXPONENTIALS("psi_1i      = ","")
        #endif

        #if PARTICLES>=3
            //phi_1r_initial
          variables->psiR[2][gZ][gY][gX]=EXP(1e-4,-.0004*R2);
          COUT_GRID_EXPONENTIALS("psi_2r      = ","")

            //phi_1i_initial
          variables->psiI[2][gZ][gY][gX]=EXP(1e-4,-.0008*R2);
          COUT_GRID_EXPONENTIALS("psi_2i      = ","")
        #endif

        F_P
        {
            //d_t psi_r
          variables->d_t__psiR[p][gZ][gY][gX]=0;

            //d_t psi_i
          variables->d_t__psiI[p][gZ][gY][gX]=0;
        }
        COUT_GRID             ("d_t__psi_pr = 0")
        COUT_GRID             ("d_t__psi_ir = 0")
      }
    #endif
    #if EQUATION==_1 || EQUATION==_01 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_012 || EQUATION==_C_012 || EQUATION==_51
      #pragma omp parallel for
      F_GRID
      {
          //phi_initial
        variables->phi[gZ][gY][gX]=
                                   #ifndef USE_IMAGINARY_PART
                                     INFINITY__phi
                                   #else
                                     COMPLEX(INFINITY__phi)
                                   #endif
                                   #if EQUATION==_1
                                     +EXP(2.1,-.0008*R2)
                                   #elif (EQUATION==_012 || EQUATION==_C_012) && INITIAL_METRIC<=2
                                     +EXP(4e-5,-.0001*R2)		 																															 					 						   												          //----
                                   #elif (EQUATION==_012 || EQUATION==_C_012) && INITIAL_METRIC>=3																								 					 			  						    //    |
                                     +EXP(3e-4,-.0008*R2_P2)		 																															 					 						   													    //----
                                   #else																																																							 													    //    |
                                     +0.												 																															 					 						     											      //----
                                   #endif																																														 									 													    //    |
                                   #if EQUATION==_012_C_KG                                                                                                                          //    |
                                     *COMPLEX(1,0)                                                                                                                                  //    |
                                   #elif EQUATION==_C_012                                                                                                                           //    |
                                     *COMPLEX(0,1)                                                                                                                                  //    |
                                   #endif                                                                                                                                           //    |
                                   ;                                                                                                                                                //    |
        COUT_GRID_EXPONENTIALS("phi         = ",QUOTE_VALUE((INFINITY__phi)))																													 									 														//    |
                                                                                                                                                                                    //    |
          //A_a_initial																																							 																 									 															//    |
        variables->A_D[gZ][gY][gX].x=0;																																							 								 									 															//    |
        variables->A_D[gZ][gY][gX].y=0;																																							 								 									 															//    |
        variables->A_D[gZ][gY][gX].z=																																							 									 									 															//    |
                                     #if EQUATION==_1																																							   									 															//    |
                                       -EXP(.29,-.0006*R2);																																					 									 															//    |
                                     #elif EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_012 || EQUATION==_C_012 || EQUATION==_51													//    |
                                       0;																																							 							 									 															//--------
                                     #elif INITIAL_METRIC<=2																																				 									 															//    |   |
                                       EXP(5e-3,-.0001*R2);		    																																	 								 														  	//--------
                                     #else																																							 						 									 															//    |   |
                                       EXP(4e-3,-.0006*R2_P2);		    																																	 							 															//--------
                                     #endif																																							 						 									 														  //    |   |
        #if EQUATION==_012_C_KG || EQUATION==_C_012																																																														  	  //    |   |
          variables->A_D[gZ][gY][gX].s4=0;																																							 								 									 											    //    |   |
          variables->A_D[gZ][gY][gX].s5=0;																																							 								 									 											    //    |   |
          variables->A_D[gZ][gY][gX].s6=0;																																							 									 									 										    //    |   |
        #endif                                                                                                                                                                      //    |   |
        COUT_GRID             ("A_x         = 0")																																																																		//    |   |
        COUT_GRID             ("A_y         = 0")																																																																		//    |   |
        COUT_GRID_EXPONENTIALS("A_z         = ","")	  																																																														  //    |   |
                                                                                                                                                                                    //    |   |
          //E^a_initial (computed automatically for _12, _012 and _C_012 if UPDATE__E_U==1)																   									               												//    |   |
        #if EQUATION==_1 || EQUATION==_12_EM || EQUATION==_51																	 									 									 										 															//    |   |
            /*Due to (@D53.1), where we set the lambda present there to zero, @D85 and (@M48.0.5), the initial constraint of electromagnetism		 									                  //    |   |
                grad_a E^a_initial=0																																							 										 								 															//    |   |
              has to be obeyed.*/																																																											 															//    |   |
          COUT_GRID("E^a         = 0")	  																																																																					//    |   |
          COUT_GRID("  ^obeys Gauss constraint")																																																																		//    |   |
          variables->E_U[gZ][gY][gX].x=0; //CARE FOR CONSTRAINT															 																				 									 															//    |   |
          variables->E_U[gZ][gY][gX].y=0; //CARE FOR CONSTRAINT 														 																				 									 															//    |   |
          variables->E_U[gZ][gY][gX].z=0; //CARE FOR CONSTRAINT 				  									 																				 									 															//    |   |
        #elif EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG            			 									 																						 															//    |   |
            //due to (@L54.1) and (@L56.1), no constraint on E^a is required for electromatter 																				 															                //    |   |
          COUT_GRID("E^a         = 0")	  																																																																					//    |   |
          variables->E_U[gZ][gY][gX].x=0;															 																				 									 																										//    |   |
          variables->E_U[gZ][gY][gX].y=0; 														 																				 									 																										//    |   |
          variables->E_U[gZ][gY][gX].z=0; 				  									 																				 									 																										//    |   |
          #if EQUATION==_012_C_KG																																																																									  //    |   |
            variables->E_U[gZ][gY][gX].s4=0;															 																				 									 																				  		  //    |   |
            variables->E_U[gZ][gY][gX].s5=0; 														 																				 									 																						  	  //    |   |
            variables->E_U[gZ][gY][gX].s6=0; 				  									 																				 									 																							    //    |   |
          #endif                																																																																									  //    |   |
        #elif (EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012) && UPDATE__E_U==0			 																					 																								//    |   |
            /*Due to @D87, the initial constraint																																									   														                    //    |   |
                E^a=2*(phi*A_a-grad_a phi)+K*A_a/3																																				   													 															//    |   |
              has to be obeyed (the cases EQUATION==_12, EQUATION==_012 and EQUATION==_C_012 require g_{alpha,beta}=eta_{alpha,beta}).*/						   															//    |   |
          }																																																																						 															//    |   |
          #pragma omp parallel for																																															 											 															//    |   |
          F_GRID{																																															 																				 															//    |   |
          COUT_GRID("E^a         = 2*(phi*A_a-grad_a phi)+K*A_a/3")															              																																	 		//    |   |
          #if EQUATION!=_C_012													              																																	 		                                        //    |   |
            variables->E_U[gZ][gY][gX].x= 2*( variables->phi[gZ][gY][gX]*variables->A_D[gZ][gY][gX].x				 																				     													  //<-------
                                             -(variables->phi[gZ][gY][r(gX+1,XS)]-variables->phi[gZ][gY][r(gX-1,XS)])*I_2_D_A.x)				 								 														//<---    |
                                         +INFINITY__K*variables->A_D[gZ][gY][gX].x/3;                                                                                               //<-------
            variables->E_U[gZ][gY][gX].y= 2*( variables->phi[gZ][gY][gX]*variables->A_D[gZ][gY][gX].y				 																				     														//<-------
                                             -(variables->phi[gZ][r(gY+1,YS)][gX]-variables->phi[gZ][r(gY-1,YS)][gX])*I_2_D_A.y)				 								 													  //<---    |
                                         +INFINITY__K*variables->A_D[gZ][gY][gX].y/3;                                                                                               //<-------
            variables->E_U[gZ][gY][gX].z= 2*( variables->phi[gZ][gY][gX]*variables->A_D[gZ][gY][gX].z				 																				     														//<-------
                                             -(variables->phi[r(gZ+1,ZS)][gY][gX]-variables->phi[r(gZ-1,ZS)][gY][gX])*I_2_D_A.z)				 								 													  //<---    |
                                         +INFINITY__K*variables->A_D[gZ][gY][gX].z/3;                                                                                               //<-------
          #else                                                                                                                                                                     //    |   |
            COMPLEX K   =COMPLEX(INFINITY__K);                                                                                                                                      //    |   |
            REAL K_r    =K.real(),                                                                                                                                                  //    |   |
                 K_i    =K.imag(),                                                                                                                                                  //    |   |
                 phi_r  =variables->phi[gZ][gY][gX].real(),                                                                                                                         //    |   |
                 phi_i  =variables->phi[gZ][gY][gX].imag(),                                                                                                                         //    |   |
                 A_a_x_r=variables->A_D[gZ][gY][gX].x,                                                                                                                              //    |   |
                 A_a_y_r=variables->A_D[gZ][gY][gX].y,                                                                                                                              //    |   |
                 A_a_z_r=variables->A_D[gZ][gY][gX].z,                                                                                                                              //    |   |
                 A_a_x_i=variables->A_D[gZ][gY][gX].s4,                                                                                                                             //    |   |
                 A_a_y_i=variables->A_D[gZ][gY][gX].s5,                                                                                                                             //    |   |
                 A_a_z_i=variables->A_D[gZ][gY][gX].s6;                                                                                                                             //    |   |
            variables->E_U[gZ][gY][gX].x = 2*( phi_r*A_a_x_r-phi_i*A_a_x_i				 																				     													                            //<-------
                                              -(variables->phi[gZ][gY][r(gX+1,XS)].real()-variables->phi[gZ][gY][r(gX-1,XS)].real())*I_2_D_A.x)				 								 							//<---    |
                                          +(K_r*A_a_x_r-K_i*A_a_x_i)/3;                                                                                                             //<-------
            variables->E_U[gZ][gY][gX].y = 2*( phi_r*A_a_y_r-phi_i*A_a_y_i				 																				     													                            //<-------
                                              -(variables->phi[gZ][r(gY+1,YS)][gX].real()-variables->phi[gZ][r(gY-1,YS)][gX].real())*I_2_D_A.y)				 								 							//<---    |
                                          +(K_r*A_a_y_r-K_i*A_a_y_i)/3;                                                                                                             //<-------
            variables->E_U[gZ][gY][gX].z = 2*( phi_r*A_a_z_r-phi_i*A_a_z_i				 																				     													                            //<-------
                                              -(variables->phi[r(gZ+1,ZS)][gY][gX].real()-variables->phi[r(gZ-1,ZS)][gY][gX].real())*I_2_D_A.z)				 								 							//<---    |
                                          +(K_r*A_a_z_r-K_i*A_a_z_i)/3;                                                                                                             //<-------
            variables->E_U[gZ][gY][gX].s4= 2*( phi_r*A_a_x_i+phi_i*A_a_x_r                            				 																				     													//<-------
                                              -(variables->phi[gZ][gY][r(gX+1,XS)].imag()-variables->phi[gZ][gY][r(gX-1,XS)].imag())*I_2_D_A.x)				 								 							//<---    |
                                          +(K_r*A_a_x_i+K_i*A_a_x_r)/3;                                                                                                             //<-------
            variables->E_U[gZ][gY][gX].s5= 2*( phi_r*A_a_y_i+phi_i*A_a_y_r				 																				     													                            //<-------
                                              -(variables->phi[gZ][r(gY+1,YS)][gX].imag()-variables->phi[gZ][r(gY-1,YS)][gX].imag())*I_2_D_A.y)				 								 							//<---    |
                                          +(K_r*A_a_y_i+K_i*A_a_y_r)/3;                                                                                                             //<-------
            variables->E_U[gZ][gY][gX].s6= 2*( phi_r*A_a_z_i+phi_i*A_a_z_r				 																				     													                            //<-------
                                              -(variables->phi[r(gZ+1,ZS)][gY][gX].imag()-variables->phi[r(gZ-1,ZS)][gY][gX].imag())*I_2_D_A.z)				 								 							//<---    |
                                          +(K_r*A_a_z_i+K_i*A_a_z_r)/3;                                                                                                             //<-------
          #endif 																									 																																		 									 														//    |   
        #endif 																									 																																		 									 														  //    |
      } 																									 																																				   									 															//    |
    #endif 																																																													 									 															//    |
    #if EQUATION==_0 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || (EQUATION==_012 || EQUATION==_C_012) && UPDATE__lambda==0 || EQUATION==_5									   	//    |
      #pragma omp parallel for																	 																																		 									 															//    |
      F_GRID															 																																		 											 									 															//    |
      {															 																																		 														 									 															//    |
          //lambda_initial (computed automatically for _012 and _C_012 if UPDATE__lambda==1)																			   									 															//    |
        #if EQUATION==_0 || EQUATION==_5															 										   					 									 															 															//    |
          variables->lambda[gZ][gY][gX]=INFINITY__lambda+EXP(120,-.003*R2);													 																				   			 									 							//    |
          COUT_GRID_EXPONENTIALS("lambda      = ",QUOTE_VALUE(INFINITY__lambda))																											 									 														//    |
        #elif	EQUATION==_01 || EQUATION==_012_KG                          																				   			 									 					 															//    |
            //due to (@L54.1) and (@L56.1), no constraint on lambda is required for electromatter 																		 															                //    |
          variables->lambda[gZ][gY][gX]= INFINITY__lambda  	     														 																																												//    |
                                        +EXP(1e-5,-.0007*R2_P)		 																															 					 						     													//    |
                                        -EXP(1e-5,-.0007*R2_N);		 																															 					 						     													//    |
          COUT_GRID_EXPONENTIALS("lambda      = ",QUOTE_VALUE(INFINITY__lambda))																											 									 														//    |
        #elif EQUATION==_012_C_KG		 													                     																		 					 						     																		//    |
          variables->lambda[gZ][gY][gX]=COMPLEX(INFINITY__lambda);   															        									 																										    //    |
          COUT_GRID_EXPONENTIALS("lambda      = ",QUOTE_VALUE((INFINITY__lambda)))																								 									 																//    |
        #elif EQUATION==_012 || EQUATION==_C_012													 																				   			 									 					 															//    |
            /*Due to @D78, the initial constraint																																									 												    			                //    |
                lambda=K^2/3+phi*(3*phi+2*K)																																																					 															//    |
              has to be obeyed (requires A_a=0 and g_{alpha,beta}=eta_{alpha,beta}).*/																																 															//    |
          #if EQUATION==_012                                                                                                                                                        //    |
            variables->lambda[gZ][gY][gX]=SQR(INFINITY__K)/3.+variables->phi[gZ][gY][gX]*(3*variables->phi[gZ][gY][gX]+2*INFINITY__K);									 										  			//<---
          #else                                                                                                                                                                     //    |
            COMPLEX K    =COMPLEX(INFINITY__K);                                                                                                                                     //    |
            REAL    K_r  =K.real(),                                                                                                                                                 //    |
                    K_i  =K.imag(),                                                                                                                                                 //    |
                    phi_r=variables->phi[gZ][gY][gX].real(),                                                                                                                        //    |
                    phi_i=variables->phi[gZ][gY][gX].imag();                                                                                                                        //    |
            variables->lambda[gZ][gY][gX].real(  (K_r*K_r-K_i*K_i)/3.+3*(phi_r*phi_r-phi_i*phi_i)+2*(phi_r*K_r-phi_i*K_i));									 		                								   	//<---|
            variables->lambda[gZ][gY][gX].imag(2*(K_r*K_i         /3.+3* phi_r*phi_i             +   phi_r*K_i+phi_i*K_r));		                  							 										 	//<---
          #endif
          COUT_GRID("lambda      = K^2/3+phi*(3*phi+2*K)")
        #endif

          //mu_initial
        #if EQUATION==_0 || EQUATION==_5
          COUT_GRID("mu          = 0")
          variables->mu[gZ][gY][gX]=0; //this degree of freedom produces a very similar outcome as lambda_initial
        #endif
      }
    #endif
    #if EQUATION==_012_KG || EQUATION==_012_C_KG
      #pragma omp parallel for
      F_GRID
      {
          //Phi_initial
        variables->Phi[gZ][gY][gX]= 
                                   #ifndef USE_IMAGINARY_PART
                                     INFINITY__Phi
                                   #else
                                     COMPLEX(INFINITY__Phi)
                                   #endif
                                     +( EXP(1e-3,-.003*R2_P)
                                       -EXP(1e-3,-.003*R2_N))
                                   #if EQUATION==_012_C_KG
                                     *COMPLEX(1,0)
                                   #endif
                                   ;
        COUT_GRID_EXPONENTIALS("Phi         = ",QUOTE_VALUE((INFINITY__Phi)))

          //d_t Phi_initial
        COUT_GRID("d_t__Phi    = 0")
        variables->d_t__Phi[gZ][gY][gX]=0;
      }
    #endif
    #if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
        //set positions of multiple medium particles
      #if INITIAL_METRIC==6
        #define PARTICLES 20
        REAL particle[PARTICLES][3];
        F_P
        {
          particle[p][0]=random(-.35*WIDTH ,.35*WIDTH );
          particle[p][1]=random(-.35*HEIGHT,.35*HEIGHT);
          particle[p][2]=random(-.35*DEPTH ,.35*DEPTH );
        }
      #endif

      #ifndef USE_IMAGINARY_PART
        REAL one=1;
      #else
        COMPLEX one=COMPLEX(1,0);
      #endif

      #pragma omp parallel for
      F_GRID
      {
          //flat spacetime
        {
            //eta
          eta=0;

            //alpha_initial, see (@K22.1)
          COUT_GRID("alpha       = flat")
          variables->alpha[gZ][gY][gX]=one;

            //beta^a_initial
          COUT_GRID("beta_U      = -sqrt(Lambda/3)x^a")
          #if EQUATION!=_C_012
            variables->beta_U[gZ][gY][gX].x=-sqrt(INFINITY__lambda/3)*X;
            variables->beta_U[gZ][gY][gX].y=-sqrt(INFINITY__lambda/3)*Y;
            variables->beta_U[gZ][gY][gX].z=-sqrt(INFINITY__lambda/3)*Z;
          #else
            COMPLEX lambda  =COMPLEX(INFINITY__lambda);
            REAL    lambda_r=lambda.real(),
                    lambda_i=lambda.imag(),
                    length  =sqrt(SQR(lambda_r)+SQR(lambda_i)),
                    angle   =atan2(lambda_i,lambda_r),
                    s_r     =sqrt(length)*cos(angle/2),
                    s_i     =sqrt(length)*sin(angle/2);
            variables->beta_U[gZ][gY][gX].x =-s_r/sqrt(3.)*X;
            variables->beta_U[gZ][gY][gX].y =-s_r/sqrt(3.)*Y;
            variables->beta_U[gZ][gY][gX].z =-s_r/sqrt(3.)*Z;
            variables->beta_U[gZ][gY][gX].s4=-s_i/sqrt(3.)*X;
            variables->beta_U[gZ][gY][gX].s5=-s_i/sqrt(3.)*Y;
            variables->beta_U[gZ][gY][gX].s6=-s_i/sqrt(3.)*Z;
          #endif

            //b^a_initial
          COUT_GRID("b_U         = flat")
          variables->b_U[gZ][gY][gX].x=0;
          variables->b_U[gZ][gY][gX].y=0;
          variables->b_U[gZ][gY][gX].z=0;

          #if EQUATION==_C_012
            variables->b_U[gZ][gY][gX].s4=0;
            variables->b_U[gZ][gY][gX].s5=0;
            variables->b_U[gZ][gY][gX].s6=0;
          #endif

            //B_initial
          COUT_GRID("B           = flat")
          variables->B[gZ][gY][gX]=0;

            //gammaBar_ab_initial
          COUT_GRID("gammaBar_DD = flat")
          F_A6 variables->gammaBar_DD[A][gZ][gY][gX]=0;   //CARE FOR CONSTRAINT (we accept...
               variables->gammaBar_DD[0][gZ][gY][gX]=one; //CARE FOR CONSTRAINT  ...constraint violations...
               variables->gammaBar_DD[1][gZ][gY][gX]=one; //CARE FOR CONSTRAINT  ...for...
               variables->gammaBar_DD[2][gZ][gY][gX]=one; //CARE FOR CONSTRAINT  ...gravitational waves)

            //K_initial
          variables->K[gZ][gY][gX]=
                                   #ifndef USE_IMAGINARY_PART
                                     INFINITY__K;
                                   #else
                                     COMPLEX(INFINITY__K);
                                   #endif
          COUT_GRID_EXPONENTIALS("K           = ",QUOTE_VALUE((INFINITY__K)))

            //ABar_ab_initial
          COUT_GRID("ABar_DD     = flat")
          F_A6 variables->ABar_DD[A][gZ][gY][gX]=0; //CARE FOR CONSTRAINT
        }

          //nontrivial weak fields
        REAL gamma_xx=1,gamma_yy=1,gamma_zz=1,gamma_xy=0,gamma_xz=0,gamma_yz=0;
        {
          #if INITIAL_METRIC==1
              //two plane waves propagating in negative and positive x-direction
            gamma_xx=1;
            gamma_yy=1+.001*exp(-.001*X2);
            gamma_zz=1-.001*exp(-.001*X2);
          #elif INITIAL_METRIC==2
              //plane waves propagating in negative and positive x,y,z-directions
            gamma_xx=1+                   .001*exp(-.001*Y2)+.001*exp(-.001*Z2);
            gamma_yy=1+.001*exp(-.001*X2)                   -.001*exp(-.001*Z2);
            gamma_zz=1-.001*exp(-.001*X2)-.001*exp(-.001*Y2);
          #endif
        }

          //strong fields
        #if INITIAL_METRIC>=3
        {
            //radius of event horizon (note that in isotropic coords, the event horizon lies at r'=M/2, which corresponds to r=2*M in Schwarzschild coords, see (@A06.1))
          #define EVENT_HORIZON XS/8.*D_X

            //eta
          eta=1/(EVENT_HORIZON);

          #if INITIAL_METRIC==3
              //Schwarzschild geometry in isotropic coordinates, see @D86
            COUT_GRID("overwrite B with Schwarzschild")
            COUT_GRID("  ^obeys Hamiltonian constraint")
            variables->B[gZ][gY][gX]=log(1+(EVENT_HORIZON)/R);
          #elif INITIAL_METRIC==4
              //Schwarzschild geometry in isotropic coordinates and two shifted plane waves propagating in negative and positive x-direction
            gamma_xx=QRT(1+(EVENT_HORIZON)/R);
            gamma_yy=QRT(1+(EVENT_HORIZON)/R)+.5*exp(-.001*X2_P2);
            gamma_zz=QRT(1+(EVENT_HORIZON)/R)-.5*exp(-.001*X2_P2);
          #elif INITIAL_METRIC==5
              //Schwarzschild geometry in isotropic coordinates and test particle, see (3.4.12) of the book of Alcubierre
            COUT_GRID("overwrite B with Schwarzschild and test particle")
            COUT_GRID("  ^obeys Hamiltonian constraint")
            variables->B[gZ][gY][gX]=log(1+(EVENT_HORIZON)/R+(EVENT_HORIZON)/(5*R_P2));
          #elif INITIAL_METRIC==6
              //Schwarzschild geometry in isotropic coordinates and test particle, see (3.4.12) of the book of Alcubierre
            COUT_GRID("overwrite B with multiple medium particles")
            COUT_GRID("  ^obeys Hamiltonian constraint")
            REAL sum=0;
            F_P sum+=.3*(EVENT_HORIZON)/sqrt(SQR(X+particle[p][0])+SQR(Y+particle[p][1])+SQR(Z+particle[p][2]));
            variables->B[gZ][gY][gX]=one*log(1+sum);
          #endif
        }
        #endif

          //compute basic variables from gamma_xx, ..., gamma_yz (see (@D29.4) and (@D34.1))
        #if INITIAL_METRIC==1 || INITIAL_METRIC==2 || INITIAL_METRIC==4
          REAL gamma =   gamma_xx*gamma_yy*gamma_zz //see (@A03.2)
                      +2*gamma_xy*gamma_yz*gamma_xz
                      -  gamma_xx*gamma_yz*gamma_yz
                      -  gamma_yy*gamma_xz*gamma_xz
                      -  gamma_zz*gamma_xy*gamma_xy,
               factor=pow(gamma,-1./3);
          #if INITIAL_METRIC==1
            COUT_GRID("overwrite B           with plane waves in x-directions")
            COUT_GRID("overwrite gammaBar_DD with plane waves in x-directions")
            COUT_GRID("  ^violates Gauss constraint")
          #elif INITIAL_METRIC==2
            COUT_GRID("overwrite B           with plane waves in x,y,z-directions")
            COUT_GRID("overwrite gammaBar_DD with plane waves in x,y,z-directions")
            COUT_GRID("  ^violates Gauss constraint")
          #else
            COUT_GRID("overwrite B           with Schwarschild and plane waves in x-directions")
            COUT_GRID("overwrite gammaBar_DD with Schwarschild and plane waves in x-directions")
            COUT_GRID("  ^violates Gauss constraint")
          #endif
          variables->B             [gZ][gY][gX]=one*log(gamma)/12;
          variables->gammaBar_DD[0][gZ][gY][gX]=one*factor*gamma_xx;
          variables->gammaBar_DD[1][gZ][gY][gX]=one*factor*gamma_yy;
          variables->gammaBar_DD[2][gZ][gY][gX]=one*factor*gamma_zz;
          variables->gammaBar_DD[3][gZ][gY][gX]=one*factor*gamma_xy;
          variables->gammaBar_DD[4][gZ][gY][gX]=one*factor*gamma_xz;
          variables->gammaBar_DD[5][gZ][gY][gX]=one*factor*gamma_yz;
        #endif
      }
    #endif
    #if EQUATION==_3
      #pragma omp parallel for
      F_GRID
      {
          //phi^A_initial
        COUT_GRID("phi^A = exponentials")
        variables->phi_U[gZ][gY][gX].x=2.7e-1*exp(-.00008*R2);
        variables->phi_U[gZ][gY][gX].y=2.7e-1*exp(-.00008*R2);
        variables->phi_U[gZ][gY][gX].z=2.7e-1*exp(-.00008*R2);

          //B^A_a_initial
        COUT_GRID("B^A_a = exponentials")
        F_A3
        {
          variables->B_UD[A][gZ][gY][gX].x=0;
          variables->B_UD[A][gZ][gY][gX].y=0;
          variables->B_UD[A][gZ][gY][gX].z=0;
        }
        variables->B_UD[0][gZ][gY][gX].x=-.38e-1*exp(-.00006*R2);
        variables->B_UD[1][gZ][gY][gX].y=-.38e-1*exp(-.00006*R2);
        variables->B_UD[2][gZ][gY][gX].z=-.38e-1*exp(-.00006*R2);

          /*E^Aa_initial, which has to obey the weak initial constraint
              grad_a E^Aa_initial+epsilon^ABC*B^B_a*E^Ca=0
            (see (@F19.1))*/
        COUT_GRID("E^Aa  = 0")
        F_A3
        {
          variables->E_UU[A][gZ][gY][gX].x=0; //CARE FOR CONSTRAINT
          variables->E_UU[A][gZ][gY][gX].y=0; //CARE FOR CONSTRAINT
          variables->E_UU[A][gZ][gY][gX].z=0; //CARE FOR CONSTRAINT
        }
      }
    #endif
    #if EQUATION==_4
      #pragma omp parallel for
      F_GRID
      {
          //rho_initial
        COUT_GRID("rho = "QUOTE_VALUE(OFFSET__rho))
        variables->rho[gZ][gY][gX]=OFFSET__rho;

          //v^a_initial
        COUT_GRID("v^x = exponential")
        COUT_GRID("v^y = exponential")
        COUT_GRID("v^z = 0")
        variables->v_U[gZ][gY][gX].x= .03*exp(-.0005*(Y2+SQR(Z+15)));
        variables->v_U[gZ][gY][gX].y=-.03*exp(-.0005*(X2+SQR(Z-15)));
        variables->v_U[gZ][gY][gX].z=0;

          //p_initial (computed automatically for EQUATION_OF_STATE==1)
        #if EQUATION_OF_STATE==0
          COUT_GRID("p   = "QUOTE_VALUE(OFFSET__p)" * rho / "QUOTE_VALUE(OFFSET__rho))
          variables->p[gZ][gY][gX]=OFFSET__p*variables->rho[gZ][gY][gX]/OFFSET__rho;
        #endif
      }
    #endif
  #else
      //visualization
    #pragma omp parallel for
    F_P
    {
      COUT_P("x^y         = 0")
      COUT_P("x^z         = -10")
      COUT_P("x^w         = 1")
      variables->x[p].y=0;
      variables->x[p].z=-10;
      variables->x[p].w=1;
    }

    #if EQUATION==0
      #pragma omp parallel for
      F_P
      {
          //x_initial
        COUT_P("x^x         = Gaussian peak")
        variables->x[p].x=200*atanh(random(-1,1)); //this is just an approximation (a quite good one) of a Gaussian peak, because the strict formula would require the error function Erf^{-1}
        REAL limit=(WIDTH+D_X)/2;
        while (variables->x[p].x<-limit) variables->x[p].x+=2*limit;
        while (variables->x[p].x> limit) variables->x[p].x-=2*limit;

          //v_initial
        COUT_P("v           = 0")
        variables->v[p]=0;
      }
    #else
        //harmonic potential
      v_0=0;
      v_1=0;
      v_2=.000000001;

        //anharmonic potential
      #if POTENTIAL==2
        static bool first=true;

        COUT("rand0To1.xy = random")
        F_X
        {
          rand0To1[gX].x=(REAL)(rand())/RAND_MAX;
          rand0To1[gX].y=(REAL)(rand())/RAND_MAX;
        }
      #endif

      #pragma omp parallel for
      F_P
      {
          //x_initial
        COUT_P("x^x         = two Gaussian peaks")
        if (rand()%2==0) variables->x[p].x= 300+100*atanh(random(-1,1)); //approximation of a Gaussian peak
        else     				 variables->x[p].x=-300+100*atanh(random(-1,1));
        REAL limit=(WIDTH+D_X)/2;
        while (variables->x[p].x<-limit) variables->x[p].x+=2*limit;
        while (variables->x[p].x> limit) variables->x[p].x-=2*limit;

          //v_initial
        COUT_P("v           = 0")
        variables->v[p]=0;
      }
    #endif
  #endif
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //initial constraints
void initialConstraints()
{
  /*CONSTRAINT VIOLATIONS
      In the following cases, we accept initial constraint violations, for simplicity (see below):
        1) gravitational waves are present
        2) Einstein-Maxwell
        3) electrogravitation*/

  /*Let us consider the evolution equation
      d_t lambda=alpha*e^(-6*B)*(grad_a E^a-2*phi*lambda)+beta^a*grad_a lambda   (1)
    in (@D53.1). This evolution equation has to hold always, even if we use the direct evaluation equation
      lambda=e^(-4*B)*(...)+1./3*K^2-...                                         (2)
    on @D87, because if we apply a time derivative on (2) we just get (1). For lambda=0, the evolution equation (1) leads to the initial constraint (see @D85)
      grad_a E^a_initial=0
    which is relevant in case of _1, _12_EM and _12. For _1 and _12_EM, this constraint is obeyed by restricting ourselves to the cases
      E^a_initial=0
    in initialConfiguration(). For _12, we do not set E^a initially, but compute it via
      E^a=2*(...)+e^(2*B)*(...)
    on @D87. As we restrict ourselves to the cases
      A_a_initial        =0
      gammaBar_ab_initial=diag(1,1,1)   (here, a VIOLATION is accepted if gravitational waves are present, for simplicity)
      K_initial          =0
      ABar_ab_initial    =0
    in initialConfiguration(), this reduces to
      E^a=2*e^(-4*B)*(6*phi*grad_a B-grad_a phi)
         =2*e^(-4*B)*phi*(6*grad_a B-grad_a ln phi)
         =2*e^(-4*B)*phi*grad_a(6*B-ln phi)
    initially. Hence, for electrogravitation, either we have
      phi_initial=const
    and thus
      B_initial=1
    or
      B_initial=1./6*ln phi
    However, for simplicity, we do not take this into account and rather accept constraint VIOLATIONS for electrogravitation.*/

  /*The initial constraint (see @D85 and @D87)
      ABar_initial=0
    with ABar=gammaBar^ab*ABar_ab is obeyed by restricting ourselves to the cases
      ABar_ab_initial=0
    in initialConfiguration().*/

  /*The initial constraint (see @D85 and @D87)
      gammaBar_initial=1
    with gammaBar=det gammaBar_ab is obeyed by restricting ourselves to the cases
      gammaBar_ab_initial=diag(1,1,1)
    in initialConfiguration(), except if gravitational waves are present, where we accept a VIOLATION of the constraint considered here, for simplicity.*/

  /*The Hamiltonian constraint (see @D85 and @D87 for lambda=0)
      4*e^(-4*B)*(...)-...=e^(-8*B)*(...)   (_2 and _12_EM)
      0=e^(-4*B)*(...)+1./3*K^2-...         (_12)
    is present only for _2, _12_EM and _12, where a VIOLATION for _12_EM is accepted. By limiting ourselves to black hole initial data in initialConfiguration(), the constraint is obeyed for _2,
    except if gravitational waves are present, where we accept a VIOLATION, for simplicity, just as for _12.

  /*The momentum constraint (see @D85)
      gammaBar^bc*(...)-2./3*grad_a K+...=2*e^(-6*B)*F_ab*E^b
    is present only for _2 and _12_EM. We obey it initially by restricting ourselves to the cases
      E^a_initial =0
      K_initial   =0
      ABar_initial=0
    in initialConfiguration().*/

  /*The weak constraint (see (@F19.1))
      grad_a E^Aa_initial+epsilon^ABC*B^B_a*E^Ca=0
    is relevant in case of _3 and obeyed by restricting ourselves to
      E^Aa_initial=0
    in initialConfiguration().*/

    //GammaBar^a constraint (see @D85 and @D87)
  #if CARRIER==1 && (EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012)
    OPEN_CL_EXECUTE_8(compute__GammaBar_U,variables->GammaBar_U__OpenCL,,
                                          variables->gammaBar_DD__OpenCL,[0],variables->gammaBar_DD__OpenCL,[3],variables->gammaBar_DD__OpenCL,[4],
                                                                             variables->gammaBar_DD__OpenCL,[1],variables->gammaBar_DD__OpenCL,[5],
                                                                                                                variables->gammaBar_DD__OpenCL,[2],
                                          I_2_D_A,)
  #endif
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //initial computations
void initialComputations()
{
  #if CARRIER==2
    static bool first=true;

    COUT_HN("Initial computations")

      //compute rho
    const long zero=0;
    COUT("multiplyInt64 counter 0")
    COUT("compute__rho__counterFromParticles x counter")
    COUT("compute__momentFromCounter rho counter")
    OPEN_CL_EXECUTE_2(multiplyInt64                     ,                        counter__OpenCL,,zero,)
    OPEN_CL_EXECUTE_2(compute__rho__counterFromParticles,variables->x__OpenCL  ,,counter__OpenCL,)
    OPEN_CL_EXECUTE_2(compute__momentFromCounter        ,           rho__OpenCL,,counter__OpenCL,)
    GPU_2_CPU_OPEN_CL(REAL,rho,)

    #if EQUATION==0
        //compute V
      COUT("")
      COUT("multiplyInt64 counter 0")
      COUT("compute__V__counterFromParticles x counter v")
      COUT("compute__momentFromCounter V counter")
      OPEN_CL_EXECUTE_2(multiplyInt64                     ,                        counter__OpenCL,,zero,)
      OPEN_CL_EXECUTE_3(compute__V__counterFromParticles  ,variables->x__OpenCL  ,,counter__OpenCL,,variables->v__OpenCL,)
      OPEN_CL_EXECUTE_2(compute__momentFromCounter        ,           V__OpenCL  ,,counter__OpenCL,)
      GPU_2_CPU_OPEN_CL(REAL,V,)

        //compute psi (see (@G46.1); no parallel evaluation is allowed here due to the computation of an integral)
      COUT("")
      COUT("psiR = sqrt(rho) * cos(phi)")
      COUT("psiI = sqrt(rho) * sin(phi)")
      REAL phi=0;
      F_X
      {
        if (rho[gX]>0) phi+=D_X*V[gX]/rho[gX];
        variables->psiR[gX]=sqrt(rho[gX])*cos(phi);
        variables->psiI[gX]=sqrt(rho[gX])*sin(phi);
      }
      CPU_2_GPU_OPEN_CL(REAL,variables->psiR,)
      CPU_2_GPU_OPEN_CL(REAL,variables->psiI,)
    #endif
  #endif
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*direct computations
      variables   =the basic physical variables the computations shall be performed upon
      perturbation=update for perturbation?*/
void directComputations(tVariables *variables,bool perturbation)
{
  #if CARRIER==1
    if (    EQUATION==_12                       && (                     UPDATE__E_U==1 || perturbation)
        || (EQUATION==_012 || EQUATION==_C_012) && (UPDATE__lambda==1 || UPDATE__E_U==1 || perturbation)
        ||  EQUATION==_4                        && EQUATION_OF_STATE==1)
      COUT_HNC("Direct computations",calculations==0 || perturbation)

      //lambda
    #if EQUATION==_012 || EQUATION==_C_012
      if (UPDATE__lambda==1 || perturbation)
      {
        COUT_C("update__lambda",calculations==0 || perturbation)
        #if UPDATE__lambda==0
          OPEN_CL_EXECUTE_21(compute__lambda, //direct computation required only for perturbation
        #else
          OPEN_CL_EXECUTE_22(update__lambda ,
        #endif
                                             variables->lambda__OpenCL,,
                                             variables->phi__OpenCL,,
                                             variables->A_D__OpenCL,,
                                             variables->B__OpenCL,,
                                             variables->gammaBar_DD__OpenCL,[0],variables->gammaBar_DD__OpenCL,[3],variables->gammaBar_DD__OpenCL,[4],
                                                                                variables->gammaBar_DD__OpenCL,[1],variables->gammaBar_DD__OpenCL,[5],
                                                                                                                   variables->gammaBar_DD__OpenCL,[2],
                                             variables->K__OpenCL,,
                                             variables->ABar_DD__OpenCL    ,[0],variables->ABar_DD__OpenCL    ,[3],variables->ABar_DD__OpenCL    ,[4],
                                                                                variables->ABar_DD__OpenCL    ,[1],variables->ABar_DD__OpenCL    ,[5],
                                                                                                                   variables->ABar_DD__OpenCL    ,[2],
                                             variables->GammaBar_U__OpenCL,,
                                             #if UPDATE__lambda==1
                                               D_T,,
                                             #endif
                                             I_2_D_A,,I_D_A_2,,I_D_A,)
      }
    #endif

      //E^a
    #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      if (UPDATE__E_U==1 || perturbation)
      {
        COUT_C("update__E_U",calculations==0 || perturbation)
        #if UPDATE__E_U==0
          OPEN_CL_EXECUTE_20(compute__E_U, //direct computation required only for perturbation
        #else
          OPEN_CL_EXECUTE_21(update__E_U ,
        #endif
                                          variables->E_U__OpenCL,,
                                          variables->phi__OpenCL,,
                                          variables->A_D__OpenCL,,
                                          variables->B__OpenCL,,
                                          variables->gammaBar_DD__OpenCL,[0],variables->gammaBar_DD__OpenCL,[3],variables->gammaBar_DD__OpenCL,[4],
                                                                             variables->gammaBar_DD__OpenCL,[1],variables->gammaBar_DD__OpenCL,[5],
                                                                                                                variables->gammaBar_DD__OpenCL,[2],
                                          variables->K__OpenCL,,
                                          variables->ABar_DD__OpenCL    ,[0],variables->ABar_DD__OpenCL    ,[3],variables->ABar_DD__OpenCL    ,[4],
                                                                             variables->ABar_DD__OpenCL    ,[1],variables->ABar_DD__OpenCL    ,[5],
                                                                                                                variables->ABar_DD__OpenCL    ,[2],
                                          variables->GammaBar_U__OpenCL,,
                                          #if UPDATE__E_U==1
                                            D_T,,
                                          #endif
                                          I_2_D_A,,I_D_A,)
      }
    #endif

      //p
    #if EQUATION==_4 && EQUATION_OF_STATE==1
      COUT("update__p")
      OPEN_CL_EXECUTE_5(update__p,variables->p__OpenCL,,variables->rho__OpenCL,,D_T,,I_2_D_A,,I_D_A,)
    #endif
  #endif
}

//#####################################################################################################################################################################################################

  //manual field perturbation
void perturbation()
{
  #if CARRIER==1
    #if EQUATION==_01
        //lambda perturbation
      GPU_2_CPU_OPEN_CL(REAL,variables->lambda,)
        #pragma omp parallel for
        F_GRID variables->lambda[gZ][gY][gX]+=2e-3*exp(-.0007*( SQR((gX+1-XS/3-(XS+1)/2.)*D_X)
                                                               +SQR((gY+1     -(YS+1)/2.)*D_Y)
                                                               +SQR((gZ+1+ZS/3-(ZS+1)/2.)*D_Z)));
      CPU_2_GPU_OPEN_CL(REAL,variables->lambda,)
    #elif EQUATION==_012 || EQUATION==_C_012
        //phi perturbation
      GPU_2_CPU_OPEN_CL(REAL,variables->phi,)
        #pragma omp parallel for
        F_GRID variables->phi[gZ][gY][gX]+=1e-2*exp(-.0015*( SQR((gX+1-XS/2.5-(XS+1)/2.)*D_X)
                                                            +SQR((gY+1       -(YS+1)/2.)*D_Y)
                                                            +SQR((gZ+1+ZS/3  -(ZS+1)/2.)*D_Z)));
      CPU_2_GPU_OPEN_CL(REAL,variables->phi,)

        //make constraints obeyed via direct computations of lambda and E^a
      directComputations(variables,true);
    #endif
  #endif
}

//#####################################################################################################################################################################################################

  //visualize physical variables
void visualizeVariables()
{
  #if CARRIER==0
    #if EQUATION==0
      VISUALIZE_POSITIONS(variables->x,0          ,PARTICLES,1,1,1)
    #else
      GLfloat attenuation[3];
      attenuation[0]=0;
      attenuation[1]=0;

        //visualize protons
      attenuation[2]=.000000025;
      glPointParameterfv(GL_POINT_DISTANCE_ATTENUATION,attenuation);
      VISUALIZE_POSITIONS(variables->x,0          ,PARTICLES/2,.5,.5,1)

        //visualize electrons
      attenuation[2]=.00000005;
      glPointParameterfv(GL_POINT_DISTANCE_ATTENUATION,attenuation);
      VISUALIZE_POSITIONS(variables->x,PARTICLES/2,PARTICLES/2,1,1,1)
    #endif
  #elif CARRIER==1
    #if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      #if ARROWS
        if (selectedField==0)
        {
          #if EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
                //visualization
              VISUALIZE_ARROWS(N_RC_VECTOR,variables->E_U,,factor__E_U__B_U,FACTOR__E_U__B_U,false,0)

            #if ANCILLARY
                //computation
              OPEN_CL_EXECUTE_3(compute__B_U,B_U__OpenCL,,variables->A_D__OpenCL,,I_2_D_A,)

                //visualization
              VISUALIZE_ARROWS(N_RC_VECTOR,B_U,,factor__E_U__B_U,FACTOR__E_U__B_U,true,1)
            #endif
          #endif

          #if ANCILLARY
            VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,variables->B,,offset__dummy,factor__BNatural,0,FACTOR__B__NATURAL,0,true)
          #endif
        }
      #endif
    #endif
    #if EQUATION==_0 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_012 || EQUATION==_C_012 || EQUATION==_5
      if (selectedField-(EQUATION==_012 || EQUATION==_C_012)==0) VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,variables->lambda,,offset__lambda,factor__lambda,INFINITY__lambda,FACTOR__lambda,1,false)
    #endif
    #if EQUATION==_1 || EQUATION==_01 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_012 || EQUATION==_C_012 || EQUATION==_51
      switch(selectedField-(EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_12_EM || EQUATION==_12)-(EQUATION==_012 || EQUATION==_C_012)*2
             #if EQUATION==_51
               -2*PARTICLES
             #endif
            )
      {
        case 0: //phi
          #if !(EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG)
            VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,variables->phi,,offset__dummy,factor__phi,INFINITY__phi,FACTOR__phi,0,false)
          #else
            VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,variables->phi,,offset__phi,factor__phi,INFINITY__phi,FACTOR__phi,1,false)
          #endif
        break;
        case 1:
          #if ARROWS
            VISUALIZE_ARROWS(N_RC_VECTOR,variables->A_D,,factor__A_D,FACTOR__A_D,true,0)
          #endif
        break;
        case 2: //E^a and B^a
          #if ARROWS
              //visualization
            VISUALIZE_ARROWS(N_RC_VECTOR,variables->E_U,,factor__E_U__B_U,FACTOR__E_U__B_U,false,0)

            #if ANCILLARY
                //computation
              OPEN_CL_EXECUTE_3(compute__B_U,B_U__OpenCL,,variables->A_D__OpenCL,,I_2_D_A,)

                //visualization
              VISUALIZE_ARROWS(N_RC_VECTOR,B_U,,factor__E_U__B_U,FACTOR__E_U__B_U,true,1)
            #endif
          #endif
        break;
        case 3: //grad_a E^a
          #if ANCILLARY
              //computation
            OPEN_CL_EXECUTE_3(compute__divE,divE__OpenCL,,variables->E_U__OpenCL,,I_2_D_A,)

              //visualization
            VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,divE,,offset__dummy,factor__divE,0,FACTOR__DIV_E,0,false)
          #endif
        break;
      }
    #endif
    #if EQUATION==_012_KG || EQUATION==_012_C_KG
      if (selectedField==5) VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,variables->Phi,,offset__Phi,factor__Phi,INFINITY__Phi,FACTOR__Phi,1,false)
    #endif
    #if EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG
      if (EQUATION==_01 && selectedField==5 || (EQUATION==_012_KG || EQUATION==_012_C_KG) && selectedField==6)
      {
        #if ANCILLARY && BLUR
            //computation
          if (keySpace)
          {
            const REAL_OR_COMPLEX infinity_phi=
                                               #ifndef USE_IMAGINARY_PART
                                                 INFINITY__phi;
                                               #else
                                                 COMPLEX(INFINITY__phi);
                                               #endif
            OPEN_CL_EXECUTE_3(compute__blur,blur__OpenCL,,variables->phi__OpenCL,,infinity_phi,)
          }

            //visualization
          VISUALIZE_VOLUME(N_REAL,blur,,offset__dummy,factor__blur,0,FACTOR__BLUR,0,false)
        #endif
      }
    #endif
    #if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      switch(selectedField-(EQUATION==_2)-(EQUATION==_12_EM || EQUATION==_12)*5-(EQUATION==_012 || EQUATION==_C_012)*6)
      {
        case 0: //Phi
          #if ANCILLARY
              //computation
            OPEN_CL_EXECUTE_3(compute__Phi,Phi__OpenCL,,variables->alpha__OpenCL,,variables->B__OpenCL,)

              //visualization
            VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,Phi,,offset__dummy,factor__Phi,1,FACTOR__Phi,0,false)
          #endif
        break;
        case 1: //alpha
          VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,variables->alpha,,offset__dummy,factor__alpha,OFFSET__alpha,FACTOR__alpha,0,false)
        break;
        case 2: //beta^a
          #if ARROWS
            VISUALIZE_ARROWS(N_RC_VECTOR,variables->beta_U,,factor__beta_U,FACTOR__beta_U,true,0)
          #endif
        break;
        case 3: //B
          VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,variables->B,,offset__dummy,factor__B,0,FACTOR__B,0,false)
        break;
        case 4: //gammaBar_xx
          VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,variables->gammaBar_DD,[0],offset__dummy,factor__gammaBar_xx,1,FACTOR__gammaBar_aa,0,false)
        break;
        case 5: //gammaBar_yy
          VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,variables->gammaBar_DD,[1],offset__dummy,factor__gammaBar_yy,1,FACTOR__gammaBar_aa,0,false)
        break;
        case 6: //gammaBar_zz
          VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,variables->gammaBar_DD,[2],offset__dummy,factor__gammaBar_zz,1,FACTOR__gammaBar_aa,0,false)
        break;
        case 7: //gammaBar_xy
          VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,variables->gammaBar_DD,[3],offset__dummy,factor__gammaBar_xy,0,FACTOR__gammaBar_ab,0,false)
        break;
        case 8: //gammaBar_xz
          VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,variables->gammaBar_DD,[4],offset__dummy,factor__gammaBar_xz,0,FACTOR__gammaBar_ab,0,false)
        break;
        case 9: //gammaBar_yz
          VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,variables->gammaBar_DD,[5],offset__dummy,factor__gammaBar_yz,0,FACTOR__gammaBar_ab,0,false)
        break;
        case 10: //GammaBar^a
          #if ARROWS
            VISUALIZE_ARROWS(N_RC_VECTOR,variables->GammaBar_U,,factor__GammaBar_U,FACTOR__GammaBar_U,true,0)
          #endif
        break;
        case 11: //gammaBar
          #if ANCILLARY
              //computation
            OPEN_CL_EXECUTE_7(compute__gammaBar,gammaBar__OpenCL,,
                                                variables->gammaBar_DD__OpenCL,[0],variables->gammaBar_DD__OpenCL,[3],variables->gammaBar_DD__OpenCL,[4],
                                                                                   variables->gammaBar_DD__OpenCL,[1],variables->gammaBar_DD__OpenCL,[5],
                                                                                                                      variables->gammaBar_DD__OpenCL,[2])

              //visualization
            VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,gammaBar,,offset__dummy,factor__gammaBar,1,FACTOR__gammaBar,0,false)
          #endif
        break;
        case 12: //ABar
          #if ANCILLARY
              //computation
            OPEN_CL_EXECUTE_13(compute__ABar,ABar__OpenCL,,
                                             variables->gammaBar_DD__OpenCL,[0],variables->gammaBar_DD__OpenCL,[3],variables->gammaBar_DD__OpenCL,[4],
                                                                                variables->gammaBar_DD__OpenCL,[1],variables->gammaBar_DD__OpenCL,[5],
                                                                                                                     variables->gammaBar_DD__OpenCL,[2],
                                             variables->ABar_DD__OpenCL    ,[0],variables->ABar_DD__OpenCL    ,[3],variables->ABar_DD__OpenCL    ,[4],
                                                                                variables->ABar_DD__OpenCL    ,[1],variables->ABar_DD__OpenCL    ,[5],
                                                                                                                   variables->ABar_DD__OpenCL    ,[2])

              //visualization
            VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,ABar,,offset__dummy,factor__ABar,0,FACTOR__ABar,0,false)
          #endif
        break;
        case 13: //deviationGammaBar^a
          #if ARROWS && ANCILLARY
              //computation
            OPEN_CL_EXECUTE_9(compute__deviationGammaBar_U,deviationGammaBar_U__OpenCL,,
                                                           variables->gammaBar_DD__OpenCL,[0],variables->gammaBar_DD__OpenCL,[3],variables->gammaBar_DD__OpenCL,[4],
                                                                                              variables->gammaBar_DD__OpenCL,[1],variables->gammaBar_DD__OpenCL,[5],
                                                                                                                                 variables->gammaBar_DD__OpenCL,[2],
                                                           variables->GammaBar_U__OpenCL,,
                                                           I_2_D_A,)

              //visualization
            VISUALIZE_ARROWS(N_RC_VECTOR,deviationGammaBar_U,,factor__deviationGammaBar_U,FACTOR__deviationGammaBar_U,true,0)
          #endif
        break;
        case 14: //H
          #if (EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || (EQUATION==_012 || EQUATION==_C_012) && UPDATE__lambda==0) && ANCILLARY
              //computation
            #if EQUATION==_2
              OPEN_CL_EXECUTE_19(
            #elif EQUATION==_12_EM || EQUATION==_12
              OPEN_CL_EXECUTE_21(
            #else
              OPEN_CL_EXECUTE_22(
            #endif
                                 compute__H,H__OpenCL,,
                                            #if EQUATION==_012 || EQUATION==_C_012
                                              variables->lambda__OpenCL,,
                                            #endif
                                            #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
                                              variables->phi__OpenCL,,
                                            #endif
                                            #if EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
                                              variables->A_D__OpenCL,,
                                            #endif
                                            #if EQUATION==_12_EM
                                              variables->E_U__OpenCL,,
                                            #endif
                                            variables->B__OpenCL,,
                                            variables->gammaBar_DD__OpenCL,[0],variables->gammaBar_DD__OpenCL,[3],variables->gammaBar_DD__OpenCL,[4],
                                                                                variables->gammaBar_DD__OpenCL,[1],variables->gammaBar_DD__OpenCL,[5],
                                                                                                                    variables->gammaBar_DD__OpenCL,[2],
                                            variables->K__OpenCL,,
                                            variables->ABar_DD__OpenCL    ,[0],variables->ABar_DD__OpenCL    ,[3],variables->ABar_DD__OpenCL    ,[4],
                                                                               variables->ABar_DD__OpenCL    ,[1],variables->ABar_DD__OpenCL    ,[5],
                                                                                                                  variables->ABar_DD__OpenCL    ,[2],
                                            variables->GammaBar_U__OpenCL,,
                                            D_T,,I_2_D_A,,I_D_A_2,)

              //visualization
            VISUALIZE_VOLUME(N_REAL_OR_COMPLEX,H,,offset__dummy,factor__H,0,FACTOR__H,0,false)
          #endif
        break;
        case 15: //H_a
          #if (EQUATION==_2 || EQUATION==_12_EM || (EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012) && UPDATE__E_U==0) && ARROWS && ANCILLARY
              //computation
            #if EQUATION==_2
              OPEN_CL_EXECUTE_18(
            #elif EQUATION==_12_EM
              OPEN_CL_EXECUTE_20(
            #else
              OPEN_CL_EXECUTE_21(
            #endif
                                 compute__H_D,H_D__OpenCL,,
                                              #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
                                                variables->phi__OpenCL,,
                                              #endif
                                              #if EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
                                                variables->A_D__OpenCL,,
                                                variables->E_U__OpenCL,,
                                              #endif
                                              variables->B__OpenCL,,
                                              variables->gammaBar_DD__OpenCL,[0],variables->gammaBar_DD__OpenCL,[3],variables->gammaBar_DD__OpenCL,[4],
                                                                                 variables->gammaBar_DD__OpenCL,[1],variables->gammaBar_DD__OpenCL,[5],
                                                                                                                      variables->gammaBar_DD__OpenCL,[2],
                                              variables->K__OpenCL,,
                                              variables->ABar_DD__OpenCL    ,[0],variables->ABar_DD__OpenCL    ,[3],variables->ABar_DD__OpenCL    ,[4],
                                                                                 variables->ABar_DD__OpenCL    ,[1],variables->ABar_DD__OpenCL    ,[5],
                                                                                                                    variables->ABar_DD__OpenCL    ,[2],
                                              variables->GammaBar_U__OpenCL,,
                                              D_T,,I_2_D_A,)

              //visualization
            VISUALIZE_ARROWS(N_RC_VECTOR,H_D,,factor__H_D,FACTOR__H_D,true,0)
          #endif
        break;
      }
    #endif
    #if EQUATION==_3
      switch(selectedField)
      {
        case 0: //phi^A
          #if ARROWS
            VISUALIZE_ARROWS(N_VECTOR,variables->phi_U,,factor__phi_U,FACTOR__phi_U,true,0)
          #endif
        break;
        case 1: //B^A_a
          #if ARROWS
            F_A3 VISUALIZE_ARROWS(N_VECTOR,variables->B_UD,[A],factor__B_UD,FACTOR__B_UD,true,A)
          #endif
        break;
        case 2: //E^Aa
          #if ARROWS
              //visualization
            F_A3 VISUALIZE_ARROWS(N_VECTOR,variables->E_UU,[A],factor__E_UU,FACTOR__E_UU,true,A)
          #endif
        break;
        case 3: //(weak constraint)^A
          #if ARROWS && ANCILLARY
              //computation
            OPEN_CL_EXECUTE_8(compute__constraint_U,constraint_U__OpenCL,,
                                                    variables->B_UD__OpenCL,[0],variables->B_UD__OpenCL,[1],variables->B_UD__OpenCL,[2],
                                                    variables->E_UU__OpenCL,[0],variables->E_UU__OpenCL,[1],variables->E_UU__OpenCL,[2],
                                                    I_2_D_A,)

              //visualization
            VISUALIZE_ARROWS(N_VECTOR,constraint_U,,factor__constraint_U,FACTOR__constraint_U,true,0)
          #endif
        break;
      }
    #endif
    #if EQUATION==_4
      switch(selectedField)
      {
        case 0: //rho
          VISUALIZE_VOLUME(N_REAL,variables->rho,,offset__dummy,factor__rho,OFFSET__rho,FACTOR__rho,0,false)
        break;
        case 1: //v^a
          #if ARROWS
            VISUALIZE_ARROWS(N_VECTOR,variables->v_U,,factor__v_U,FACTOR__v_U,true,0)
          #endif
        break;
        case 2: //p
          VISUALIZE_VOLUME(N_REAL,variables->p,,offset__dummy,factor__p,OFFSET__p,FACTOR__p,0,false)
        break;
      }
    #endif
    #if EQUATION==_51
      if (selectedField<2*PARTICLES)
      {
          //psi_r
        if (selectedField%2==0) VISUALIZE_VOLUME(N_REAL,variables->psiR,[selectedField/2],offset__dummy,factor__psiR[selectedField/2],0,FACTOR__psiR,0,false)
          //psi_i
        else                    VISUALIZE_VOLUME(N_REAL,variables->psiI,[selectedField/2],offset__dummy,factor__psiI[selectedField/2],0,FACTOR__psiI,0,false)
      }
    #endif
  #else
      //particles
    VISUALIZE_POSITIONS(variables->x,0,PARTICLES,1,1,1)

    #if FUNCTION_1D
        //rho from particles
      const long zero=0;
      {
          //compute rho
        OPEN_CL_EXECUTE_2(multiplyInt64                          ,                        counter__OpenCL,,zero,)
        OPEN_CL_EXECUTE_2(compute__rho__counterFromParticles     ,variables->x__OpenCL  ,,counter__OpenCL,)
        OPEN_CL_EXECUTE_2(compute__momentFromCounter             ,           rho__OpenCL,,counter__OpenCL,)

          //visualize rho
        VISUALIZE_FUNCTION_1D(rho,0,XS,FACTOR__rho,COLOR__rho[0],COLOR__rho[1],COLOR__rho[2])
      }
      #if EQUATION==0
          //moments from particles
        {
            //compute V
          OPEN_CL_EXECUTE_2(multiplyInt64                        ,                        counter__OpenCL,,zero,)
          OPEN_CL_EXECUTE_3(compute__V__counterFromParticles     ,variables->x__OpenCL  ,,counter__OpenCL,,variables->v__OpenCL,)
          OPEN_CL_EXECUTE_2(compute__momentFromCounter           ,           V__OpenCL  ,,counter__OpenCL,)

            //visualize V
          VISUALIZE_FUNCTION_1D(V,0,XS,FACTOR__V,COLOR__V[0],COLOR__V[1],COLOR__V[2])

          #if ANCILLARY
              //compute V2
            OPEN_CL_EXECUTE_2(multiplyInt64                      ,                        counter__OpenCL,,zero,)
            OPEN_CL_EXECUTE_3(compute__V2__counterFromParticles  ,variables->x__OpenCL  ,,counter__OpenCL,,variables->v__OpenCL,)
            OPEN_CL_EXECUTE_2(compute__momentFromCounter         ,           V2__OpenCL ,,counter__OpenCL,)

              //visualize V2
            VISUALIZE_FUNCTION_1D(V2,0,XS,FACTOR__V2,COLOR__V2[0],COLOR__V2[1],COLOR__V2[2])
          #endif
        }

          //moments from neoclassical quantum mechanics
        glLineWidth(1.);
        {
            //rho
          OPEN_CL_EXECUTE_3(compute__rho__from__psi,rho__OpenCL,,variables->psiR__OpenCL,,variables->psiI__OpenCL,)
          VISUALIZE_FUNCTION_1D(rho,0,XS,FACTOR__rho,.5*COLOR__rho[0],.5*COLOR__rho[1],.5*COLOR__rho[2])

            //V
          OPEN_CL_EXECUTE_4(compute__V__from__psi,V__OpenCL,,variables->psiR__OpenCL,,variables->psiI__OpenCL,,I_2_D_A,)
          VISUALIZE_FUNCTION_1D(V,0,XS,FACTOR__V,.5*COLOR__V[0],.5*COLOR__V[1],.5*COLOR__V[2])

            //V2
          #if ANCILLARY
            OPEN_CL_EXECUTE_5(compute__V2,V2__OpenCL,,rho__OpenCL,,V__OpenCL,,I_2_D_A,,I_D_A_2,)
            VISUALIZE_FUNCTION_1D(V2,0,XS,FACTOR__V2,.5*COLOR__V2[0],.5*COLOR__V2[1],.5*COLOR__V2[2])
          #endif
        }
        glLineWidth(2.);
      #else
        #if ANCILLARY
            //V
          OPEN_CL_EXECUTE_5(compute__V,V__OpenCL,,v_0,,v_1,,v_2,,I_2_D_A,)
          VISUALIZE_FUNCTION_1D(V,0,XS,FACTOR__V,.5*COLOR__V[0],.5*COLOR__V[1],.5*COLOR__V[2])
        #endif
      #endif
    #endif
  #endif

    //do not longer use initial resolution
  initialResolution=false;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //visualize field info
void visualizeFieldInfo()
{
  #if CARRIER==1
      //individual cases
    #if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      if (selectedField==0)
        FIELD_INFO("",0,
                   #if EQUATION==_2
                     "natural B",
                   #else
                     "natural (B,E^a,B^a)",
                   #endif
                   2,
                   #if EQUATION==_2
                     "Phi",2,
                   #elif EQUATION==_12_EM || EQUATION==_12
                     "phi",0,
                   #else
                     "lambda",0,
                   #endif
                   1,0)
    #endif
    #if EQUATION==_0 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_012 || EQUATION==_C_012 || EQUATION==_5
      if (selectedField-(EQUATION==_012 || EQUATION==_C_012)==0)
      {
        FIELD_INFO(
                   #if EQUATION==_0 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_5
                     "",0,
                   #else
                     "natural (B,E^a,B^a)",2,
                   #endif
                   "lambda",0,
                   #if EQUATION==_0 || EQUATION==_5
                     "",
                   #else
                     "phi",
                   #endif
                   0,round(factor__lambda,1),offset__lambda)
      }
    #endif
    #if EQUATION==_1 || EQUATION==_01 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_012 || EQUATION==_C_012 || EQUATION==_51
      switch(selectedField-(EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_12_EM || EQUATION==_12)-(EQUATION==_012 || EQUATION==_C_012)*2
             #if EQUATION==_51
               -2*PARTICLES
             #endif
            )
      {
        case 0: //phi
          #if EQUATION==_51
            static char text[10];
            sprintf(text,"psi_%ii",PARTICLES-1);
          #endif
          FIELD_INFO(
                     #if EQUATION==_1
                        "",0,
                     #elif EQUATION==_12_EM || EQUATION==_12
                        "natural (B,E^a,B^a)",2,
                     #elif EQUATION==_51
                        text,0,
                     #else
                        "lambda",0,
                     #endif
                     "phi",0,"A_a",0,
                     round(factor__phi,1),
                     #if !(EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG)
                       #ifndef USE_IMAGINARY_PART
                         INFINITY__phi
                       #else
                         PART(INFINITY__phi)
                       #endif
                     #else
                       offset__phi
                     #endif
                    )
        break;
        case 1: //A_a
          FIELD_INFO("phi",0,
                     "A_a",0,
                     "(E^a,B^a)",0,
                     round(factor__A_D,1),0)
        break;
        case 2: //E^a and B^a
          FIELD_INFO(
                     "A_a",0,
                     "(E^a,B^a)",0,
                     "grad_a E^a",1,
                     round(factor__E_U__B_U,1),0)
        break;
        case 3: //grad_a E^a
          FIELD_INFO(
                     "(E^a,B^a)",0,
                     "grad_a E^a",1,
                     #if EQUATION==_1 || EQUATION==_01 && !BLUR || EQUATION==_51
                       "",0,
                     #elif EQUATION==_01 && BLUR
                       "blur",2,
                     #elif EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
                       "Phi",2,
                     #else
                       "Phi",0,
                     #endif
                     round(factor__divE,1),0)
        break;
      }
    #endif
    #if EQUATION==_012_KG || EQUATION==_012_C_KG
      if (selectedField==5) FIELD_INFO("grad_a E^a",1,
                                       "Phi",0,
                                       #if !BLUR
                                         "",0,
                                       #else
                                         "blur",2,
                                       #endif
                                       round(factor__Phi,1),offset__Phi)
    #endif
    #if (EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG) && BLUR
      if (EQUATION==_01 && selectedField==5 || (EQUATION==_012_KG || EQUATION==_012_C_KG) && selectedField==6)
        FIELD_INFO_EXTENDED(
                            #if EQUATION==_01
                              "grad_a E^a",1,
                            #else
                              "Phi",0,
                            #endif
                            "phi",2,"",0,round(factor__blur,1),
                            #ifndef USE_IMAGINARY_PART
                              INFINITY__phi,
                            #else
                              PART(INFINITY__phi),
                            #endif
                            "|","|","blur of ")
    #endif
    #if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      switch(selectedField-(EQUATION==_2)-(EQUATION==_12_EM || EQUATION==_12)*5-(EQUATION==_012 || EQUATION==_C_012)*6)
      {
        case 0: //Phi
          FIELD_INFO(
                     #if EQUATION==_2
                       "natural B",2,
                     #else
                       "grad_a E^a",1,
                     #endif
                     "Phi",2,"alpha",0,round(factor__Phi,1),1)
        break;
        case 1: //alpha
          FIELD_INFO("Phi",2,"alpha",0,"beta^a",0,round(factor__alpha,1),
                                                                         #ifndef USE_IMAGINARY_PART
                                                                           OFFSET__alpha
                                                                         #else
                                                                           PART(OFFSET__alpha)
                                                                         #endif
                                                                         )
        break;
        case 2: //beta^a
          FIELD_INFO("alpha",0,"beta^a",0,"B",0,round(factor__beta_U,1),0)
        break;
        case 3: //B
          FIELD_INFO("beta^a",0,"B",0,"gammaBar_xx",0,round(factor__B,1),0)
        break;
        case 4: //gammaBar_xx
          FIELD_INFO("B",0,"gammaBar_xx",0,"gammaBar_yy",0,round(factor__gammaBar_xx,1),1)
        break;
        case 5: //gammaBar_yy
          FIELD_INFO("gammaBar_xx",0,"gammaBar_yy",0,"gammaBar_zz",0,round(factor__gammaBar_yy,1),1)
        break;
        case 6: //gammaBar_zz
          FIELD_INFO("gammaBar_yy",0,"gammaBar_zz",0,"gammaBar_xy",0,round(factor__gammaBar_zz,1),1)
        break;
        case 7: //gammaBar_xy
          FIELD_INFO("gammaBar_zz",0,"gammaBar_xy",0,"gammaBar_xz",0,round(factor__gammaBar_xy,1),0)
        break;
        case 8: //gammaBar_xz
          FIELD_INFO("gammaBar_xy",0,"gammaBar_xz",0,"gammaBar_yz",0,round(factor__gammaBar_xz,1),0)
        break;
        case 9: //gammaBar_yz
          FIELD_INFO("gammaBar_xz",0,"gammaBar_yz",0,"GammaBar^a",0,round(factor__gammaBar_yz,1),0)
        break;
        case 10: //GammaBar^a
          FIELD_INFO("gammaBar_yz",0,"GammaBar^a",0,"gammaBar",1,round(factor__GammaBar_U,1),0)
        break;
        case 11: //gammaBar
          FIELD_INFO("GammaBar^a",0,"gammaBar",1,"ABar",1,round(factor__gammaBar,1),1)
        break;
        case 12: //ABar
          FIELD_INFO("gammaBar",1,"ABar",1,"deviationGammaBar^a",1,round(factor__ABar,1),0)
        break;
        case 13: //deviationGammaBar^a
          FIELD_INFO("ABar",1,"deviationGammaBar^a",1,
                     #if (EQUATION==_012 || EQUATION==_C_012) && UPDATE__lambda==1 && UPDATE__E_U==1
                       "",
                     #elif EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || (EQUATION==_012 || EQUATION==_C_012) && UPDATE__lambda==0
                       "H",
                     #else
                       "H_a",
                     #endif
                     1,round(factor__deviationGammaBar_U,1),0)
        break;
        #if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || (EQUATION==_012 || EQUATION==_C_012) && UPDATE__lambda==0
          case 14: //H
            FIELD_INFO("deviationGammaBar^a",1,"H",1,
                       #if (EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012) && UPDATE__E_U==1
                         "",
                       #else
                         "H_a",
                       #endif
                       1,round(factor__H,1),0)
          break;
        #endif
        #if EQUATION==_2 || EQUATION==_12_EM || (EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012) && UPDATE__E_U==0
          case 15-((EQUATION==_012 || EQUATION==_C_012) && UPDATE__lambda==1): //H_a
            FIELD_INFO(
                       #if (EQUATION==_012 || EQUATION==_C_012) && UPDATE__lambda==1
                         "deviationGammaBar^a",
                       #else
                         "H",
                       #endif
                       1,"H_a",1,"",0,round(factor__H_D,1),0)
          break;
        #endif
      }
    #endif
    #if EQUATION==_3
      switch(selectedField)
      {
        case 0: //phi^A
          FIELD_INFO("",0,"phi^A",0,"B^A_a",0,round(factor__phi_U,1),0)
        break;
        case 1: //B^A_a
          FIELD_INFO("phi_A",0,"B^A_a",0,"E^Aa",0,round(factor__B_UD,1),0)
        break;
        case 2: //E^Aa
          FIELD_INFO("B^A_a",0,"E^Aa",0,"constraint^A",1,round(factor__E_UU,1),0)
        break;
        case 3: //constraint^A
          FIELD_INFO("E^Aa",0,"constraint^A",1,"",0,round(factor__constraint_U,1),0)
        break;
      }
    #endif
    #if EQUATION==_4
      switch(selectedField)
      {
        case 0: //rho
          FIELD_INFO("",0,"rho",0,"v^a",0,round(factor__rho,1),OFFSET__rho)
        break;
        case 1: //v^a
          FIELD_INFO("rho",0,"v^a",0,"p",0,round(factor__v_U,1),0)
        break;
        case 2: //p
          FIELD_INFO("v^a",0,"p",0,"",0,round(factor__p,1),OFFSET__p)
        break;
      }
    #endif
    #if EQUATION==_51
      if (selectedField<2*PARTICLES)
      {
        static char textL[10],textC[10],textR[10];
          //psi_r
        if (selectedField%2==0)
        {
          sprintf(textL,"psi_%ii",selectedField/2-1);
          sprintf(textC,"psi_%ir",selectedField/2);
          sprintf(textR,"psi_%ii",selectedField/2);
          if (selectedField==0)	FIELD_INFO(""   ,0,textC,0,textR,0,round(factor__psiR[selectedField/2],1),0)
          else                  FIELD_INFO(textL,0,textC,0,textR,0,round(factor__psiR[selectedField/2],1),0)
        }
          //psi_i
        else
        {
          sprintf(textL,"psi_%ir",selectedField/2);
          sprintf(textC,"psi_%ii",selectedField/2);
          sprintf(textR,"psi_%ir",selectedField/2+1);
          if (selectedField<2*PARTICLES-1) FIELD_INFO(textL,0,textC,0,textR,0,round(factor__psiI[selectedField/2],1),0)
          else                             FIELD_INFO(textL,0,textC,0,"phi",0,round(factor__psiI[selectedField/2],1),0)
        }
      }
    #endif
  #elif CARRIER==2
    #if EQUATION==0
      screenText(0,glutGet(GLUT_WINDOW_HEIGHT)-130,"      rho(x)=int dv rho(x,v)        "                ,1,GLUT_BITMAP_HELVETICA_18,COLOR__rho[0],COLOR__rho[1],COLOR__rho[2],.75*fieldAlpha);
      screenText(0,glutGet(GLUT_WINDOW_HEIGHT)-105,"<V    >(x)=int dv rho(x,v)*v    "                    ,1,GLUT_BITMAP_HELVETICA_18,COLOR__V  [0],COLOR__V  [1],COLOR__V  [2],.75*fieldAlpha);
      screenText(0,glutGet(GLUT_WINDOW_HEIGHT)-80 ,"<V^2>(x)=int dv rho(x,v)*v^2"                        ,1,GLUT_BITMAP_HELVETICA_18,COLOR__V2 [0],COLOR__V2 [1],COLOR__V2 [2],.75*fieldAlpha);
      screenText(0,glutGet(GLUT_WINDOW_HEIGHT)-50 ,"thick=particles, thin=neoclassical quantum mechanics",1,GLUT_BITMAP_HELVETICA_18,1,            1,            1            , .1*fieldAlpha);
    #else
      screenText(0,glutGet(GLUT_WINDOW_HEIGHT)-80 ,"rho(x)=int dv rho(x,v)"                              ,1,GLUT_BITMAP_HELVETICA_18,COLOR__rho[0],COLOR__rho[1],COLOR__rho[2],.75*fieldAlpha);
      screenText(0,glutGet(GLUT_WINDOW_HEIGHT)-50 ,"    V(x)=potential          "                        ,1,GLUT_BITMAP_HELVETICA_18,COLOR__V  [0],COLOR__V  [1],COLOR__V  [2],.75*fieldAlpha);
    #endif
  #endif
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*set background
      vertexColo=set vertex color instead of clear color?*/
void background(bool vertexColor)
{
  #if CARRIER==1 && (EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012)
    if (selectedField>0)
  #endif
  if (!vertexColor)        glClearColor(BACKGROUND        [0],BACKGROUND        [1],BACKGROUND        [2],1);
  else							       glColor3f   (BACKGROUND        [0],BACKGROUND        [1],BACKGROUND        [2]);
  #if CARRIER==1 && (EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012)
    else if (!vertexColor) glClearColor(BACKGROUND_NATURAL[0],BACKGROUND_NATURAL[1],BACKGROUND_NATURAL[2],1);
         else							 glColor3f   (BACKGROUND_NATURAL[0],BACKGROUND_NATURAL[1],BACKGROUND_NATURAL[2]);
  #endif
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //set grid color
void gridColor()
{
  #if CARRIER==1
    #if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      if (selectedField==0) glColor3f(COLOR_GRID_NATURAL[0],COLOR_GRID_NATURAL[1],COLOR_GRID_NATURAL[2]); else
    #endif
                            glColor3f(COLOR_GRID        [0],COLOR_GRID        [1],COLOR_GRID        [2]);
  #endif
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //set field colors
void fieldColors()
{
  #if CARRIER==1
    BYTE relativeField;
    #if EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      if (selectedField==0)
      {
        COLOR_ARROW(0,COLOR__E_U__NATURAL)
        COLOR_ARROW(1,COLOR__B_U__NATURAL)
      }
    #endif
    #if EQUATION==_1 || EQUATION==_01 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_012 || EQUATION==_C_012 || EQUATION==_51
      relativeField=selectedField-(EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_12_EM || EQUATION==_12)-(EQUATION==_012 || EQUATION==_C_012)*2
                    #if EQUATION==_51
                      -2*PARTICLES
                    #endif
                    ;
      if (relativeField==1) COLOR_ARROW(0,COLOR__A_D) else
      if (relativeField==2)
      {
        COLOR_ARROW(0,COLOR__E_U)
        COLOR_ARROW(1,COLOR__B_U)
      }
    #endif
    #if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      relativeField=selectedField-(EQUATION==_2)-(EQUATION==_12_EM || EQUATION==_12)*5-(EQUATION==_012 || EQUATION==_C_012)*6;
      if (relativeField==2 ) COLOR_ARROW(0,COLOR__beta_U)     else
      if (relativeField==10) COLOR_ARROW(0,COLOR__GammaBar_U) else
      if (relativeField==12) COLOR_ARROW(0,COLOR__H_D)
    #endif
    #if EQUATION==_3
      if (selectedField==0) COLOR_ARROW(0,COLOR__phi_U) else
      if (selectedField==1 || selectedField==2)
      {
        COLOR_ARROW(0,COLOR__B_UD__E_UU[0])
        COLOR_ARROW(1,COLOR__B_UD__E_UU[1])
        COLOR_ARROW(2,COLOR__B_UD__E_UU[2])
      }
      else COLOR_ARROW(0,COLOR__constraint_U)
    #endif
    #if EQUATION==_4
      if (selectedField==1) COLOR_ARROW(0,COLOR__v_U)
    #endif
  #endif
}

//#####################################################################################################################################################################################################

  //time derivative
void tVariables::timeDerivative(tVariables *output,tVariables *input)
{
  bool first=true;
  #if CARRIER==0
      //particles
    COUT("update__x")
    OPEN_CL_EXECUTE_3         (update__x          ,output->      x__OpenCL          ,   ,input ->     v__OpenCL          ,   ,D_T,)
    COUT("update__v")
    OPEN_CL_EXECUTE_3         (update__v          ,output->      v__OpenCL          ,   ,input ->     x__OpenCL          ,   ,D_T,)
  #elif CARRIER==1
      //matter
    #if    (EQUATION==_0 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_5) && (RADIATION_BOUNDARY || DISSIPATION==1) \
        || (EQUATION==_012 || EQUATION==_C_012) && UPDATE__lambda==0
      N_COUT("  "
                 #ifndef USE_IMAGINARY_PART
                   "setReal"
                 #else
                   "setComplex"
                 #endif
                               " lhs[0] lambda")
      OPEN_CL_EXECUTE_2       (
                               #ifndef USE_IMAGINARY_PART
                                 setReal
                               #else
                                 setComplex
                               #endif
                                                  ,              lhs__OpenCL        ,[0],input ->     lambda__OpenCL,) 																						  //----
    #endif																																																																												  //		|
    #if EQUATION==_0 || EQUATION==_5																																																															  //		|
      COUT("update__lambda")																																																										 									  //		|
      OPEN_CL_EXECUTE_5_RD1   (update__lambda     ,output ->     lambda__OpenCL,,																																									  //		|
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],																																					  //<---
                                                   #endif																																																 					  //		|
                                                   input  ->mu__OpenCL,,																																									 					//		|
                                                   D_T,,I_2_D_A,,I_D_A,)																																													  //		|
    #elif EQUATION==_01																																																  																					  //		|
      COUT("update__lambda")																																																										 									  //		|
      OPEN_CL_EXECUTE_7       (update__lambda     ,output ->     lambda__OpenCL,,																																									  //		|
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],																																					  //<---
                                                   #else																																																					 	//		|
                                                     input->     lambda__OpenCL,, //due to mu=...*lambda), we have to use the lhs argument for...	                  //		|
                                                   #endif                         //...Runge-Kutta, but the ancillary field lhs is not required, because lambda...	//		|
                                                   input  ->     phi__OpenCL,,		 //...is not spatially derived on the rhs																					//		|
                                                   input  ->     E_U__OpenCL,,		 																																									//		|
                                                   D_T,,I_2_D_A,,I_D_A,)		 																																												//		|
    #elif EQUATION==_012_KG || EQUATION==_012_C_KG 																																																								  //		|
      COUT("update__lambda")																																																										 									  //		|
      OPEN_CL_EXECUTE_8       (update__lambda     ,output ->     lambda__OpenCL,,																																									  //		|
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],																																					  //<---
                                                   #else						 																																																//		|
                                                     input->     lambda__OpenCL,, //here the lhs argument but not the lhs ancillary field is required						    //		|
                                                   #endif																																											 										  //		|
                                                   input  ->     phi__OpenCL,,																																											//		|
                                                   input  ->     E_U__OpenCL,,																																											//		|
                                                   input  ->     Phi__OpenCL,,																																											//		|
                                                   D_T,,I_2_D_A,,I_D_A,)																																								            //		|
    #elif (EQUATION==_012 || EQUATION==_C_012) && (UPDATE__lambda==0 || INTEGRATOR==0 || INTEGRATOR==2)															 															  //		|
      COUT("update__lambda")																																																										 									  //		|
      #if UPDATE__lambda==0																																																																				  //    |
        OPEN_CL_EXECUTE_11    (       					 																																																										//    |
      #else																	  																																																										  //    |
        OPEN_CL_EXECUTE_22    (          					 																																																								  //    |
      #endif 																																																		 																									  //    |
                               update__lambda     ,output ->     lambda__OpenCL,,																																									  //		|
                                                   #if UPDATE__lambda==0                     																																			  //		|
                                                                 lhs__OpenCL        ,[0],																																					  //<---
                                                   #endif
                                                   input  ->     phi__OpenCL,,
                                                   #if UPDATE__lambda==1
                                                     input->     A_D__OpenCL,,
                                                   #else
                                                     input->     E_U__OpenCL,,
                                                     input->     alpha__OpenCL,,
                                                     input->     beta_U__OpenCL,,
                                                   #endif
                                                   input  ->     B__OpenCL,,
                                                   #if UPDATE__lambda==1
                                                     input->     gammaBar_DD__OpenCL,[0],input ->     gammaBar_DD__OpenCL,[3],input ->     gammaBar_DD__OpenCL,[4],
                                                                                         input ->     gammaBar_DD__OpenCL,[1],input ->     gammaBar_DD__OpenCL,[5],
                                                                                                                               input ->     gammaBar_DD__OpenCL,[2],
                                                     input->     K__OpenCL,,
                                                     input->     ABar_DD__OpenCL    ,[0],input ->     ABar_DD__OpenCL    ,[3],input ->     ABar_DD__OpenCL    ,[4],
                                                                                         input ->     ABar_DD__OpenCL    ,[1],input ->     ABar_DD__OpenCL    ,[5],
                                                                                                                              input ->     ABar_DD__OpenCL    ,[2],
                                                     input->     GammaBar_U__OpenCL,,
                                                   #endif
                                                   D_T,,I_2_D_A,,I_D_A_2,,I_D_A,)
    #endif
    #if EQUATION==_0 || EQUATION==_5
      #if RADIATION_BOUNDARY || DISSIPATION==1
        N_COUT("  setReal lhs[0] mu")
        OPEN_CL_EXECUTE_2     (setReal            ,              lhs__OpenCL        ,[0],input ->     mu__OpenCL,) 																				 				  //----
      #endif																																																																											  //		|
      COUT("update__mu")																																																								 									 				  //		|
      OPEN_CL_EXECUTE_5_RD1   (update__mu				 ,output ->mu__OpenCL,,																																									 					  //		|
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],																																		        //<---
                                                   #endif
                                                   input  ->     lambda__OpenCL,,
                                                   D_T,,I_D_A_2,,I_D_A,)
    #endif

      //multi-particle Klein-Gordon equation
    #if EQUATION==_51
        //psi_pr
      static char text[20];
      F_P
      {
        sprintf(text,"psi%iR",p);
        #if RADIATION_BOUNDARY || DISSIPATION==1
          N_COUT("  setReal lhs[0] "<<text)
          OPEN_CL_EXECUTE_2   (setReal            ,              lhs__OpenCL        ,[0],input ->     psiR__OpenCL,[p]) 																						//----
        #endif																																																																											//		|
        COUT("update__"<<text)					  																																																				 								  //		|
        OPEN_CL_EXECUTE_4_RD1 (update__psiR       ,output ->     psiR__OpenCL,[p],																																								  //		|
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],																																					  //<---
                                                   #endif
                                                   input  ->d_t__psiR__OpenCL,[p],
                                                   D_T,,I_D_A,)
      }

        //psi_pi
      F_P
      {
        sprintf(text,"psi%iI",p);
        #if RADIATION_BOUNDARY || DISSIPATION==1
          N_COUT("  setReal lhs[0] "<<text)
          OPEN_CL_EXECUTE_2   (setReal            ,              lhs__OpenCL        ,[0],input ->     psiI__OpenCL,[p]) 																						//----
        #endif																																																																											//		|
        COUT("update__"<<text)					  																																																				 								  //		|
        OPEN_CL_EXECUTE_4_RD1 (update__psiI       ,output ->     psiI__OpenCL,[p],																																								  //		|
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],																																					  //<---
                                                   #endif
                                                   input  ->d_t__psiI__OpenCL,[p],
                                                   D_T,,I_D_A,)
      }

        //d_t psi_pr
      F_P
      {
        sprintf(text,"d_t__psi%iR",p);
        #if RADIATION_BOUNDARY || DISSIPATION==1
          N_COUT("  setReal lhs[0] "<<text)
          OPEN_CL_EXECUTE_2   (setReal            ,              lhs__OpenCL        ,[0],input ->     d_t__psiR__OpenCL,[p]) 																				//----
        #endif																																																																											//		|
        COUT("update__"<<text)					  																																																				 								  //		|
        OPEN_CL_EXECUTE_11_RD1(update__d_t__psiR  ,output ->     d_t__psiR__OpenCL,[p],																																						  //		|
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],																																					  //<---
                                                   #endif
                                                   input  ->     psiR__OpenCL,[p],
                                                   input  ->     psiI__OpenCL,[p],
                                                   input  ->d_t__psiI__OpenCL,[p],
                                                   input  ->     phi__OpenCL,,
                                                   input  ->     A_D__OpenCL,,
                                                   D_T,,I_2_D_A,,I_D_A_2,,I_D_A,,p,)
      }

        //d_t psi_pi
      F_P
      {
        sprintf(text,"d_t__psi%iI",p);
        #if RADIATION_BOUNDARY || DISSIPATION==1
          N_COUT("  setReal lhs[0] "<<text)
          OPEN_CL_EXECUTE_2   (setReal            ,              lhs__OpenCL        ,[0],input ->     d_t__psiI__OpenCL,[p]) 																				//----
        #endif																																																																											//		|
        COUT("update__"<<text)					  																																																				 								  //		|
        OPEN_CL_EXECUTE_11_RD1(update__d_t__psiI  ,output ->     d_t__psiI__OpenCL,[p],																																						  //		|
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],																																					  //<---
                                                   #endif
                                                   input  ->     psiR__OpenCL,[p],
                                                   input  ->     psiI__OpenCL,[p],
                                                   input  ->d_t__psiR__OpenCL,[p],
                                                   input  ->     phi__OpenCL,,
                                                   input  ->     A_D__OpenCL,,
                                                   D_T,,I_2_D_A,,I_D_A_2,,I_D_A,,p,)
      }
    #endif

      //electromagnetism
    #if (EQUATION==_1 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_51) && (RADIATION_BOUNDARY || DISSIPATION==1) || EQUATION==_12_EM \
        || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      N_COUT("  "
                 #ifndef USE_IMAGINARY_PART
                   "setReal"
                 #else
                   "setComplex"
                 #endif
                               " lhs[0] phi")
      OPEN_CL_EXECUTE_2       (
                               #ifndef USE_IMAGINARY_PART
                                 setReal
                               #else
                                 setComplex
                               #endif
                                                  ,              lhs__OpenCL        ,[0],input ->     phi__OpenCL,) 																								//----
    #endif																																																																												  //		|
    #if EQUATION==_1 || EQUATION==_01 || EQUATION==_51																																																						  //		|
      COUT("update__phi")																																																													 								  //		|
      OPEN_CL_EXECUTE_5_RD1   (update__phi        ,output ->     phi__OpenCL,,																																									  	//		|
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],																																		        //<---
                                                   #endif																																																					  //		|
                                                   input  ->     A_D__OpenCL,,																																											//		|
                                                   D_T,,I_2_D_A,,I_D_A,)																																														//		|
    #elif EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012  																																								  //		|
      COUT("update__phi")																																																													 								  //		|
      OPEN_CL_EXECUTE_15      (update__phi        ,output ->     phi__OpenCL,,        																																							//		|
                                                                 lhs__OpenCL        ,[0],																																		        //<---
                                                   input  ->     A_D__OpenCL,,																															            						//		|
                                                   input  ->     alpha__OpenCL,,																														            						//		|
                                                   input  ->     beta_U__OpenCL,,																														            					  //		|
                                                   input  ->     B__OpenCL,,																														            								//		|
                                                   input  ->     gammaBar_DD__OpenCL,[0],input ->     gammaBar_DD__OpenCL,[3],input ->     gammaBar_DD__OpenCL,[4], //		|
                                                                                         input ->     gammaBar_DD__OpenCL,[1],input ->     gammaBar_DD__OpenCL,[5], //		|
                                                                                                                              input ->     gammaBar_DD__OpenCL,[2], //		|
                                                   D_T,,I_2_D_A,,I_D_A,)																																														//		|
    #elif EQUATION==_012_KG || EQUATION==_012_C_KG    																																																						  //		|
      COUT("update__phi")																																																													 								  //		|
      OPEN_CL_EXECUTE_6_RD1   (update__phi        ,output ->     phi__OpenCL,,																																											//		|
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],																																		        //<---
                                                   #endif																																								    											  
                                                   input  ->     A_D__OpenCL,,																																								      
                                                   input  ->     Phi__OpenCL,,																																								      
                                                   D_T,,I_2_D_A,,I_D_A,)																																												    
    #endif
    #if (EQUATION==_1 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_51) && (RADIATION_BOUNDARY || DISSIPATION==1) || EQUATION==_12_EM \
        || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      N_COUT("  "
                 #ifndef USE_IMAGINARY_PART
                   "setReals"
                 #else
                   "setComplexes"
                 #endif
                 " lhs[0],lhs[1],lhs[2] A_D")
      OPEN_CL_EXECUTE_4       (
                               #ifndef USE_IMAGINARY_PART
                                 setReals
                               #else
                                 setComplexes
                               #endif
                                                  ,              lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //----
                                                   input  ->     A_D__OpenCL,)                                                                                      //    |
    #endif																																																																												  //    |
    #if EQUATION==_1 || EQUATION==_01 || EQUATION==_51																																																						  //    |
      COUT("update__A_D")																																																										 									      //		|
      OPEN_CL_EXECUTE_6_RD3   (update__A_D        ,output ->     A_D__OpenCL,,																																										  //    |
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                   #endif																																																					  //		|
                                                   input  ->     phi__OpenCL,,																																											//    |
                                                   input  ->     E_U__OpenCL,,																																											//    |
                                                   D_T,,I_2_D_A,,I_D_A,)																																														//    |
    #elif EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012																																							  	  //    |
      COUT("update__A_D")																																																										 									      //		|
      OPEN_CL_EXECUTE_18      (update__A_D        ,output ->     A_D__OpenCL,,        																																							//    |
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                   input  ->     phi__OpenCL,,        																																							//    |
                                                   input  ->     E_U__OpenCL,,        																																							//    |
                                                   input  ->     alpha__OpenCL,,        																																						//    |
                                                   input  ->     beta_U__OpenCL,,        																																					  //    |
                                                   input  ->     B__OpenCL,,        																																								//    |
                                                   input  ->     gammaBar_DD__OpenCL,[0],input ->     gammaBar_DD__OpenCL,[3],input ->     gammaBar_DD__OpenCL,[4], //    |
                                                                                         input ->     gammaBar_DD__OpenCL,[1],input ->     gammaBar_DD__OpenCL,[5], //    |
                                                                                                                              input ->     gammaBar_DD__OpenCL,[2], //    |
                                                   D_T,,I_2_D_A,,I_D_A,)																																														//    |
    #elif EQUATION==_012_KG || EQUATION==_012_C_KG																																																								  //    |
      COUT("update__A_D")																																																										 									      //		|
      OPEN_CL_EXECUTE_7_RD3   (update__A_D        ,output ->     A_D__OpenCL,,																																										  //    |
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                   #endif																																										  											
                                                   input  ->     phi__OpenCL,,																																										  
                                                   input  ->     E_U__OpenCL,,																																										  
                                                   input  ->     Phi__OpenCL,,																																										  
                                                   D_T,,I_2_D_A,,I_D_A,)
    #endif
    #if    (EQUATION==_1 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_51) && (RADIATION_BOUNDARY || DISSIPATION==1)\
        || EQUATION==_12_EM || (EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012) && UPDATE__E_U==0
      N_COUT("  "
                 #ifndef USE_IMAGINARY_PART
                   "setReals"
                 #else
                   "setComplexes"
                 #endif
                 " lhs[0],lhs[1],lhs[2] E_U")
      OPEN_CL_EXECUTE_4       (
                               #ifndef USE_IMAGINARY_PART
                                 setReals
                               #else
                                 setComplexes
                               #endif
                                                  ,              lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //----
                                                   input  ->     E_U__OpenCL,)                                                                                      //    |
    #endif																																																																												  //    |
    #if EQUATION==_1																																																																							  //    |
      COUT("update__E_U")																																																										 									 		  //		|
      OPEN_CL_EXECUTE_5_RD3   (update__E_U        ,output ->     E_U__OpenCL,,																																											//    |
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                   #endif																																																					  //		|
                                                   input  ->     A_D__OpenCL,,																																											//		|
                                                   D_T,,I_2_D_A,,I_D_A,)																																									          //		|
    #elif EQUATION==_01																																																																						  //		|
      COUT("update__E_U")																																																										 									 		  //		|
      OPEN_CL_EXECUTE_6_RD3   (update__E_U        ,output ->     E_U__OpenCL,,																																										  //		|
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                   #endif																																																					  //		|
                                                   input  ->     lambda__OpenCL,,																																									  //		|
                                                   input  ->     A_D__OpenCL,,																																											//		|
                                                   D_T,,I_2_D_A,,I_D_A,)																																									          //		|
    #elif EQUATION==_12_EM ||	EQUATION==_12 && UPDATE__E_U==0																																																			  //		|
      COUT("update__E_U")																																																										 									 		  //		|
      OPEN_CL_EXECUTE_17      (update__E_U        ,output ->     E_U__OpenCL,,																																											//		|
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                   input  ->     A_D__OpenCL,,																																											//		|
                                                   input  ->     alpha__OpenCL,,																																										//		|
                                                   input  ->     beta_U__OpenCL,,																																									  //		|
                                                   input  ->     B__OpenCL,,																																												//		|
                                                   input  ->     gammaBar_DD__OpenCL,[0],input ->     gammaBar_DD__OpenCL,[3],input ->     gammaBar_DD__OpenCL,[4], //		|
                                                                                         input ->     gammaBar_DD__OpenCL,[1],input ->     gammaBar_DD__OpenCL,[5], //		|
                                                                                                                              input ->     gammaBar_DD__OpenCL,[2], //		|
                                                   D_T,,I_2_D_A,,I_D_A,)																																									          //		|
    #elif    EQUATION==_12 && UPDATE__E_U==1 && (INTEGRATOR==0 || INTEGRATOR==2)                                                                                    /*    |*/\
          || (EQUATION==_012 || EQUATION==_C_012) && (UPDATE__E_U==0 || INTEGRATOR==0 || INTEGRATOR==2)							                                                //		|
      COUT("update__E_U")																																																										 									 		  //		|
      #if UPDATE__E_U==0																																																																				    //    |
        OPEN_CL_EXECUTE_18    (       					 																																																										//    |
      #else																	  																																																										  //    |
        OPEN_CL_EXECUTE_21    (          					 																																																								  //    |
      #endif 																																																		 																									  //    |
                               update__E_U        ,output ->     E_U__OpenCL,,																																											//		|
                                                   #if UPDATE__E_U==0																																										 					  //		|
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                     input->     lambda__OpenCL,,																																					          //		|
                                                   #else																																										 												//		|
                                                     input->     phi__OpenCL,,																																											//		|
                                                   #endif																																										 											  //		|
                                                   input  ->     A_D__OpenCL,,																																											//		|
                                                   #if UPDATE__E_U==0																																										 					  //		|
                                                     input->     alpha__OpenCL,,																																						 				//		|
                                                     input->     beta_U__OpenCL,,																																						 			  //		|
                                                   #endif																																										 											  //		|
                                                   input  ->     B__OpenCL,,																																												//		|
                                                   input  ->     gammaBar_DD__OpenCL,[0],input ->     gammaBar_DD__OpenCL,[3],input ->     gammaBar_DD__OpenCL,[4], //		|
                                                                                         input ->     gammaBar_DD__OpenCL,[1],input ->     gammaBar_DD__OpenCL,[5], //		|
                                                                                                                              input ->     gammaBar_DD__OpenCL,[2], //		|
                                                   #if UPDATE__E_U==1																																										 					  //		|
                                                     input->     K__OpenCL,,																																												//		|
                                                     input->     ABar_DD__OpenCL    ,[0],input ->     ABar_DD__OpenCL    ,[3],input ->     ABar_DD__OpenCL    ,[4], //		|
                                                                                         input ->     ABar_DD__OpenCL    ,[1],input ->     ABar_DD__OpenCL    ,[5], //		|
                                                                                                                              input ->     ABar_DD__OpenCL    ,[2], //		|
                                                     input->     GammaBar_U__OpenCL,,																																							  //    |
                                                   #endif																																										 											  //		|
                                                   D_T,,I_2_D_A,,I_D_A,)																																									          //		|
    #elif EQUATION==_012_KG	|| EQUATION==_012_C_KG																																																								  //		|
      COUT("update__E_U")																																																										 									 		  //		|
      OPEN_CL_EXECUTE_7_RD3   (update__E_U        ,output ->     E_U__OpenCL,,																																											//		|
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                   #endif																																																					  //    |
                                                   input  ->     lambda__OpenCL,,																																								    //    |
                                                   input  ->     A_D__OpenCL,,																																								 			//    |
                                                   input  ->     Phi__OpenCL,,																																								 			//    |
                                                   D_T,,I_2_D_A,,I_D_A,)																																								 						//    |
    #elif EQUATION==_51																																								 																														  //    |
      COUT("update__E_U")																																																										 									 		  //		|
      #if PARTICLES==1																																 									 		 	 																											//		|
        OPEN_CL_EXECUTE_9_RD3	(																															 									 		  																								//		|
      #elif PARTICLES==2																																 									 		  																										//		|
        OPEN_CL_EXECUTE_13_RD3(		    																												 									 		 	 																						  //		|
      #else																																 									 		 																																	  //		|
        OPEN_CL_EXECUTE_17_RD3(																																 									 		  																							//		|
      #endif																																 									 		  																																//		|
                               update__E_U        ,output ->     E_U__OpenCL,,																																											//		|
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                   #endif
                                                   input  ->     A_D__OpenCL,,
                                                   input  ->     psiR__OpenCL,[0],
                                                   input  ->     psiI__OpenCL,[0],
                                                   input  ->d_t__psiR__OpenCL,[0],
                                                   input  ->d_t__psiI__OpenCL,[0],
                                                   #if PARTICLES>=2
                                                     input->     psiR__OpenCL,[1],
                                                     input->     psiI__OpenCL,[1],
                                                     input->d_t__psiR__OpenCL,[1],
                                                     input->d_t__psiI__OpenCL,[1],
                                                   #endif
                                                   #if PARTICLES>=3
                                                     input->     psiR__OpenCL,[2],
                                                     input->     psiI__OpenCL,[2],
                                                     input->d_t__psiR__OpenCL,[2],
                                                     input->d_t__psiI__OpenCL,[2],
                                                   #endif
                                                   D_T,,I_2_D_A,,I_D_A,)
    #endif

      //gravitation
    #if EQUATION==_012_KG || EQUATION==_012_C_KG
      #if RADIATION_BOUNDARY || DISSIPATION==1
        N_COUT("  "
                   #ifndef USE_IMAGINARY_PART
                     "setReal"
                   #else
                     "setComplex"
                   #endif
                                 " lhs[0] Phi")
        OPEN_CL_EXECUTE_2     (
                               #ifndef USE_IMAGINARY_PART
                                 setReal          
                               #else
                                 setComplex       
                               #endif
                                                  ,               lhs__OpenCL        ,[0],input ->     Phi__OpenCL,) 																								//----
      #endif																																																																											  //		|
      COUT("update__Phi")																																																																				    //		|
      OPEN_CL_EXECUTE_5_RD1   (update__Phi        ,output ->     Phi__OpenCL,,																																											//		|
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],																																					  //<---
                                                   #endif
                                                   input  ->d_t__Phi__OpenCL,,
                                                   D_T,,I_2_D_A,,I_D_A,)
    #endif
    #if (EQUATION==_012_KG || EQUATION==_012_C_KG) && (RADIATION_BOUNDARY || DISSIPATION==1)
      N_COUT("  "
                 #ifndef USE_IMAGINARY_PART
                   "setReal"
                 #else
                   "setComplex"
                 #endif
                               " lhs[0] d_t__Phi")
      OPEN_CL_EXECUTE_2       (
                               #ifndef USE_IMAGINARY_PART
                                 setReal          
                               #else
                                 setComplex       
                               #endif
                                                  ,              lhs__OpenCL        ,[0],input ->d_t__Phi__OpenCL,) 																								//----
    #endif																																																																											    //		|
    #if EQUATION==_012_KG	|| EQUATION==_012_C_KG																																																							      //		|
      COUT("update__d_t__Phi")																																																																	    //		|
      OPEN_CL_EXECUTE_10      (update__d_t__Phi   ,output ->d_t__Phi__OpenCL,,																																										  //		|
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],																																					  //<---
                                                   #else								  																																													
                                                      input->d_t__Phi__OpenCL,, //here the lhs argument but not the lhs ancillary field is required							    
                                                   #endif																																																					  
                                                   input  ->     lambda__OpenCL,,																																								    
                                                   input  ->     phi__OpenCL,,																																								      
                                                   input  ->     A_D__OpenCL,,																																								      
                                                   input  ->     Phi__OpenCL,,																																								      
                                                   D_T,,I_2_D_A,,I_D_A_2,,I_D_A,)																																								    
    #endif
    #if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      N_COUT("  "
                 #ifndef USE_IMAGINARY_PART
                   "setReals"
                 #else
                   "setComplexes"
                 #endif
                                 " lhs[0],lhs[1],lhs[2] GammaBar_U")
      OPEN_CL_EXECUTE_4       (
                               #ifndef USE_IMAGINARY_PART
                                 setReals
                               #else
                                 setComplexes
                               #endif
                                                  ,              lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //----
                                                   input  ->     GammaBar_U__OpenCL,)                                                                               //    |
      COUT("update__GammaBar_U")																																																																    //		|
      #if EQUATION==_2																																																																						  //    |
        OPEN_CL_EXECUTE_25    (          					 																																																								  //    |
      #elif EQUATION==_12_EM							  																																																											  //    |
        OPEN_CL_EXECUTE_27    (          					 																																																								  //    |
      #else																  																																																											  //    |
        OPEN_CL_EXECUTE_28    (          					 																																																								  //    |
      #endif 																																																		 																									  //    |
                               update__GammaBar_U ,output ->     GammaBar_U__OpenCL,,																																							  //    |
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                                 d_t__GammaBar_U__OpenCL,,																																					//--------
                                                   #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012  																												//        |
                                                      input->     phi__OpenCL,,																																										  //        |
                                                   #endif																																																  				  //        |
                                                   #if EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012																			//        |
                                                      input->     A_D__OpenCL,,																																										  //        |
                                                     input->     E_U__OpenCL,,																																											//        |
                                                   #endif																																																  				  //        |
                                                   input  ->     alpha__OpenCL,,																																										//        |
                                                   input  ->     beta_U__OpenCL,,																																									  //        |
                                                   input  ->     B__OpenCL,,																																												//        |
                                                   input  ->     gammaBar_DD__OpenCL,[0],input ->     gammaBar_DD__OpenCL,[3],input ->     gammaBar_DD__OpenCL,[4], //        |
                                                                                         input ->     gammaBar_DD__OpenCL,[1],input ->     gammaBar_DD__OpenCL,[5], //        |
                                                                                                                              input ->     gammaBar_DD__OpenCL,[2], //        |
                                                   input  ->     K__OpenCL,,				        																																				//        |
                                                   input  ->     ABar_DD__OpenCL    ,[0],input ->     ABar_DD__OpenCL    ,[3],input ->     ABar_DD__OpenCL    ,[4], //        |
                                                                                         input ->     ABar_DD__OpenCL    ,[1],input ->     ABar_DD__OpenCL    ,[5], //        |
                                                                                                                              input ->     ABar_DD__OpenCL    ,[2], //        |
                                                   D_T,,I_2_D_A,,I_D_A_2,,I_D_A,)	       																																					  //        |
      N_COUT("  "																																																						                                        //        |
                 #ifndef USE_IMAGINARY_PART																																																						              //        |
                   "setReal"																																																						                            //        |
                 #else																																																						                                  //        |
                   "setComplex"																																																						                          //        |
                 #endif																																																											                        //        |
                               " lhs[0] alpha")																																																											//        |
      OPEN_CL_EXECUTE_2       (                                                                                                                                     //        |
                               #ifndef USE_IMAGINARY_PART                                                                                                           //        |
                                 setReal                                                                                                                            //        |
                               #else                                                                                                                                //        |
                                 setComplex                                                                                                                         //        |
                               #endif                                                                                                                               //        |
                                                  ,              lhs__OpenCL        ,[0],input ->     alpha__OpenCL,)																				        //----    |
      COUT("update__alpha")																																																																	        //		|   |
      OPEN_CL_EXECUTE_7       (update__alpha      ,output ->     alpha__OpenCL,,                                                                                    //    |   |
                                                                 lhs__OpenCL        ,[0],																																		        //<---    |
                                                   input  ->     beta_U__OpenCL,,				        																																	  //        |
                                                   input  ->     K__OpenCL,,				        																																				//        |
                                                   D_T,,I_2_D_A,,I_D_A,)	        																																									//        |
      #if SLICING__beta_U==2 || RADIATION_BOUNDARY || DISSIPATION==1		        																																									  //        |
        N_COUT("  "		        																																									                                                    //        |
                   #ifndef USE_IMAGINARY_PART																																	                                                      //        |
                     "setReals"																																	                                                                    //        |
                   #else																																	                                                                          //        |
                     "setComplexes"																																	                                                                //        |
                   #endif																																	                                                                          //        |
                                   " lhs[0],lhs[1],lhs[2] beta_U")																																																  //        |
        OPEN_CL_EXECUTE_4     (                                                                                                                                     //        |
                               #ifndef USE_IMAGINARY_PART                                                                                                           //        |
                                 setReals                                                                                                                           //        |
                               #else                                                                                                                                //        |
                                 setComplexes                                                                                                                       //        |
                               #endif                                                                                                                               //        |
                                                  ,              lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //----    |
                                                   input  ->     beta_U__OpenCL,)                                                                                   //    |   |
      #endif																																												                                                                //    |   |
      N_COUT("update__beta_U")																																																																	      //		|   |
      #if !(SLICING__beta_U==2 || RADIATION_BOUNDARY || DISSIPATION==1) 													                                                                  //    |   |
        OPEN_CL_EXECUTE_5		  (																						                                                               													  //    |   |
      #else																									                                                               																				  //    |   |
        OPEN_CL_EXECUTE_8		  (																						                                                               													  //    |   |
      #endif																									                                                               																			  //    |   |
                               update__beta_U     ,output ->     beta_U__OpenCL,,																																									  //    |   |
                                                   #if SLICING__beta_U==2 || RADIATION_BOUNDARY || DISSIPATION==1																									  //		|   |
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---    |
                                                   #endif																																										 											  //        |
                                                   input  ->     b_U__OpenCL,,																																											//        |
                                                   D_T,,I_2_D_A,,I_D_A,)    											 																																	//        |
      #if SLICING__beta_U==2 || RADIATION_BOUNDARY || DISSIPATION==1  	        																																									  //        |
        N_COUT("  "																																	                                                                                //        |
                   #ifndef USE_IMAGINARY_PART																																	                                                      //        |
                     "setReals"																																	                                                                    //        |
                   #else																																	                                                                          //        |
                     "setComplexes"																																	                                                                //        |
                   #endif																																	                                                                          //        |
                                   " lhs[0],lhs[1],lhs[2] b_U")								    																																								  //        |
        OPEN_CL_EXECUTE_4     (                                                                                                                                     //        |
                               #ifndef USE_IMAGINARY_PART                                                                                                           //        |
                                 setReals                                                                                                                           //        |
                               #else                                                                                                                                //        |
                                 setComplexes                                                                                                                       //        |
                               #endif                                                                                                                               //        |
                                                  ,              lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //----    |
                                                   input  ->     b_U__OpenCL,)                                                                                      //    |   |
      #endif																																												                                                                //    |   |
      COUT("update__b_U")							    																																																											    //		|   |
      #if SLICING__beta_U!=2 && !(RADIATION_BOUNDARY || DISSIPATION==1)													                                                                    //    |   |
        OPEN_CL_EXECUTE_7		  (																						                                                               													  //    |   |
      #elif SLICING__beta_U!=2 && (RADIATION_BOUNDARY || DISSIPATION==1) 															                                                              //    |   |
        OPEN_CL_EXECUTE_9		  (																						                                                               													  //    |   |
      #else																					                                                               													 											  //    |   |
        OPEN_CL_EXECUTE_10	  (																						                                                               													  //    |   |
      #endif																									                                                               																			  //    |   |
                               update__b_U        ,output ->     b_U__OpenCL,,                                                                                      //    |   |
                                                   #if SLICING__beta_U==2 || RADIATION_BOUNDARY || DISSIPATION==1																									  //	  |   |
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---    |
                                                   #else  																																										 											//        |
                                                     input->     b_U__OpenCL,, //here the lhs argument but not the lhs ancillary field is required									//        |
                                                   #endif																																										 											  //        |
                                                   #if SLICING__beta_U==2                      																																		  //		    |
                                                     input->     beta_U__OpenCL,,              																																		  //		    |
                                                   #endif																																										 											  //        |
                                                                 d_t__GammaBar_U__OpenCL,,																																					//<-------
                                                   eta,,D_T,,I_2_D_A,,I_D_A,)
      N_COUT("  "
                 #ifndef USE_IMAGINARY_PART																																																						              
                   "setReal"																																																						                            
                 #else																																																						                                  
                   "setComplex"																																																						                          
                 #endif																																																											                        
                               " lhs[0] B")
      OPEN_CL_EXECUTE_2       (
                               #ifndef USE_IMAGINARY_PART                                                                                                           
                                 setReal                                                                                                                            
                               #else                                                                                                                                
                                 setComplex                                                                                                                         
                               #endif                                                                                                                               
                                                  ,              lhs__OpenCL        ,[0],input ->     B__OpenCL,)																				            //----
      COUT("update__B")							    																																																											      //		|
      OPEN_CL_EXECUTE_8       (update__B          ,output ->     B__OpenCL,,																																												//    |
                                                                 lhs__OpenCL        ,[0],																																		        //<---
                                                   input  ->     alpha__OpenCL,,
                                                   input  ->     beta_U__OpenCL,,
                                                   input  ->     K__OpenCL,,
                                                   D_T,,I_2_D_A,,I_D_A,)
      N_COUT("  "
                 #ifndef USE_IMAGINARY_PART																																																						              
                   "setReal"																																																						                            
                 #else																																																						                                  
                   "setComplex"																																																						                          
                 #endif																																																											                        
                               " lhs[0],...,lhs[5] gammaBar_DD")
      F_A6 OPEN_CL_EXECUTE_2  (
                               #ifndef USE_IMAGINARY_PART                                                                                                           
                                 setReal                                                                                                                            
                               #else                                                                                                                                
                                 setComplex                                                                                                                         
                               #endif                                                                                                                               
                                                  ,              lhs__OpenCL        ,[A],input ->     gammaBar_DD__OpenCL,[A])																      //----
      COUT("update__gammaBar_DD")							 																																																									    //	  |
      OPEN_CL_EXECUTE_23      (update__gammaBar_DD,output ->     gammaBar_DD__OpenCL,[0],output->     gammaBar_DD__OpenCL,[3],output->     gammaBar_DD__OpenCL,[4], //    |
                                                                                         output->     gammaBar_DD__OpenCL,[1],output->     gammaBar_DD__OpenCL,[5], //    |
                                                                                                                              output->     gammaBar_DD__OpenCL,[2], //    |
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[3],             lhs__OpenCL        ,[4], //<---
                                                                                                      lhs__OpenCL        ,[1],             lhs__OpenCL        ,[5],
                                                                                                                                           lhs__OpenCL        ,[2],
                                                   input  ->     alpha__OpenCL,,
                                                   input  ->     beta_U__OpenCL,,
                                                   input  ->     ABar_DD__OpenCL    ,[0],input ->     ABar_DD__OpenCL    ,[3],input ->     ABar_DD__OpenCL    ,[4],
                                                                                         input ->     ABar_DD__OpenCL    ,[1],input ->     ABar_DD__OpenCL    ,[5],
                                                                                                                              input ->     ABar_DD__OpenCL    ,[2],
                                                   D_T,,I_2_D_A,,I_D_A,)
      N_COUT("  "
                 #ifndef USE_IMAGINARY_PART																																																						              
                   "setReal"																																																						                            
                 #else																																																						                                  
                   "setComplex"																																																						                          
                 #endif																																																											                        
                               " lhs[0] K")
      OPEN_CL_EXECUTE_2       (
                               #ifndef USE_IMAGINARY_PART                                                                                                           
                                 setReal                                                                                                                            
                               #else                                                                                                                                
                                 setComplex                                                                                                                         
                               #endif                                                                                                                               
                                                  ,              lhs__OpenCL        ,[0],input ->     K__OpenCL,)																				            //----
      COUT("update__K")							    																																																									          //	  |
      #if EQUATION==_2																																																																						  //    |
        OPEN_CL_EXECUTE_22    (          					 																																																								  //    |
      #elif EQUATION==_12_EM || EQUATION==_12																																																											  //    |
        OPEN_CL_EXECUTE_24    (          					 																																																								  //    |
      #else 																																																		 																									  //    |
        OPEN_CL_EXECUTE_25    (          					 																																																								  //    |
      #endif 																																																		 																									  //    |
                               update__K          ,output ->     K__OpenCL,,																																											  //    |
                                                                 lhs__OpenCL        ,[0],																																		        //<---
                                                   #if EQUATION==_012 || EQUATION==_C_012
                                                     input->     lambda__OpenCL,,
                                                   #endif
                                                   #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
                                                      input->     phi__OpenCL,,
                                                   #endif
                                                   #if EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
                                                      input->     A_D__OpenCL,,
                                                   #endif
                                                   #if EQUATION==_12_EM
                                                      input->     E_U__OpenCL,,
                                                   #endif
                                                   input  ->     alpha__OpenCL,,
                                                   input  ->     beta_U__OpenCL,,
                                                   input  ->     B__OpenCL,,
                                                   input  ->     gammaBar_DD__OpenCL,[0],input ->     gammaBar_DD__OpenCL,[3],input ->     gammaBar_DD__OpenCL,[4],
                                                                                         input ->     gammaBar_DD__OpenCL,[1],input ->     gammaBar_DD__OpenCL,[5],
                                                                                                                              input ->     gammaBar_DD__OpenCL,[2],
                                                   input  ->     ABar_DD__OpenCL    ,[0],input ->     ABar_DD__OpenCL    ,[3],input ->     ABar_DD__OpenCL    ,[4],
                                                                                         input ->     ABar_DD__OpenCL    ,[1],input ->     ABar_DD__OpenCL    ,[5],
                                                                                                                              input ->     ABar_DD__OpenCL    ,[2],
                                                   input  ->     GammaBar_U__OpenCL,,
                                                   D_T,,I_2_D_A,,I_D_A_2,,I_D_A,)
      N_COUT("  "
                 #ifndef USE_IMAGINARY_PART																																																						              
                   "setReal"																																																						                            
                 #else																																																						                                  
                   "setComplex"																																																						                          
                 #endif																																																											                        
                               " lhs[0-5] ABar_DD")
      F_A6 OPEN_CL_EXECUTE_2  (
                               #ifndef USE_IMAGINARY_PART                                                                                                           
                                 setReal                                                                                                                            
                               #else                                                                                                                                
                                 setComplex                                                                                                                         
                               #endif                                                                                                                               
                                                  ,              lhs__OpenCL        ,[A],input ->     ABar_DD__OpenCL    ,[A])																      //----
      COUT("update__ABar")							    																																																							          //		|
      #if EQUATION==_2																																																																						  //    |
        OPEN_CL_EXECUTE_27    (          					 																																																								  //    |
      #else																	  																																																										  //    |
        OPEN_CL_EXECUTE_29    (          					 																																																								  //    |
      #endif 																																																		 																									  //    |
                               update__ABar_DD    ,output ->     ABar_DD__OpenCL    ,[0],output->     ABar_DD__OpenCL    ,[3],output->     ABar_DD__OpenCL    ,[4], //    |
                                                                                         output->     ABar_DD__OpenCL    ,[1],output->     ABar_DD__OpenCL    ,[5], //    |
                                                                                                                              output->     ABar_DD__OpenCL    ,[2], //    |
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[3],             lhs__OpenCL        ,[4], //<---
                                                                                                      lhs__OpenCL        ,[1],             lhs__OpenCL        ,[5],
                                                                                                                                           lhs__OpenCL        ,[2],
                                                   #if EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
                                                      input->     phi__OpenCL,,
                                                   #endif
                                                   #if EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
                                                      input->     A_D__OpenCL,,
                                                   #endif
                                                   #if EQUATION==_12_EM
                                                     input->     E_U__OpenCL,,
                                                   #endif
                                                   input  ->     alpha__OpenCL,,
                                                   input  ->     beta_U__OpenCL,,
                                                   input  ->     B__OpenCL,,
                                                   input  ->     gammaBar_DD__OpenCL,[0],input ->     gammaBar_DD__OpenCL,[3],input ->     gammaBar_DD__OpenCL,[4],
                                                                                         input ->     gammaBar_DD__OpenCL,[1],input ->     gammaBar_DD__OpenCL,[5],
                                                                                                                              input ->     gammaBar_DD__OpenCL,[2],
                                                   input  ->     K__OpenCL,,
                                                   input  ->     GammaBar_U__OpenCL,,
                                                   D_T,,I_2_D_A,,I_D_A_2,,I_D_A,)
    #endif

      //weak interaction
    #if EQUATION==_3
      #if RADIATION_BOUNDARY || DISSIPATION==1
        N_COUT("  setReals lhs[0],lhs[1],lhs[2] phi_U")
        OPEN_CL_EXECUTE_4     (setReals           ,              lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //----
                                                   input  ->     phi_U__OpenCL,)                                                                                    //    |
      #endif																																																																											  //		|
      COUT("update__phi_U")							    																																																						            //		|
      OPEN_CL_EXECUTE_7_RD3   (update__phi_U      ,output ->     phi_U__OpenCL,,																																										//		|
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                   #endif
                                                   input  ->     B_UD__OpenCL       ,[0],input ->     B_UD__OpenCL       ,[1],input ->     B_UD__OpenCL       ,[2],
                                                   D_T,,I_2_D_A,,I_D_A,)
      #if RADIATION_BOUNDARY || DISSIPATION==1
        N_COUT("  setReals lhs[0],lhs[1],lhs[2] B_UD[0]")
        OPEN_CL_EXECUTE_4     (setReals           ,              lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //----
                                                   input  ->     B_UD__OpenCL,[0])                                                                                  //    |
      #endif																																																																											  //    |
      COUT("update__B1_D")						    																																																							            //		|
      OPEN_CL_EXECUTE_8_RD3   (update__B1_D       ,output ->     B_UD__OpenCL       ,[0],	  																																			  //    |
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                   #endif
                                                   input  ->     phi_U__OpenCL,,
                                                                                         input ->     B_UD__OpenCL       ,[1],input ->     B_UD__OpenCL       ,[2],
                                                   input  ->     E_UU__OpenCL       ,[0],
                                                   D_T,,I_2_D_A,,I_D_A,)
      #if RADIATION_BOUNDARY || DISSIPATION==1
        N_COUT("  setReals lhs[0],lhs[1],lhs[2] B_UD[1]")
        OPEN_CL_EXECUTE_4     (setReals           ,              lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //----
                                                   input  ->     B_UD__OpenCL,[1])                                                                                  //    |
      #endif																																																																											  //    |
      COUT("update__B2_D")						    																																																							            //		|
      OPEN_CL_EXECUTE_8_RD3   (update__B2_D       ,output ->     B_UD__OpenCL       ,[1],	  																																			  //    |
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                   #endif
                                                   input  ->     phi_U__OpenCL,,
                                                   input  ->     B_UD__OpenCL       ,[0],																		 input ->     B_UD__OpenCL       ,[2],
                                                                                         input ->     E_UU__OpenCL       ,[1],
                                                   D_T,,I_2_D_A,,I_D_A,)
      #if RADIATION_BOUNDARY || DISSIPATION==1
        N_COUT("  setReals lhs[0],lhs[1],lhs[2] B_UD[2]")
        OPEN_CL_EXECUTE_4     (setReals           ,              lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //----
                                                   input  ->     B_UD__OpenCL,[2])                                                                                  //    |
      #endif																																																																											  //    |
      COUT("update__B3_D")						    																																																							            //		|
      OPEN_CL_EXECUTE_8_RD3   (update__B3_D       ,output ->     B_UD__OpenCL       ,[2],	  																																			  //    |
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                   #endif
                                                   input  ->     phi_U__OpenCL,,
                                                   input  ->     B_UD__OpenCL       ,[0],input ->     B_UD__OpenCL       ,[1],
                                                                                                                              input ->     E_UU__OpenCL       ,[2],
                                                   D_T,,I_2_D_A,,I_D_A,)
      #if RADIATION_BOUNDARY || DISSIPATION==1
        N_COUT("  setReals lhs[0],lhs[1],lhs[2] E_UU[0]")
        OPEN_CL_EXECUTE_4     (setReals           ,              lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //----
                                                   input  ->     E_UU__OpenCL,[0])                                                                                  //    |
      #endif																																																																											  //    |
      COUT("update__E1_U")						    																																																							            //		|
      OPEN_CL_EXECUTE_11_RD3  (update__E1_U       ,output ->     E_UU__OpenCL       ,[0],	  																																			  //    |
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                   #endif
                                                   input  ->     phi_U__OpenCL,,
                                                   input  ->     B_UD__OpenCL       ,[0],input ->     B_UD__OpenCL       ,[1],input ->     B_UD__OpenCL       ,[2],
                                                                                         input ->     E_UU__OpenCL       ,[1],input ->     E_UU__OpenCL       ,[2],
                                                   D_T,,I_2_D_A,,I_D_A_2,,I_D_A,)
      #if RADIATION_BOUNDARY || DISSIPATION==1
        N_COUT("  setReals lhs[0],lhs[1],lhs[2] E_UU[1]")
        OPEN_CL_EXECUTE_4     (setReals           ,              lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //----
                                                   input  ->     E_UU__OpenCL,[1])                                                                                  //    |
      #endif																																																																											  //    |
      COUT("update__E2_U")						    																																																							            //		|
      OPEN_CL_EXECUTE_11_RD3  (update__E2_U       ,output ->     E_UU__OpenCL       ,[1],	  																																			  //    |
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                   #endif
                                                   input  ->     phi_U__OpenCL,,
                                                   input  ->     B_UD__OpenCL       ,[0],input ->     B_UD__OpenCL       ,[1],input ->     B_UD__OpenCL       ,[2],
                                                   input  ->     E_UU__OpenCL       ,[0],																		 input ->     E_UU__OpenCL       ,[2],
                                                   D_T,,I_2_D_A,,I_D_A_2,,I_D_A,)
      #if RADIATION_BOUNDARY || DISSIPATION==1
        N_COUT("  setReals lhs[0],lhs[1],lhs[2] E_UU[2]")
        OPEN_CL_EXECUTE_4     (setReals           ,              lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //----
                                                   input  ->     E_UU__OpenCL,[2])                                                                                  //    |
      #endif																																																																											  //    |
      COUT("update__E3_U")						    																																																							            //		|
      OPEN_CL_EXECUTE_11_RD3  (update__E3_U       ,output ->     E_UU__OpenCL       ,[2],	  																																			  //    |
                                                   #if RADIATION_BOUNDARY || DISSIPATION==1																																				  //		|
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                   #endif
                                                   input  ->     phi_U__OpenCL,,
                                                   input  ->     B_UD__OpenCL       ,[0],input ->     B_UD__OpenCL       ,[1],input ->     B_UD__OpenCL       ,[2],
                                                   input  ->     E_UU__OpenCL       ,[0],input ->     E_UU__OpenCL       ,[1],
                                                   D_T,,I_2_D_A,,I_D_A_2,,I_D_A,)
    #endif

      //hydrodynamics
    #if EQUATION==_4
      N_COUT("  setReal lhs[0] rho")
      OPEN_CL_EXECUTE_2       (setReal            ,              lhs__OpenCL        ,[0],input ->     rho__OpenCL,) 																						    //----
      COUT("update__rho")						    																																																							              //		|
      OPEN_CL_EXECUTE_6       (update__rho        ,output ->     rho__OpenCL,,																																									   	//		|
                                                                 lhs__OpenCL        ,[0], 																																	 				//<---
                                                   input  ->     v_U__OpenCL,,
                                                   D_T,,I_2_D_A,,I_D_A,)
      N_COUT("  setReals lhs[0],lhs[1],lhs[2] v_U")
      OPEN_CL_EXECUTE_4       (setReals           ,              lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //----
                                                   input  ->     v_U__OpenCL,)                                                                                      //    |
      COUT("update__v_U")						    																																																							              //	  |
      OPEN_CL_EXECUTE_10      (update__v_U        ,output ->     v_U__OpenCL,,																																									   	//	  |
                                                                 lhs__OpenCL        ,[0],             lhs__OpenCL        ,[1],             lhs__OpenCL        ,[2], //<---
                                                   input  ->     rho__OpenCL,,
                                                   input  ->     p__OpenCL,,
                                                   D_T,,I_2_D_A,,I_D_A_2,,I_D_A,)
      #if EQUATION_OF_STATE==0
        N_COUT("  setReal lhs[0] p")
        OPEN_CL_EXECUTE_2     (setReal            ,              lhs__OpenCL        ,[0],input ->     p__OpenCL,) 			  																			    //----
      #elif INTEGRATOR==0 || INTEGRATOR==2 																																																												  //    |
        COUT("")																																																												 												    //    |
      #endif																																																																											  //    |
      #if EQUATION_OF_STATE==0 || INTEGRATOR==0 || INTEGRATOR==2																																																    //    |
        COUT("update__p")						    																																																							              //		|
        #if EQUATION_OF_STATE==0																																																																	  //    |
          OPEN_CL_EXECUTE_6   (  																																																																    //    |
        #else 																																																																		   							  //    |
          OPEN_CL_EXECUTE_5   (  																																																																	  //    |
        #endif    																																																																		 						  //    |
                               update__p          ,output ->     p__OpenCL,,																																									      //		|
                                                   #if EQUATION_OF_STATE==0																																									     	  //		|
                                                                 lhs__OpenCL        ,[0], 																																	 			  //<---
                                                   #endif
                                                   #if EQUATION_OF_STATE==1
                                                     input->     rho__OpenCL,,
                                                   #endif
                                                   #if EQUATION_OF_STATE==0
                                                     input->     v_U__OpenCL,,
                                                   #endif
                                                   D_T,,I_2_D_A,,I_D_A,)
      #endif
    #endif
  #else
      //neoclassical quantum mechanics
    #if EQUATION==0
        //particles
      COUT("update__x")
      OPEN_CL_EXECUTE_3       (update__x          ,output->      x__OpenCL          ,   ,input ->     v__OpenCL          ,   ,D_T,)
      COUT("limit__x")
      OPEN_CL_EXECUTE_1		    (limit__x           ,output->      x__OpenCL,)
      F_P rand0To1[p]=(REAL)(rand())/RAND_MAX; CPU_2_GPU_OPEN_CL(REAL,rand0To1,)						  																																	    //----
      COUT("update__v")																																																																						  //    |
      OPEN_CL_EXECUTE_3       (update__v          ,output->      v__OpenCL          ,   ,             rand0To1__OpenCL   ,   ,D_T,)																  //<---
      COUT("damp__v")
      OPEN_CL_EXECUTE_1			  (damp__v            ,output->      v__OpenCL,)

        //quantum mechanics
      COUT("update__psiR")
      OPEN_CL_EXECUTE_5       (update__psiR       ,output->      psiR__OpenCL       ,   ,input ->     psiI__OpenCL       ,   ,D_T,,I_2_D_A,,I_D_A_2,)
      COUT("update__psiI")
      OPEN_CL_EXECUTE_5       (update__psiI       ,output->      psiI__OpenCL       ,   ,input ->     psiR__OpenCL       ,   ,D_T,,I_2_D_A,,I_D_A_2,)
    #endif

      //harmonic dicing
    #if EQUATION==1
      #if POTENTIAL==0
          /*change potential
              V=.5*v_2*(x-dX)^2
               =.5*v_2*dX^2-v_2*dX*x+.5*v_2*x^2*/
        REAL dX=random(-300,300);
        v_2    =random(0,.000000001);
        v_0=.5*v_2*SQR(dX);
        v_1=-v_2*dX;
      #endif

        //particles
      COUT("update__x")
      OPEN_CL_EXECUTE_3       (update__x          ,output->      x__OpenCL          ,   ,input ->     v__OpenCL          ,   ,D_T,)
      #if POTENTIAL==1
        COUT("rand0To1.xy = random")
        F_P {rand0To1[p].x=(REAL)(rand())/RAND_MAX;rand0To1[p].y=(REAL)(rand())/RAND_MAX;} CPU_2_GPU_OPEN_CL(VECTOR,rand0To1,)						  										    //----
      #endif																																																																											  //    |
      COUT("update__v")																																																																						  //    |
      #if POTENTIAL==0																																																																		 				  //    |
        OPEN_CL_EXECUTE_5     (																																																																		  //    |
      #else																																																																		 										  //    |
        OPEN_CL_EXECUTE_6     (																																																																		  //    |
      #endif																																																																		 									  //    |
                               update__v          ,output->      v__OpenCL          ,   ,input ->     x__OpenCL,,																					 				  //    |
                                                   #if POTENTIAL>0																																													 			  //    |
                                                                 rand0To1__OpenCL,,  																																							  //<---
                                                   #endif
                                                   v_1,,v_2,,D_T,)
    #endif
  #endif
}
