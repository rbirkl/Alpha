/*
 * Copyright (c) 2026 Reiner Birkl
 *
 * Licensed under the MIT License.
 * See LICENSE in the root of this repository for details.
 */

/*RECOMMENDED EXTERNAL SETTINGS
    deactivate Sync to VBlank for massive visualization speed increase
    4 x Antialiasing for better line and text visualization*/

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

#define CL_TARGET_OPENCL_VERSION 300

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include <algorithm>            //algorithms        (remove,...)
#include <cstdio>               //general           (sprintf,...)
#include <iostream>             //terminal          (cout,cin,...)
#include <complex>              //complex numbers
#include <math.h>               //mathematics       (pow,...)
#include <stdlib.h>             //general           (exit,...)
#include <string.h>  	          //strings           (strcmp,...)
#include <stdlib.h>             //general           (exit,...)
#include <unistd.h>             //general           (write,...)
#include <GL/glew.h>            //OpenGL extensions (glBindBuffer,...)
#include <GL/glx.h>             //required for OpenCL
#include <GL/freeglut.h>        //OpenGL
#include <omp.h>                //OpenMP
#include <CL/opencl.h>          //OpenCL
#include "3DVision.h"           //NVidia 3D Vision
#include "Parsing.h"            //Expression parsing

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  /*information carrier
      0=particle
      1=field
      2=mixed*/
#define CARRIER         1

  //equation
#if CARRIER==0
    /*equation of motion
        0=Newtonian gravitation
        1=hydrogen*/
  #define EQUATION			0
#elif CARRIER==1
    //field equation
        #define _0        0  //scalar wave               equation                 (☐λ = 0 with λ ∈ ℝ)
        #define _1        1  //Maxwell's                 equation
        #define _2        2  //Einstein's                equation
        #define _01       3  //electromatterial          equation
        #define _12_EM    4  //Einstein-Maxwell          equation                 (EM = Einstein-Maxwell)
        #define _12       5  //electrogravitational      equation
        #define _012_KG   6  //        Klein-Gordon-like equation                 ((∂_α + A_α)^2 ɸ = - (2/3) λ ɸ^3, ... with λ, ɸ, A_α ∈ ℝ and g_αβ = ɸ^2 * η_αβ)
        #define _012_C_KG 7  //complex Klein-Gordon-like equation                 (                    "                     λ, ɸ, A_α ∈ ℂ        "             )
        #define _012      8  //        world             equation
        #define _C_012    9  //complex world             equation                 (equation of scalar world theory, i.e. scalar limit of matrix world theory)
        #define _3        10 //weak interaction          equation
        #define _4        11 //nonrelativistic hydrodynamics                           
        #define _5        12 //real           Klein-Gordon equation               (☐λ = m^2 λ                                          with λ ∈ ℝ and m ∈ ℝ^0)
        #define _51       13 //multi-particle Klein-Gordon equation with EM-field ((∂_α + i q_p A_α)^2 ψ_p = m_p^2 ψ_p, ∂^β F_βα = ... with ψ_p ∈ ℂ, A_α ∈ ℝ and p in {1,2, ...})
      /*based on the constituents
        0=matter
        1=electromagnetism
        2=gravitation
        3=weak interaction
      and having the structure
        _0             _1             _2

                            _12_EM
               _01          _12

                  _012_(C)_KG
                   _(C)_012*/
  #define EQUATION			_C_012
#else
    /*physics
        0=1D neoclassical quantum mechanics
        1=harmonic dicing*/
  #define EQUATION			1
#endif

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  /*system
      0=weak
      1=strong*/
#define SYSTEM										1

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*precision
      0=single
      1=double (requires twice as much memory and is about twice as slow for field equations than single)*/
#if CARRIER==0
  #define PRECISION						    0
#else
  #if EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_012 || EQUATION==_C_012
    #define PRECISION						  1
  #else
    #define PRECISION						  0
  #endif
#endif

  /*GPU
      0=GPU 1
      1=GPU 2
      ...*/
#define GPU              				  0

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //field of view (degree)
#define FOV											  75

  //clipping range
const float CLIPPING[2]					  ={1,10000};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //initial observer position
const float OBSERVER_POSITION[3]  ={0,0,-1200};

  //observer velocity relative to mouse velocity
#define OBSERVER_VELOCITY_LINEAR  1

  //observer velocity relative to mouse velocity
#define OBSERVER_VELOCITY_ANGULAR 1

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //show GPU builder output?
#define GPU_BUILDER						    true

  //show physics output?
#define PHYSICS   						    true

//#####################################################################################################################################################################################################

  //calculations per frame (increasing this number decreases the time step size)
#define CALCULATIONS_PER_FRAME		1

  //number of slices used to visualize volumetric 3D-texture of scalar fields
#define SLICES         					  600

  /*smoothness of numerical grid in volumetric 3D-texture of scalar fields
      0=sharp  edges
      1=smooth edges   visible for high resolution grids
      2=smooth edges invisible for high resolution grids*/
#define SMOOTHNESS                2

  /*scale used to visualize scalar fields
      0=linear
      1=logarithmic (ignored unless SMOOTHNESS==2)*/
#define SCALE                     0

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //velocity and field damping (0=full damping,1=no damping)
#define DAMPING                   1

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*use NVidia 3D Vision (In the upper region of the screen, 3D Vision works the worse, the more we get to the upper screen boundary. The reason for this issue is not known, but it is also present in
    the example found in libnvstusb, which sets the refresh rate of the glasses not exactly to 120 Hz, and even using only one screen or activating vertical synchronization does not help. Also, note
    that 3D Vision works only if the rendering does not take too much time. Actually, the whole idle loop is of relevance, and therefore 3D Vision is automatically deactivated during the integration,
    because the integrator usually swallows too many resources.*/
#define GLASSES									 false

  //frequency of the shutter glasses (Hz)
#define FREQUENCY								 120

  //distance between the two eyes of the stereoscopic mode
#define EYE_DISTANCE             150

  //focus of the stereoscopic mode
#define FOCUS                    -OBSERVER_POSITION[2]

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################
  //integers

typedef unsigned char   BYTE; //8-bit
typedef   signed char  SBYTE; //8-bit

typedef unsigned short  WORD; //16-bit
typedef   signed short SWORD; //16-bit

typedef unsigned int   DWORD; //32-bit
typedef   signed int  SDWORD; //32-bit

typedef unsigned long  QWORD; //64-bit
typedef   signed long SQWORD; //64-bit

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //reals

  //use imaginary parts?
#if CARRIER==1 && (EQUATION==_012_C_KG || EQUATION==_C_012)
  #define USE_IMAGINARY_PART
#endif

#define   INT               int
#define   S_INT             "int"
#if PRECISION==0
  #define REAL              float
  #define COMPLEX           complex<float>
  #define VECTOR            cl_float4
  #define C_VECTOR          cl_float8
  #define S_REAL            "float"
  #define S_COMPLEX         "float2"
  #define S_VECTOR          "float4"
  #define S_C_VECTOR        "float8"
  #define GL_REAL           GL_FLOAT
#else
  #define REAL              double
  #define COMPLEX           complex<double>
  #define VECTOR            cl_double4
  #define C_VECTOR          cl_double8
  #define S_REAL            "double"
  #define S_COMPLEX         "double2"
  #define S_VECTOR          "double4"
  #define S_C_VECTOR        "double8"
  #define GL_REAL           GL_DOUBLE
#endif
#ifndef USE_IMAGINARY_PART
  #define REAL_OR_COMPLEX   REAL
  #define RC_VECTOR         VECTOR
  #define S_REAL_OR_COMPLEX S_REAL
  #define S_RC_VECTOR       S_VECTOR
  #define N_REAL_OR_COMPLEX N_REAL
  #define N_RC_VECTOR       N_VECTOR
#else
  #define REAL_OR_COMPLEX   COMPLEX
  #define RC_VECTOR         C_VECTOR
  #define S_REAL_OR_COMPLEX S_COMPLEX
  #define S_RC_VECTOR       S_C_VECTOR
  #define N_REAL_OR_COMPLEX N_COMPLEX
  #define N_RC_VECTOR       N_C_VECTOR
#endif
#define   N_INT 	   0 //int or long
#define   N_INT_64   1 //always long
#define   N_REAL 	   2
#define   N_COMPLEX  3
#define   N_VECTOR   4
#define   N_C_VECTOR 5

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //physical variables class
class tVariables;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*N-dimensional OpenCL GPU array
      TYPE              =data type
      VARIABLE          =variable name
      BRACKETS          =[...] to create an array of GPU arrays
      BRACKETS_PER_ARRAY=[width][height]...*/
#define OPEN_CL_VARIABLE(TYPE,VARIABLE,BRACKETS,BRACKETS_PER_ARRAY)\
    /*CPU*/\
  TYPE    VARIABLE BRACKETS BRACKETS_PER_ARRAY; /*CPU array used for interaction*/\
    /*GPU*/\
  cl_uint VARIABLE##__OpenCLDimensions;         /*number of dimensions*/\
  size_t  VARIABLE##__OpenCLSize;               /*size*/\
  cl_mem  VARIABLE##__OpenCL BRACKETS;          /*OpenCL array used for computations*/\
  GLuint  VARIABLE##__OpenGL BRACKETS;          /*OpenGL array used for visualization*/

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //windowed mode?
bool windowed;

  //initial window position
WORD initialPositionX,initialPositionY;

  //initial window dimensions
WORD initialWidth,initialHeight;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //frame counter (of render() but not of minimalRender(...), and for one eye if stereo is activated)
DWORD frames;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //keys
bool keyF1,keyF2,
     keySpace,keyReturn,keyUp,keyg,keyt,keys,keyi,key3;

  //alpha values of infos
float helpAlpha,infoAlpha;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //mouse buttons
bool mouseLeft,mouseMiddle,mouseRight;

  //mouse position
float mousePosition[2];

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //remaining observer updates
WORD remainingUpdates;

  //start and destination modelview matrix
float modelviewStart[4][4],modelviewDestination[4][4];

  //update progress
float progress;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //3D-texture for volume shader
GLuint volumeTexture;

  //last visualized slice of scalar fields and only visualized slice of vector fields (0-1)
float sliceLever;

//#####################################################################################################################################################################################################

  //OpenCL
cl_context openCL;

  //GPU
cl_device_id *gPU;

  //OpenCL commands
cl_command_queue openCLCommands;

  //OpenCL program
cl_program openCLProgram;

//#####################################################################################################################################################################################################

  //calculation counter
DWORD calculations;

  //basic physical variables
tVariables *variables;

  //Runge-Kutta physical variables
tVariables *k13,*k24,*sum;

  //selected field and the alpha value of its text
BYTE selectedField;
float fieldAlpha;

  //random sperical coordinates, used by randomX, randomY, and randomZ
double spherical[3];

  //should the automatic field factor evaluation be done with the initial resolution?
bool initialResolution;

  //number of occurring exponential functions
WORD exponentials=0;

//#####################################################################################################################################################################################################

  //NVidia 3D Vision
nvstusb_context *glasses;

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  /*initial metric
      weak fields
        0=flat spacetime
        1=two plane waves propagating in negative and positive x    -direction
        2=    plane waves propagating in negative and positive x,y,z-directions
      strong fields
        3=Schwarzschild geometry in isotropic coordinates
        4=Schwarzschild geometry in isotropic coordinates and two shifted plane waves propagating in negative and positive x-direction
        5=Schwarzschild geometry in isotropic coordinates and test particle
        6=multiple medium particles*/
#if EQUATION==_2
  #define INITIAL_METRIC                       5
#else
  #define INITIAL_METRIC                       0
#endif

  /*phi at spatial infinity (only numeric influence for _1 and _12_EM, so 0 recommended there)
      .00025=charges progagating wave-like
      .25   =stable charges                (unstable for _012_KG, even if very small Courant numbers or RK4 is chosen)*/
#if EQUATION==_01
  #define INFINITY__phi  										   .0035292
#elif EQUATION==_012_KG
  #define INFINITY__phi  										   0
#elif EQUATION==_012_C_KG
  #define INFINITY__phi  										   0,0.0000001 //real and imaginary part
#elif EQUATION==_012
  #define INFINITY__phi  										   0
#elif EQUATION==_C_012
  #define INFINITY__phi_r                      0
  #define INFINITY__phi_i                      0
  #define INFINITY__phi  										   INFINITY__phi_r,INFINITY__phi_i //real and imaginary part
#else
  #define INFINITY__phi  										   0
#endif

  //K at spatial infinity
#if EQUATION==_012
  #define INFINITY__K     									   0
#elif EQUATION==_C_012
  #define INFINITY__K_r                        0
  #define INFINITY__K_i                        0
  #define INFINITY__K     									   INFINITY__K_r,INFINITY__K_i //real and imaginary part
#else
  #define INFINITY__K       									 0
#endif

  //lambda at spatial infinity
#if EQUATION==_01
  #define INFINITY__lambda									   -.1
#elif EQUATION==_012_KG
  #define INFINITY__lambda									   -.001
#elif EQUATION==_012_C_KG
  #define INFINITY__lambda									   -.015,0 //real and imaginary part
#elif EQUATION==_012
  #define INFINITY__lambda									   (SQR(INFINITY__K)/3.+INFINITY__phi*(3*INFINITY__phi+2*INFINITY__K)) //see @A87
#elif EQUATION==_C_012                         //see @A87, real and imaginary part
  #define INFINITY__lambda									     (INFINITY__K_r*INFINITY__K_r-INFINITY__K_i*INFINITY__K_i)/3.+3*(INFINITY__phi_r*INFINITY__phi_r-INFINITY__phi_i*INFINITY__phi_i)  \
                                                                                                             +2*(INFINITY__phi_r*INFINITY__K_r  -INFINITY__phi_i*INFINITY__K_i  ), \
                                               2*(INFINITY__K_r*INFINITY__K_i                             /3.+3* INFINITY__phi_r*INFINITY__phi_i                                   \
                                                                                                             +   INFINITY__phi_r*INFINITY__K_i  +INFINITY__phi_i*INFINITY__K_r)
#else
  #define INFINITY__lambda  									 0
#endif

  //Phi at spatial infinity
#if EQUATION==_012_KG
  #define INFINITY__Phi  									     .01
#else
  #define INFINITY__Phi  									     .1,0 //real and imaginary part
#endif

  /*equation of state
      0=none, i.e. pressure has own evolution equation
      1=isothermal, i.e. pressure fixed by p(x^a)=const*rho(x^a) (does not give turbulences)*/
#define EQUATION_OF_STATE                      0

  //viscosity (not sure whether it is implemented correctly for EQUATION_OF_STATE==1, see comment below (@I28.2))
#define ETA							                       .004

  //sign in d^beta F_{beta,alpha}=sigma*... for multi-particle Klein-Gordon equation (-1 natural choice and more stable)
#define SIGMA																	 -1

  //masses and charges for multi-particle Klein-Gordon equation (0=electron,1=proton,2=neutron)
#define M_0																 		 .01
#define M_1																 		 .7
#define M_2																 		 .7
#define Q_0																 		 -.01
#define Q_1																 		 .01
#define Q_2																 		 0

  /*potential
      0=one temporally changing, random, harmonic potential for all             particles (=  harmonic dicing)
      1=a   temporally changing, random, harmonic potential for each individual particle  (=  harmonic dicing)
      2=a   static             , random, harmonic potential at each spatial position      (=anharmonic dicing)*/
#define POTENTIAL															 2

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*integrator
      //explicit methods
        0=forward Euler         (not always stable, constraint violations)
        1=Runge-Kutta 4th order (slow)
      //implicit methods
        2=backward Euler (implemented for only EQUATION==_01 and EQUATION==_012_KG, which is the simplest case, where backward Euler differs from forward Euler)*/
#if CARRIER!=1
  #define INTEGRATOR                           0 //sufficient (choosing RK4 for (CARRIER,EQUATION=(0,1) will produce different results, because we also use smoothing of forward Euler to bind e-)
#else
  #if EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG
    #define INTEGRATOR                         2 //gives more macroscopic variety
  #elif EQUATION==_2 && INITIAL_METRIC<=2 || EQUATION==_4
    #define INTEGRATOR                         1 //required, because forward Euler is unstable or too slow
  #else
    #define INTEGRATOR                         0 //sufficient, and for EQUATION==_5 even much faster
  #endif
#endif

  /*order of spatial derivatives
      0=2nd order
      1=4th order (not supported for radiative boundary condition, and some constraint conservative derivatives in update__E_U and update__rho are still 2nd order, for simplicity)*/
#define SPATIAL_ORDER											     0

  /*numerical dissipation
      0=none
      1=Kreiss-Oliger (only 2nd order in spatial derivatives; implemented only for INTEGRATOR=0,1; does not give turbulences)*/
#if (EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012 || EQUATION==_3) && INTEGRATOR!=2
  #define DISSIPATION													 1 //required (in case of EQUATION==_2, for black hole collisions)
#else
  #define DISSIPATION													 0
#endif

  /*alpha slicing condition
      0=geodesic slicing
      1=1+log slicing*/
#if EQUATION==_2 || INITIAL_METRIC>=3
  #define SLICING__alpha                       1 //geodesic slicing is unstable
#else
  #define SLICING__alpha                       0  //geodesic slicing is the more stable choice
#endif

  /*beta^a slicing condition
      0=geodesic slicing
      1=hyperbolic Gamma driver
      2=advective hyperbolic Gamma driver
      3=modified hyperbolic Gamma driver (improves black hole collisions)*/
#if EQUATION==_2 || INITIAL_METRIC>=3
  #define SLICING__beta_U                      3 //geodesic slicing does not converge and lead to a particle motion
#else
  #define SLICING__beta_U                      0 //geodesic slicing is the more stable choice
#endif

  /*lambda and E^a update method if full gravitation (_012_KG and _012_C_KG excluded here) is present (writing also the purely electromaterial part in an evolution-way is not reasonable, as version 
    2.65 shows that we then have constraint violations that significantly falsify the evolution)
      0=evolution          (constraint violations might falsify the evolution)
      1=direct computation (prevents constraint violations, but is less stable)*/
#define UPDATE__lambda                         0 //allowed only for      _012 and _C_012
#define UPDATE__E_U                            0 //allowed only for _12, _012 and _C_012

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //number of particles (optimal choices for RTX 5080)
#if CARRIER==0
  #if EQUATION==0
    #define PARTICLES						               100000 //not enough OpenCL performance to go far above this value
  #else
    #define PARTICLES						               50000 //not enough OpenCL performance to go far above this value (must be even)
  #endif
#elif CARRIER==1
  #if EQUATION==_51
    #define PARTICLES						               2 //number of different particles described by the matter fields (<=3 due to current implementation)
  #endif
#elif CARRIER==2
  #if EQUATION==0
    #define PARTICLES					                 1000000 //program initialization would be delayed too much if we went far above this value
  #else
    #define PARTICLES					                 500000  //rand0To1 is bottleneck above this value
  #endif
#endif

  //grid dimensions (optimal choices for RTX 5080; choose even numbers for puncture if metric is present; choosing powers of 2 can improve the performance up to 5%)
#if CARRIER==1
  #if INTEGRATOR==0 || INTEGRATOR==2
    #if EQUATION==_0 || EQUATION==_5
      #define XS 								               300
      #define YS								               300
      #define ZS 								               300
    #elif EQUATION==_1 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_4 || EQUATION==_51
      #define XS 								               256
      #define YS								               256
      #define ZS 								               128
    #elif EQUATION==_012_C_KG
      #define XS 								               150
      #define YS								               150
      #define ZS 								               96
    #elif EQUATION==_2
      #define XS 								               64 //black hole and test particle do not work for higher resolutions
      #define YS								               64
      #define ZS 								               64
    #elif EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      #define XS 								               80
      #define YS								               80
      #define ZS 								               80
    #else
      #define XS 								               128
      #define YS								               128
      #define ZS 								               128
    #endif
  #else
    #if EQUATION==_0 || EQUATION==_5
      #define XS 								               200
      #define YS								               200
      #define ZS 								               150
    #elif EQUATION==_1 || EQUATION==_4
      #define XS 								               150
      #define YS								               150
      #define ZS 								               100
    #elif EQUATION==_01 || EQUATION==_012_KG || EQUATION==_51
      #define XS 								               128
      #define YS								               128
      #define ZS 								               64
    #elif EQUATION==_012_C_KG
      #define XS 								               96
      #define YS								               96
      #define ZS 								               48
    #elif EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      #define XS 								               64
      #define YS								               64
      #define ZS 								               64
    #else
      #define XS 								               64
      #define YS								               64
      #define ZS 								               64
    #endif
  #endif
#elif CARRIER==2
  #define XS																   50  //far above this value the particle density looses its smoothness
#endif

  //grid extensions
#if CARRIER==1
  #define WIDTH 								  						 1000
  #define HEIGHT															 1000
  #define DEPTH									  						 ((ZS-1.)/(XS-1)*WIDTH)
#elif CARRIER==2
  #define WIDTH 							  						   3000
#endif

  //particle time step size
#if EQUATION>=0
  #define TIME_STEP                            1
#endif

  /*Courant number, which determines the time step size. The maximum value of the Courant number which guarantees stability is equation- and for some equations even resolution-dependent and must be
    determined manually. The maximum of RK4 is typically sqrt(2)=1.41 times as large as the maximum of forward Euler. Note that it is recommended to choose a somewhat smaller value than the maximum
    to be absolutely sure that the evolution is stable.*/
#if CARRIER==1
  #if EQUATION==_0
    #if INTEGRATOR==0 || INTEGRATOR==2
      #define COURANT                          .9
    #else
      #define COURANT                          1.3
    #endif
  #elif EQUATION==_1
    #if INTEGRATOR==0 || INTEGRATOR==2
      #define COURANT                          1
    #else
      #define COURANT                          1
    #endif
  #elif EQUATION==_01
    #if INTEGRATOR==0 || INTEGRATOR==2
      #define COURANT                          1
    #else
      #define COURANT                          .7
    #endif
  #elif	EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
    #if INITIAL_METRIC<=2
      #if	EQUATION==_2
        #if INTEGRATOR==0 || INTEGRATOR==2
          #define COURANT                      .6
        #else
          #define COURANT                      .4
        #endif
      #elif EQUATION==_12_EM
        #if INTEGRATOR==0 || INTEGRATOR==2
          #define COURANT                      .2
        #else
          #define COURANT                      .4
        #endif
      #elif EQUATION==_12
        #if INTEGRATOR==0 || INTEGRATOR==2
          #define COURANT                      .2
        #else
          #define COURANT                      .4
        #endif
      #else
        #if INTEGRATOR==0 || INTEGRATOR==2
          #define COURANT                      .2
        #else
          #define COURANT                      .4
        #endif
      #endif
    #else
      #if INTEGRATOR==0 || INTEGRATOR==2
        #define COURANT                        .2
      #else
        #define COURANT                        .2
      #endif
    #endif
  #elif EQUATION==_012_KG
    #if INTEGRATOR==0 || INTEGRATOR==2
      #define COURANT                          1
    #else
      #define COURANT                          .7
    #endif
  #elif EQUATION==_012_C_KG
    #if INTEGRATOR==0
      #define COURANT                          .3
    #elif INTEGRATOR==1
      #define COURANT                          .2
    #else
      #define COURANT                          0.7
    #endif
  #elif EQUATION==_3
    #if INTEGRATOR==0 || INTEGRATOR==2
      #define COURANT                          .7
    #else
      #define COURANT                          .5
    #endif
  #elif EQUATION==_4
    #if EQUATION_OF_STATE==0
      #if INTEGRATOR==0 || INTEGRATOR==2
        #define COURANT                        1.5
      #else
        #define COURANT                        18
      #endif
    #else
      #if INTEGRATOR==0 || INTEGRATOR==2
        #define COURANT                        1
      #else
        #define COURANT                        23
      #endif
    #endif
  #else
    #if INTEGRATOR==0 || INTEGRATOR==2
      #define COURANT                          .5
    #else
      #define COURANT                          .2
    #endif
  #endif
#elif CARRIER==2
  #if EQUATION==0
    #if INTEGRATOR==0 || INTEGRATOR==2
      #define COURANT                          20
    #else
      #define COURANT                          50
    #endif
  #else
    #if INTEGRATOR==0 || INTEGRATOR==2
      #define COURANT                          20
    #else
      #define COURANT                          50
    #endif
  #endif
#endif

  //numerical dissipation factor
#if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
  #define DISSIPATION_FACTOR									 3./64
#elif EQUATION==_3
  #define DISSIPATION_FACTOR									 .1/64
#else
  #define DISSIPATION_FACTOR									 .1/64
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  /*use radiation boundary condition (not working perfectly for all equations), which is implemented only for INFINITY__phi==0 (!=0 would lead to a temporally changing but spatially constant
    background), UPDATE__lambda==0, UPDATE__E_U==0 and EQUATION_OF_STATE==0 (For some equations, this boundary condition requires additional memory. Note that the radiation boundary condition does
    not seem to be long-term stable. The stability is improved by choosing RK4 instead of forward Euler, and also smaller Courant numbers lead to an improvement.)*/
#define RADIATION_BOUNDARY									   false

  //deactivating the options below offers more memory for physics but reduces the visualization capabilities of the code
#if CARRIER==0
    //for particles, none of the options is relevant
  #define TEXT                                 false
  #define SCALARS_VIA_GPU										   false
  #define ARROWS                               false
  #define FUNCTION_1D													 false
  #define ANCILLARY                            false
  #define BLUR                                 false
#elif CARRIER==1
    //use text?
  #define TEXT                                 true

    //use the GPU and not the CPU to create the 3D-texture required to visualize scalars (for large grid dimensions, the GPU is always the fastest way)?
  #define SCALARS_VIA_GPU										   true

    //use arrows?
  #if EQUATION==_0 || EQUATION==_5
    #define ARROWS                             false
  #else
    #define ARROWS                             true
  #endif

    //use 1D-functions?
  #define FUNCTION_1D													 false

    //use optional ancillary fields?
  #define ANCILLARY                            true

    //blur fields (works only if ANCILLARY=true)
  #if EQUATION==_01 || EQUATION==_012_KG  || EQUATION==_012_C_KG
    #define BLUR                               true
  #else
    #define BLUR                               false
  #endif
#else
    //always deactivated
  #define TEXT                                 false
  #define SCALARS_VIA_GPU										   false
  #define ARROWS                               false
  #define BLUR                                 false

    //optional
  #define FUNCTION_1D													 true
  #define ANCILLARY                            true
#endif

//#####################################################################################################################################################################################################

  //real to int transformation factor (required, because there is no atomic_add for real numbers)
#if SYSTEM==0
  #define FACTOR_REAL_INT                      2000000000
#else
  #define FACTOR_REAL_INT                      100000000000000
#endif

  //scan resolution for automatic field factor update
#define SCAN_RESOLUTION												 10

  /*initial scan resolution for automatic field factor update (set to SCAN_RESOLUTION, because otherwise there is a field factor change at the beginning of the simulation even if the field does not
                                                               change, but if fields with tiny details are not visible one may set 1 here)*/
#define INITIAL_SCAN_RESOLUTION								 SCAN_RESOLUTION

  //relative change by which the field factors are modified if they are changed
#define FACTOR_CHANGE     										 .1

  //additional global field factors
#define GLOBAL_FACTOR_REAL_PART								 1
#define GLOBAL_FACTOR_IMAGINARY_PART					 1
#define GLOBAL_FACTOR_VECTOR_REAL_PART   			 30
#define GLOBAL_FACTOR_VECTOR_IMAGINARY_PART		 30

  //field offsets and additional manual field factors
#if CARRIER==1
  #if EQUATION==_0
    #define FACTOR__lambda	                   2
  #else
    #ifndef USE_IMAGINARY_PART
      #define FACTOR__lambda	                 1
    #else
      #define FACTOR__lambda	                 1,1
    #endif
  #endif

  #ifndef USE_IMAGINARY_PART
    #define FACTOR__phi		                     1
    #define FACTOR__A_D		                     1
    #define FACTOR__E_U__B_U 	                 1
    #define FACTOR__DIV_E                      1

    #define FACTOR__Phi  		               		 1
  #else                                        //for real and imaginary parts
    #define FACTOR__phi		                     1,1
    #define FACTOR__A_D		                     1,1
    #define FACTOR__E_U__B_U                   1,1
    #define FACTOR__DIV_E                      1,1

    #define FACTOR__Phi  		               		 1,1
  #endif                                            

  #if INITIAL_METRIC<=2
      //weak fields
    #ifndef USE_IMAGINARY_PART
      #define OFFSET__alpha                    1
    #else
      #define OFFSET__alpha                    1,0
    #endif
  #else
      //strong fields
    #ifndef USE_IMAGINARY_PART
      #define OFFSET__alpha                    0
    #else
      #define OFFSET__alpha                    0,0
    #endif
  #endif
  #ifndef USE_IMAGINARY_PART
    #define FACTOR__alpha		               		 1
    #define FACTOR__beta_U                 		 1
    #define FACTOR__B__NATURAL           			 1
    #define FACTOR__B													 1
    #define FACTOR__gammaBar_aa              	 1
    #define FACTOR__gammaBar_ab              	 1
    #define FACTOR__GammaBar_U                 1
    #define FACTOR__gammaBar               		 1
    #define FACTOR__ABar                   		 1
    #define FACTOR__deviationGammaBar_U        1
    #define FACTOR__H  		                 		 1
    #define FACTOR__H_D		                 		 1
  #else                                        //for real and imaginary part
    #define FACTOR__alpha		               		 1,1
    #define FACTOR__beta_U                 		 1,1
    #define FACTOR__B__NATURAL           			 1,1
    #define FACTOR__B													 1,1
    #define FACTOR__gammaBar_aa              	 1,1
    #define FACTOR__gammaBar_ab              	 1,1
    #define FACTOR__GammaBar_U                 1,1
    #define FACTOR__gammaBar               		 1,1
    #define FACTOR__ABar                   		 1,1
    #define FACTOR__deviationGammaBar_U        1,1
    #define FACTOR__H  		                 		 1,1
    #define FACTOR__H_D		                 		 1,1
  #endif

  #define FACTOR__phi_U                      	 1
  #define FACTOR__B_UD		                   	 1
  #define FACTOR__E_UU     	                 	 1
  #define FACTOR__constraint_U               	 1

  #define OFFSET__rho                          1
  #define FACTOR__rho                          1
  #define FACTOR__v_U  		                     1
  #define OFFSET__p                            .01
  #define FACTOR__p   		                     1

  #define FACTOR__psiR												 1
  #define FACTOR__psiI												 1

  #define FACTOR__BLUR                         1
#elif CARRIER==2
  #define FACTOR__rho											     300000
  #if EQUATION==0
    #define FACTOR__V													 300000000
    #define FACTOR__V2												 30000000000
  #else
    #define FACTOR__V												   1000000
  #endif
#endif

  //blur factor
#define FACTOR_BLUR														 .9

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //observer rotation
#if CARRIER<2
  #define OBSERVER_ROTATION										 25
#else
  #define OBSERVER_ROTATION										 0
#endif

  //initial selected field
#if EQUATION==_0 || EQUATION==_5
  #define INITIAL_SELECTED_FIELD               0
#elif EQUATION==_1
  #define INITIAL_SELECTED_FIELD               2
#elif EQUATION==_2
  #if INITIAL_METRIC<=2 || INITIAL_METRIC==4
    #define INITIAL_SELECTED_FIELD             6
  #else
    #define INITIAL_SELECTED_FIELD             0
  #endif
#elif EQUATION==_01
  #if !BLUR || !ANCILLARY
    #define INITIAL_SELECTED_FIELD             1
  #else
    #define INITIAL_SELECTED_FIELD             5
  #endif
#elif EQUATION==_12_EM || EQUATION==_12
  #define INITIAL_SELECTED_FIELD               0
#elif EQUATION==_012_KG
  #if !BLUR || !ANCILLARY
    #define INITIAL_SELECTED_FIELD             3
  #else
    #define INITIAL_SELECTED_FIELD             4
  #endif
#elif EQUATION==_012_C_KG
  #if !BLUR || !ANCILLARY
    #define INITIAL_SELECTED_FIELD             3
  #else
    #define INITIAL_SELECTED_FIELD             5
  #endif
#elif EQUATION==_012 || EQUATION==_C_012
  #define INITIAL_SELECTED_FIELD               0
#elif EQUATION==_3
  #define INITIAL_SELECTED_FIELD               2
#elif EQUATION==_51
  #define INITIAL_SELECTED_FIELD               (2*PARTICLES+3)
#else
  #define INITIAL_SELECTED_FIELD               0
#endif

  //number of visualized fields
#if EQUATION==_0 || EQUATION==_5
  #define VISUALIZED_FIELDS                    1
#elif EQUATION==_1
  #define VISUALIZED_FIELDS                    4
#elif EQUATION==_2
  #define VISUALIZED_FIELDS                    17
#elif EQUATION==_01
  #if !BLUR || !ANCILLARY
    #define VISUALIZED_FIELDS                  5
  #else
    #define VISUALIZED_FIELDS                  6
  #endif
#elif EQUATION==_12_EM
  #define VISUALIZED_FIELDS                    21
#elif EQUATION==_12
  #if UPDATE__E_U==0
    #define VISUALIZED_FIELDS                  21
  #else
    #define VISUALIZED_FIELDS                  20
  #endif
#elif EQUATION==_012_KG || EQUATION==_012_C_KG
  #if !BLUR || !ANCILLARY
    #define VISUALIZED_FIELDS                  6
  #else
    #define VISUALIZED_FIELDS                  7
  #endif
#elif EQUATION==_012 || EQUATION==_C_012
  #if UPDATE__E_U+UPDATE__lambda==0
    #define VISUALIZED_FIELDS                  22
  #elif UPDATE__E_U+UPDATE__lambda==1
    #define VISUALIZED_FIELDS                  21
  #else
    #define VISUALIZED_FIELDS                  20
  #endif
#elif EQUATION==_3
  #define VISUALIZED_FIELDS                    4
#elif EQUATION==_51
  #define VISUALIZED_FIELDS                    (2*PARTICLES+4)
#else
  #define VISUALIZED_FIELDS                    3
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //background color
#if CARRIER==0
  const float BACKGROUND        [3]            ={0,0,0};
#else
  const float BACKGROUND        [3]            ={.03,.03,.04};
  const float BACKGROUND_NATURAL[3]            ={.09,.09,.11}; //natural visualization
#endif

  //grid color
const float COLOR_GRID          [3]            ={.1 ,.1 ,.25 };
const float COLOR_GRID_NATURAL  [3]            ={.15,.15,.375}; //natural visualization

  //vector field colors
const float COLOR__A_D       					   [2][4]= {{.03,.03,.04,1},{1 ,1 ,1 ,1}};  //A_a
const float COLOR__E_U       					   [2][4]= {{.03,.03,.04,1},{.4,.4,.8,1}};  //E^a
const float COLOR__E_U__NATURAL 			   [2][4]= {{.09,.09,.11,1},{.4,.4,.8,1}};  //E^a (natural visualization)
const float COLOR__B_U       					   [2][4]= {{.03,.03,.04,1},{.7,.6,.2,1}};  //B^a
const float COLOR__B_U__NATURAL				   [2][4]= {{.09,.09,.11,1},{.7,.6,.2,1}};  //B^a (natural visualization)
const float COLOR__beta_U    					   [2][4]= {{.03,.03,.04,1},{1 ,1 ,1 ,1}};  //beta^a
const float COLOR__GammaBar_U					   [2][4]= {{.03,.03,.04,1},{1 ,1 ,1 ,1}};  //GammaBar^a
const float COLOR__deviationGammaBar_U   [2][4]= {{.03,.03,.04,1},{1,.5 ,0 ,1}};  //deviationGammaBar^a
const float COLOR__H_D       					   [2][4]= {{.03,.03,.04,1},{1,.5 ,0 ,1}};  //H_a
const float COLOR__phi_U      				   [2][4]= {{.03,.03,.04,1},{1 ,1 ,1 ,1}};  //phi^A
const float COLOR__B_UD__E_UU  				[3][2][4]={{{.03,.03,.04,1},{1 ,.4,.4,1}},  //B^A_a and E^Aa
                                                 {{.03,.03,.04,1},{.4,1 ,.4,1}},
                                                 {{.03,.03,.04,1},{.4,.4,1 ,1}}};
const float COLOR__constraint_U				   [2][4]= {{.03,.03,.04,1},{1,.5 ,0 ,1}};  //(weak constraint)^A
const float COLOR__v_U				   				 [2][4]= {{.03,.03,.04,1},{1 ,1 ,1 ,1}};  //v^a

  //1D-function colors
const float COLOR__rho  [3]                    ={.4 ,.4 ,.4 }; //rho
#if EQUATION==0
  const float COLOR__V  [3] 	                 ={.3 ,.3 ,.5 }; //1st moment
  const float COLOR__V2 [3] 	                 ={.25,.25,.15}; //2nd moment
#else
  const float COLOR__V  [3] 	                 ={.3 ,.5 ,.3 }; //potential
#endif

  //specular strength for volumetric shader of scalar fields (specular,specular2,specular4,...,specular64 can be used)
#if EQUATION==_0 || EQUATION==_5
  #define SPECULAR 						                 "specular16*specular8"
#else
  #define SPECULAR 						                 "specular64*specular64"
#endif

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //text
#if TEXT
  OPEN_CL_VARIABLE(VECTOR,text,,[ZS][YS][XS]) //four components, which can be set in the OpenCL kernels and then displayed via OpenGL as text
#endif

  //scalar color
#if SCALARS_VIA_GPU
  OPEN_CL_VARIABLE(cl_float4,scalarColor,,[ZS][YS][XS])
#endif

  //number of used colors
#if EQUATION!=_3
  #define COLORS 2
#else
  #define COLORS 3
#endif

  //colors and vertices required for vector visualization
#if ARROWS
  OPEN_CL_VARIABLE(cl_float4,vectorColor ,[COLORS],[2*XS*YS*ZS]) //the additional colors allow the simultaneous visualization of additional sets of arrows
  OPEN_CL_VARIABLE(cl_float4,vectorVertex,        ,[2*XS*YS*ZS])
#endif

  //vertices required for 1D-function visualization
#if FUNCTION_1D
  OPEN_CL_VARIABLE(cl_float4,functionVertex,,[XS])
#endif

  //return value for kernels (use CPU_2_GPU_OPEN_CL and GPU_2_CPU_OPEN_CL to handle them, where even a value can be transferred to kernel via return values)
OPEN_CL_VARIABLE(long,returnLong,,[1])

//#####################################################################################################################################################################################################

#if CARRIER==1 && (EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012)
    //shift damping
  REAL eta;
#elif CARRIER==2 && EQUATION==1
    //harmonic potential V=v_0+v_1*x+.5*v_2*x^2
  REAL v_0,v_1,v_2;
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //basic physical variables class
class tVariables
{
  public:
      //basic physical variables
    #if CARRIER==0
      OPEN_CL_VARIABLE  (VECTOR         ,     x          ,           ,[PARTICLES])  //position x^a
      OPEN_CL_VARIABLE  (VECTOR         ,     v          ,           ,[PARTICLES])  //velocity v^a
    #elif CARRIER==1
        //basic fields
      #if EQUATION==_0 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_012 || EQUATION==_C_012 || EQUATION==_5
        OPEN_CL_VARIABLE(REAL_OR_COMPLEX,     lambda     ,           ,[ZS][YS][XS]) //    lambda
      #endif
      #if EQUATION==_0 || EQUATION==_5
        OPEN_CL_VARIABLE(REAL           ,     mu         ,           ,[ZS][YS][XS]) //    mu
      #endif
      #if EQUATION==_1 || EQUATION==_01 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_012 || EQUATION==_C_012 || EQUATION==_51
        OPEN_CL_VARIABLE(REAL_OR_COMPLEX,     phi        ,           ,[ZS][YS][XS]) //    phi
        OPEN_CL_VARIABLE(RC_VECTOR      ,     A_D        ,           ,[ZS][YS][XS]) //    A_a
        OPEN_CL_VARIABLE(RC_VECTOR      ,     E_U        ,           ,[ZS][YS][XS]) //    E^a
      #endif
      #if EQUATION==_012_KG || EQUATION==_012_C_KG
        OPEN_CL_VARIABLE(REAL_OR_COMPLEX,     Phi        ,           ,[ZS][YS][XS]) //    Phi
        OPEN_CL_VARIABLE(REAL_OR_COMPLEX,d_t__Phi        ,           ,[ZS][YS][XS]) //d_t Phi
      #endif
      #if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
        OPEN_CL_VARIABLE(REAL_OR_COMPLEX,     alpha      ,           ,[ZS][YS][XS]) //    alpha
        OPEN_CL_VARIABLE(RC_VECTOR      ,     beta_U     ,           ,[ZS][YS][XS]) //    beta^a
        OPEN_CL_VARIABLE(RC_VECTOR      ,     b_U        ,           ,[ZS][YS][XS]) //    b^a (=B^a of the book of Baumgarte and Alcubierre, but we use a lowercase letter to discern from the magnetic field B^a)
        OPEN_CL_VARIABLE(REAL_OR_COMPLEX,     B          ,           ,[ZS][YS][XS]) //    B
        OPEN_CL_VARIABLE(REAL_OR_COMPLEX,     gammaBar_DD,[6]        ,[ZS][YS][XS]) //    gammaBar_ab (xx,yy,zz,xy,xz,yz)
        OPEN_CL_VARIABLE(REAL_OR_COMPLEX,     K          ,           ,[ZS][YS][XS]) //    K
        OPEN_CL_VARIABLE(REAL_OR_COMPLEX,     ABar_DD    ,[6]        ,[ZS][YS][XS]) //    ABar_ab     (xx,yy,zz,xy,xz,yz)
        OPEN_CL_VARIABLE(RC_VECTOR      ,     GammaBar_U ,           ,[ZS][YS][XS]) //    GammaBar^a
      #endif
      #if EQUATION==_3
        OPEN_CL_VARIABLE(VECTOR         ,     phi_U      ,           ,[ZS][YS][XS]) //    phi^A
        OPEN_CL_VARIABLE(VECTOR         ,     B_UD       ,[3]        ,[ZS][YS][XS]) //    B^A_a
        OPEN_CL_VARIABLE(VECTOR         ,     E_UU       ,[3]        ,[ZS][YS][XS]) //    E^Aa
      #endif
      #if EQUATION==_4
        OPEN_CL_VARIABLE(REAL           ,     rho        ,           ,[ZS][YS][XS]) //    rho
        OPEN_CL_VARIABLE(VECTOR         ,     v_U        ,           ,[ZS][YS][XS]) //    v^a
        OPEN_CL_VARIABLE(REAL           ,     p          ,           ,[ZS][YS][XS]) //    p
      #endif
      #if EQUATION==_51
        OPEN_CL_VARIABLE(REAL           ,     psiR       ,[PARTICLES],[ZS][YS][XS]) //    psi_r
        OPEN_CL_VARIABLE(REAL           ,     psiI       ,[PARTICLES],[ZS][YS][XS]) //    psi_i
        OPEN_CL_VARIABLE(REAL           ,d_t__psiR       ,[PARTICLES],[ZS][YS][XS]) //d_t psi_r
        OPEN_CL_VARIABLE(REAL           ,d_t__psiI       ,[PARTICLES],[ZS][YS][XS]) //d_t psi_i
      #endif
    #else
      OPEN_CL_VARIABLE  (VECTOR         ,     x          ,           ,[PARTICLES])  //position x^a (x^1 is used for physics and (x^2,x^3) for visualization)
      OPEN_CL_VARIABLE  (REAL           ,     v          ,           ,[PARTICLES])  //velocity v
      #if EQUATION==0
        OPEN_CL_VARIABLE(REAL           ,     psiR       ,           ,[XS]       )  //psi_r
        OPEN_CL_VARIABLE(REAL           ,     psiI       ,           ,[XS]       )  //psi_i
      #endif
    #endif


     tVariables();
    ~tVariables();

      //OpenCL kernels source code
    static const char **source(DWORD &kernels);

      //operators (working only on GPU)
    void operator =(const tVariables &rHS);
    void operator*=(const REAL        rHS);
    void operator+=(const tVariables &rHS);

    void openGL2OpenCL();
    void openCL2OpenGL();

    void timeDerivative(tVariables *output,tVariables *input);
};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //ancillary fields
#if CARRIER==1
  #if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
    OPEN_CL_VARIABLE  (REAL_OR_COMPLEX,     lhs                ,[6],[ZS][YS][XS]) //lhs, lhs^a or lhs_ab, which is a temporary field used for evolution equations of the form d_t lhs=...d_a lhs...
    OPEN_CL_VARIABLE  (RC_VECTOR      ,d_t__GammaBar_U         ,   ,[ZS][YS][XS]) //d_t GammaBar^a (required for hyperbolic gamma driver slicing)
  #elif EQUATION==_4
      OPEN_CL_VARIABLE(REAL           ,     lhs                ,[3],[ZS][YS][XS]) //lhs   or lhs^a			 , which is a temporary field used for evolution equations of the form d_t lhs=...d_a lhs...
  #elif RADIATION_BOUNDARY || DISSIPATION==1
    #if EQUATION==_0 || EQUATION==_5
      OPEN_CL_VARIABLE(REAL           ,     lhs                ,[1],[ZS][YS][XS]) //lhs						  	 , which is a temporary field used for evolution equations of the form d_t lhs=...d_a lhs...
    #elif EQUATION==_1 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_3 || EQUATION==_51
      OPEN_CL_VARIABLE(REAL_OR_COMPLEX,     lhs                ,[3],[ZS][YS][XS]) //lhs   or lhs^a			 , which is a temporary field used for evolution equations of the form d_t lhs=...d_a lhs...
    #endif
  #endif
#elif CARRIER==2
  OPEN_CL_VARIABLE    (long           ,     counter            ,   ,[XS]        )  //particles per cell(required, because there are no atom operations for floating point numbers)
  OPEN_CL_VARIABLE    (REAL           ,     rho                ,   ,[XS]        )  //rho
  #if EQUATION==0
    OPEN_CL_VARIABLE  (REAL           ,     rand0To1           ,   ,[PARTICLES] )  //                           random number  in [0,1] (required, because OpenCL does not contain rand()-function)
    OPEN_CL_VARIABLE  (REAL           ,     V    			        ,   ,[XS]        )  //1st moment int dv*v  *rho(v)
  #else
    #if POTENTIAL==1
      OPEN_CL_VARIABLE(VECTOR         ,     rand0To1           ,   ,[PARTICLES] )  //x and y-components are two random numbers in [0,1] (required, because OpenCL does not contain rand()-function)
    #elif POTENTIAL==2
      OPEN_CL_VARIABLE(VECTOR         ,     rand0To1           ,   ,[XS]        )  //x and y-components are two random numbers in [0,1] (required, because OpenCL does not contain rand()-function)
    #endif
  #endif
#endif
#if ANCILLARY
  #if CARRIER==1
    #if EQUATION==_1 || EQUATION==_01 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_012 || EQUATION==_C_012 || EQUATION==_51
      OPEN_CL_VARIABLE(RC_VECTOR      ,     B_U                ,   ,[ZS][YS][XS]) //B^a       =B_r^a
      OPEN_CL_VARIABLE(REAL_OR_COMPLEX,     divE               ,   ,[ZS][YS][XS]) //grad_a E^a=grad_a E_r^a (=electric charge)
    #endif
    #if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      OPEN_CL_VARIABLE(REAL_OR_COMPLEX,     Phi                ,   ,[ZS][YS][XS]) //Phi                  =(-g)^{1/8} such that g_{alpha,beta}=Phi^2*varphi_{alpha,beta}, with g=det g_{alpha,beta} and det varphi_{alpha,beta}=-1
      OPEN_CL_VARIABLE(REAL_OR_COMPLEX,     gammaBar           ,   ,[ZS][YS][XS]) //gammaBar             =det gammaBar_ab
      OPEN_CL_VARIABLE(REAL_OR_COMPLEX,     ABar               ,   ,[ZS][YS][XS]) //ABar                 =gammaBar^ab*ABar_ab
      OPEN_CL_VARIABLE(RC_VECTOR      ,     deviationGammaBar_U,   ,[ZS][YS][XS]) //deviationGammaBar_U^a=GammaBar^a-gammaBar^ab*gammaBar^cd*GammaBar_bcd
    #endif
    #if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || (EQUATION==_012 || EQUATION==_C_012) && UPDATE__lambda==0
      OPEN_CL_VARIABLE(REAL_OR_COMPLEX,     H                  ,   ,[ZS][YS][XS]) //Hamiltonian constraint H   in the form of the lhs-rhs of @D85 or  @D87
    #endif
    #if EQUATION==_2 || EQUATION==_12_EM || (EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012) && UPDATE__E_U==0
      OPEN_CL_VARIABLE(RC_VECTOR      ,     H_D                ,   ,[ZS][YS][XS]) //momentum    constraint H_a in the form of the lhs-rhs of @D85 or (@E51.1)
    #endif
    #if EQUATION==_3
      OPEN_CL_VARIABLE(VECTOR         ,     constraint_U       ,   ,[ZS][YS][XS]) //(weak constraint)^A
    #endif
    #if EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG
      OPEN_CL_VARIABLE(REAL           ,     blur               ,   ,[ZS][YS][XS]) //blur of abs(phi) to make the oscillators more visible
    #endif
  #elif CARRIER==2
    #if EQUATION==0
      OPEN_CL_VARIABLE(REAL           ,     V2   			        ,   ,[XS]        )  //2nd moment int dv*v^2*rho(v)
    #else
      OPEN_CL_VARIABLE(REAL           ,     V    			        ,   ,[XS]        )  //potential
    #endif
  #endif
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //OpenCL kernels
cl_kernel update__x,
          update__v,
          compute__lambda,
          update__lambda,
          update__mu,
          update__phi,
          update__A_D,
          compute__E_U,
          update__E_U,
          update__Phi,
          update__d_t__Phi,
          update__alpha,
          update__beta_U,
          update__b_U,
          update__B,
          update__gammaBar_DD,
          update__K,
          update__ABar_DD,
          compute__GammaBar_U,
          update__GammaBar_U,
          update__phi_U,
          update__B1_D,
          update__B2_D,
          update__B3_D,
          update__E1_U,
          update__E2_U,
          update__E3_U,
          update__rho,
          update__v_U,
          update__p,
          update__psiR,
          update__psiI,
          update__d_t__psiR,
          update__d_t__psiI,
          limit__x,
          damp__v,
          compute__B_U,
          compute__divE,
          compute__Phi,
          compute__gammaBar,
          compute__ABar,
          compute__deviationGammaBar_U,
          compute__H,
          compute__H_D,
          compute__constraint_U,
          compute__blur,
          compute__rho__from__psi,
          compute__V__from__psi,
          compute__rho__counterFromParticles,
          compute__V__counterFromParticles,
          compute__V2__counterFromParticles,
          compute__momentFromCounter,
          compute__V2,
          compute__V;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //field offsets and factors as well as maximum of first vector field (required to visualize two vector fields simultaneously)
REAL          offset__dummy, //unused dummy offset
              offset__lambda,
              factor__lambda,
              offset__phi,
              factor__phi,
              factor__A_D,
              factor__E_U__B_U,
              factor__divE,
              offset__Phi,
              factor__Phi,
              factor__alpha,
              factor__beta_U,
              factor__BNatural,
              factor__B,
              factor__gammaBar_xx,
              factor__gammaBar_yy,
              factor__gammaBar_zz,
              factor__gammaBar_xy,
              factor__gammaBar_xz,
              factor__gammaBar_yz,
              factor__GammaBar_U,
              factor__gammaBar,
              factor__ABar,
              factor__deviationGammaBar_U,
              factor__H,
              factor__H_D,
              factor__phi_U,
              factor__B_UD,
              factor__E_UU,
              factor__constraint_U,
              factor__rho,
              factor__v_U,
              factor__p,
              #if EQUATION==_51
                factor__psiR[PARTICLES],
                factor__psiI[PARTICLES],
              #endif
              factor__blur;
unsigned long firstMaximum=0;

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //automatic management of basic variables
#if CARRIER==0
    //x^a
  #define BASIC_VARIABLE_0_NAME         					       x
  #define BASIC_VARIABLE_0_NAME__OpenCLDimensions        x__OpenCLDimensions
  #define BASIC_VARIABLE_0_NAME__OpenCLSize              x__OpenCLSize
  #define BASIC_VARIABLE_0_NAME__OpenCL 					       x__OpenCL
  #define BASIC_VARIABLE_0_NAME__OpenGL 					       x__OpenGL
  #define BASIC_VARIABLE_0_TYPE         					       N_VECTOR
  #define BASIC_VARIABLE_0_DIMENSIONS                    1
  #define BASIC_VARIABLE_0_SIZE         					       PARTICLES

    //v^a
  #define BASIC_VARIABLE_1_NAME         					       v
  #define BASIC_VARIABLE_1_NAME__OpenCLDimensions        v__OpenCLDimensions
  #define BASIC_VARIABLE_1_NAME__OpenCLSize              v__OpenCLSize
  #define BASIC_VARIABLE_1_NAME__OpenCL 					       v__OpenCL
  #define BASIC_VARIABLE_1_NAME__OpenGL 					       v__OpenGL
  #define BASIC_VARIABLE_1_TYPE         					       N_VECTOR
  #define BASIC_VARIABLE_1_DIMENSIONS                    1
  #define BASIC_VARIABLE_1_SIZE         					       PARTICLES
#elif CARRIER==1
    //basic fields
  #if EQUATION==_0 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_012 || EQUATION==_C_012 || EQUATION==_5
      //lambda
    #define BASIC_VARIABLE_0_NAME         					     lambda
    #define BASIC_VARIABLE_0_NAME__OpenCLDimensions      lambda__OpenCLDimensions
    #define BASIC_VARIABLE_0_NAME__OpenCLSize            lambda__OpenCLSize
    #define BASIC_VARIABLE_0_NAME__OpenCL 					     lambda__OpenCL
    #define BASIC_VARIABLE_0_NAME__OpenGL 					     lambda__OpenGL
    #define BASIC_VARIABLE_0_TYPE         					     N_REAL_OR_COMPLEX
    #define BASIC_VARIABLE_0_DIMENSIONS                  3
    #define BASIC_VARIABLE_0_SIZE         					     XS*YS*ZS
  #endif
  #if EQUATION==_0 || EQUATION==_5
      //mu
    #define BASIC_VARIABLE_1_NAME         					     mu
    #define BASIC_VARIABLE_1_NAME__OpenCLDimensions      mu__OpenCLDimensions
    #define BASIC_VARIABLE_1_NAME__OpenCLSize            mu__OpenCLSize
    #define BASIC_VARIABLE_1_NAME__OpenCL 					     mu__OpenCL
    #define BASIC_VARIABLE_1_NAME__OpenGL 					     mu__OpenGL
    #define BASIC_VARIABLE_1_TYPE         					     N_REAL
    #define BASIC_VARIABLE_1_DIMENSIONS                  3
    #define BASIC_VARIABLE_1_SIZE         					     XS*YS*ZS
  #endif
  #if EQUATION==_51
      //psi_r
    #define BASIC_VARIABLE_0_NAME                        psiR
    #define BASIC_VARIABLE_0_NAME__OpenCLDimensions      psiR__OpenCLDimensions
    #define BASIC_VARIABLE_0_NAME__OpenCLSize            psiR__OpenCLSize
    #define BASIC_VARIABLE_0_NAME__OpenCL                psiR__OpenCL
    #define BASIC_VARIABLE_0_NAME__OpenGL                psiR__OpenGL
    #define BASIC_VARIABLE_0_TYPE                        N_REAL
    #define BASIC_VARIABLE_0_DIMENSIONS                  3
    #define BASIC_VARIABLE_0_BRACKETS     					     [p]
    #define BASIC_VARIABLE_0_SIZE                        XS*YS*ZS
    #define BASIC_VARIABLE_0_FOR          					     F_P

      //psi_i
    #define BASIC_VARIABLE_1_NAME                        psiI
    #define BASIC_VARIABLE_1_NAME__OpenCLDimensions      psiI__OpenCLDimensions
    #define BASIC_VARIABLE_1_NAME__OpenCLSize            psiI__OpenCLSize
    #define BASIC_VARIABLE_1_NAME__OpenCL                psiI__OpenCL
    #define BASIC_VARIABLE_1_NAME__OpenGL                psiI__OpenGL
    #define BASIC_VARIABLE_1_TYPE                        N_REAL
    #define BASIC_VARIABLE_1_DIMENSIONS                  3
    #define BASIC_VARIABLE_1_BRACKETS     					     [p]
    #define BASIC_VARIABLE_1_SIZE                        XS*YS*ZS
    #define BASIC_VARIABLE_1_FOR          					     F_P

      //d_t psi_r
    #define BASIC_VARIABLE_2_NAME                        d_t__psiR
    #define BASIC_VARIABLE_2_NAME__OpenCLDimensions      d_t__psiR__OpenCLDimensions
    #define BASIC_VARIABLE_2_NAME__OpenCLSize            d_t__psiR__OpenCLSize
    #define BASIC_VARIABLE_2_NAME__OpenCL                d_t__psiR__OpenCL
    #define BASIC_VARIABLE_2_NAME__OpenGL                d_t__psiR__OpenGL
    #define BASIC_VARIABLE_2_TYPE                        N_REAL
    #define BASIC_VARIABLE_2_DIMENSIONS                  3
    #define BASIC_VARIABLE_2_BRACKETS     					     [p]
    #define BASIC_VARIABLE_2_SIZE                        XS*YS*ZS
    #define BASIC_VARIABLE_2_FOR          					     F_P

      //d_t psi_i
    #define BASIC_VARIABLE_3_NAME                        d_t__psiI
    #define BASIC_VARIABLE_3_NAME__OpenCLDimensions      d_t__psiI__OpenCLDimensions
    #define BASIC_VARIABLE_3_NAME__OpenCLSize            d_t__psiI__OpenCLSize
    #define BASIC_VARIABLE_3_NAME__OpenCL                d_t__psiI__OpenCL
    #define BASIC_VARIABLE_3_NAME__OpenGL                d_t__psiI__OpenGL
    #define BASIC_VARIABLE_3_TYPE                        N_REAL
    #define BASIC_VARIABLE_3_DIMENSIONS                  3
    #define BASIC_VARIABLE_3_BRACKETS     					     [p]
    #define BASIC_VARIABLE_3_SIZE                        XS*YS*ZS
    #define BASIC_VARIABLE_3_FOR          					     F_P
  #endif
  #if EQUATION==_1 || EQUATION==_12_EM || EQUATION==_12
      //phi
    #define BASIC_VARIABLE_0_NAME         					     phi
    #define BASIC_VARIABLE_0_NAME__OpenCLDimensions      phi__OpenCLDimensions
    #define BASIC_VARIABLE_0_NAME__OpenCLSize            phi__OpenCLSize
    #define BASIC_VARIABLE_0_NAME__OpenCL 					     phi__OpenCL
    #define BASIC_VARIABLE_0_NAME__OpenGL 					     phi__OpenGL
    #define BASIC_VARIABLE_0_TYPE         					     N_REAL
    #define BASIC_VARIABLE_0_DIMENSIONS                  3
    #define BASIC_VARIABLE_0_SIZE         					     XS*YS*ZS

      //A_a
    #define BASIC_VARIABLE_1_NAME         					     A_D
    #define BASIC_VARIABLE_1_NAME__OpenCLDimensions      A_D__OpenCLDimensions
    #define BASIC_VARIABLE_1_NAME__OpenCLSize            A_D__OpenCLSize
    #define BASIC_VARIABLE_1_NAME__OpenCL 					     A_D__OpenCL
    #define BASIC_VARIABLE_1_NAME__OpenGL 					     A_D__OpenGL
    #define BASIC_VARIABLE_1_TYPE         					     N_VECTOR
    #define BASIC_VARIABLE_1_DIMENSIONS                  3
    #define BASIC_VARIABLE_1_SIZE         					     XS*YS*ZS

      //E^a
    #define BASIC_VARIABLE_2_NAME         					     E_U
    #define BASIC_VARIABLE_2_NAME__OpenCLDimensions      E_U__OpenCLDimensions
    #define BASIC_VARIABLE_2_NAME__OpenCLSize            E_U__OpenCLSize
    #define BASIC_VARIABLE_2_NAME__OpenCL 					     E_U__OpenCL
    #define BASIC_VARIABLE_2_NAME__OpenGL 					     E_U__OpenGL
    #define BASIC_VARIABLE_2_TYPE         					     N_VECTOR
    #define BASIC_VARIABLE_2_DIMENSIONS                  3
    #define BASIC_VARIABLE_2_SIZE         					     XS*YS*ZS
  #elif EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_012 || EQUATION==_C_012
      //phi
    #define BASIC_VARIABLE_1_NAME         					     phi
    #define BASIC_VARIABLE_1_NAME__OpenCLDimensions      phi__OpenCLDimensions
    #define BASIC_VARIABLE_1_NAME__OpenCLSize            phi__OpenCLSize
    #define BASIC_VARIABLE_1_NAME__OpenCL 					     phi__OpenCL
    #define BASIC_VARIABLE_1_NAME__OpenGL 					     phi__OpenGL
    #define BASIC_VARIABLE_1_TYPE         					     N_REAL_OR_COMPLEX
    #define BASIC_VARIABLE_1_DIMENSIONS                  3
    #define BASIC_VARIABLE_1_SIZE         					     XS*YS*ZS

      //A_a
    #define BASIC_VARIABLE_2_NAME         					     A_D
    #define BASIC_VARIABLE_2_NAME__OpenCLDimensions      A_D__OpenCLDimensions
    #define BASIC_VARIABLE_2_NAME__OpenCLSize            A_D__OpenCLSize
    #define BASIC_VARIABLE_2_NAME__OpenCL 					     A_D__OpenCL
    #define BASIC_VARIABLE_2_NAME__OpenGL 					     A_D__OpenGL
    #define BASIC_VARIABLE_2_TYPE         					     N_RC_VECTOR
    #define BASIC_VARIABLE_2_DIMENSIONS                  3
    #define BASIC_VARIABLE_2_SIZE         					     XS*YS*ZS

      //E^a
    #define BASIC_VARIABLE_3_NAME         					     E_U
    #define BASIC_VARIABLE_3_NAME__OpenCLDimensions      E_U__OpenCLDimensions
    #define BASIC_VARIABLE_3_NAME__OpenCLSize            E_U__OpenCLSize
    #define BASIC_VARIABLE_3_NAME__OpenCL 					     E_U__OpenCL
    #define BASIC_VARIABLE_3_NAME__OpenGL 					     E_U__OpenGL
    #define BASIC_VARIABLE_3_TYPE         					     N_RC_VECTOR
    #define BASIC_VARIABLE_3_DIMENSIONS                  3
    #define BASIC_VARIABLE_3_SIZE         					     XS*YS*ZS
  #elif EQUATION==_51
      //phi
    #define BASIC_VARIABLE_4_NAME         					     phi
    #define BASIC_VARIABLE_4_NAME__OpenCLDimensions      phi__OpenCLDimensions
    #define BASIC_VARIABLE_4_NAME__OpenCLSize            phi__OpenCLSize
    #define BASIC_VARIABLE_4_NAME__OpenCL 					     phi__OpenCL
    #define BASIC_VARIABLE_4_NAME__OpenGL 					     phi__OpenGL
    #define BASIC_VARIABLE_4_TYPE         					     N_REAL
    #define BASIC_VARIABLE_4_DIMENSIONS                  3
    #define BASIC_VARIABLE_4_SIZE         					     XS*YS*ZS

      //A_a
    #define BASIC_VARIABLE_5_NAME         					     A_D
    #define BASIC_VARIABLE_5_NAME__OpenCLDimensions      A_D__OpenCLDimensions
    #define BASIC_VARIABLE_5_NAME__OpenCLSize            A_D__OpenCLSize
    #define BASIC_VARIABLE_5_NAME__OpenCL 					     A_D__OpenCL
    #define BASIC_VARIABLE_5_NAME__OpenGL 					     A_D__OpenGL
    #define BASIC_VARIABLE_5_TYPE         					     N_VECTOR
    #define BASIC_VARIABLE_5_DIMENSIONS                  3
    #define BASIC_VARIABLE_5_SIZE         					     XS*YS*ZS

      //E^a
    #define BASIC_VARIABLE_6_NAME         					     E_U
    #define BASIC_VARIABLE_6_NAME__OpenCLDimensions      E_U__OpenCLDimensions
    #define BASIC_VARIABLE_6_NAME__OpenCLSize            E_U__OpenCLSize
    #define BASIC_VARIABLE_6_NAME__OpenCL 					     E_U__OpenCL
    #define BASIC_VARIABLE_6_NAME__OpenGL 					     E_U__OpenGL
    #define BASIC_VARIABLE_6_TYPE         					     N_VECTOR
    #define BASIC_VARIABLE_6_DIMENSIONS                  3
    #define BASIC_VARIABLE_6_SIZE         					     XS*YS*ZS
  #endif
  #if EQUATION==_012_KG || EQUATION==_012_C_KG
      //Phi
    #define BASIC_VARIABLE_4_NAME         					     Phi
    #define BASIC_VARIABLE_4_NAME__OpenCLDimensions      Phi__OpenCLDimensions
    #define BASIC_VARIABLE_4_NAME__OpenCLSize            Phi__OpenCLSize
    #define BASIC_VARIABLE_4_NAME__OpenCL 					     Phi__OpenCL
    #define BASIC_VARIABLE_4_NAME__OpenGL 					     Phi__OpenGL
    #define BASIC_VARIABLE_4_TYPE         					     N_REAL_OR_COMPLEX
    #define BASIC_VARIABLE_4_DIMENSIONS                  3
    #define BASIC_VARIABLE_4_SIZE         					     XS*YS*ZS

      //d_t Phi
    #define BASIC_VARIABLE_5_NAME         					     d_t__Phi
    #define BASIC_VARIABLE_5_NAME__OpenCLDimensions      d_t__Phi__OpenCLDimensions
    #define BASIC_VARIABLE_5_NAME__OpenCLSize            d_t__Phi__OpenCLSize
    #define BASIC_VARIABLE_5_NAME__OpenCL 					     d_t__Phi__OpenCL
    #define BASIC_VARIABLE_5_NAME__OpenGL 					     d_t__Phi__OpenGL
    #define BASIC_VARIABLE_5_TYPE         					     N_REAL_OR_COMPLEX
    #define BASIC_VARIABLE_5_DIMENSIONS                  3
    #define BASIC_VARIABLE_5_SIZE         					     XS*YS*ZS
  #endif
  #if EQUATION==_2
      //alpha
    #define BASIC_VARIABLE_0_NAME                        alpha
    #define BASIC_VARIABLE_0_NAME__OpenCLDimensions      alpha__OpenCLDimensions
    #define BASIC_VARIABLE_0_NAME__OpenCLSize            alpha__OpenCLSize
    #define BASIC_VARIABLE_0_NAME__OpenCL                alpha__OpenCL
    #define BASIC_VARIABLE_0_NAME__OpenGL                alpha__OpenGL
    #define BASIC_VARIABLE_0_TYPE                        N_REAL
    #define BASIC_VARIABLE_0_DIMENSIONS                  3
    #define BASIC_VARIABLE_0_SIZE                        XS*YS*ZS

      //beta^a
    #define BASIC_VARIABLE_1_NAME         					     beta_U
    #define BASIC_VARIABLE_1_NAME__OpenCLDimensions      beta_U__OpenCLDimensions
    #define BASIC_VARIABLE_1_NAME__OpenCLSize            beta_U__OpenCLSize
    #define BASIC_VARIABLE_1_NAME__OpenCL 					     beta_U__OpenCL
    #define BASIC_VARIABLE_1_NAME__OpenGL 					     beta_U__OpenGL
    #define BASIC_VARIABLE_1_TYPE         					     N_VECTOR
    #define BASIC_VARIABLE_1_DIMENSIONS                  3
    #define BASIC_VARIABLE_1_SIZE         					     XS*YS*ZS

      //b^a
    #define BASIC_VARIABLE_2_NAME         					     b_U
    #define BASIC_VARIABLE_2_NAME__OpenCLDimensions      b_U__OpenCLDimensions
    #define BASIC_VARIABLE_2_NAME__OpenCLSize            b_U__OpenCLSize
    #define BASIC_VARIABLE_2_NAME__OpenCL 					     b_U__OpenCL
    #define BASIC_VARIABLE_2_NAME__OpenGL 					     b_U__OpenGL
    #define BASIC_VARIABLE_2_TYPE         					     N_VECTOR
    #define BASIC_VARIABLE_2_DIMENSIONS                  3
    #define BASIC_VARIABLE_2_SIZE         				 	     XS*YS*ZS

      //B
    #define BASIC_VARIABLE_3_NAME                        B
    #define BASIC_VARIABLE_3_NAME__OpenCLDimensions      B__OpenCLDimensions
    #define BASIC_VARIABLE_3_NAME__OpenCLSize            B__OpenCLSize
    #define BASIC_VARIABLE_3_NAME__OpenCL                B__OpenCL
    #define BASIC_VARIABLE_3_NAME__OpenGL                B__OpenGL
    #define BASIC_VARIABLE_3_TYPE                        N_REAL
    #define BASIC_VARIABLE_3_DIMENSIONS                  3
    #define BASIC_VARIABLE_3_SIZE                        XS*YS*ZS

      //gammaBar_ab
    #define BASIC_VARIABLE_4_NAME         					     gammaBar_DD
    #define BASIC_VARIABLE_4_NAME__OpenCLDimensions      gammaBar_DD__OpenCLDimensions
    #define BASIC_VARIABLE_4_NAME__OpenCLSize            gammaBar_DD__OpenCLSize
    #define BASIC_VARIABLE_4_NAME__OpenCL 					     gammaBar_DD__OpenCL
    #define BASIC_VARIABLE_4_NAME__OpenGL 					     gammaBar_DD__OpenGL
    #define BASIC_VARIABLE_4_TYPE         					     N_REAL
    #define BASIC_VARIABLE_4_DIMENSIONS                  3
    #define BASIC_VARIABLE_4_BRACKETS     					     [A]
    #define BASIC_VARIABLE_4_SIZE         					     XS*YS*ZS
    #define BASIC_VARIABLE_4_FOR          					     F_A6

      //K
    #define BASIC_VARIABLE_5_NAME                        K
    #define BASIC_VARIABLE_5_NAME__OpenCLDimensions      K__OpenCLDimensions
    #define BASIC_VARIABLE_5_NAME__OpenCLSize            K__OpenCLSize
    #define BASIC_VARIABLE_5_NAME__OpenCL                K__OpenCL
    #define BASIC_VARIABLE_5_NAME__OpenGL                K__OpenGL
    #define BASIC_VARIABLE_5_TYPE                        N_REAL
    #define BASIC_VARIABLE_5_DIMENSIONS                  3
    #define BASIC_VARIABLE_5_SIZE                        XS*YS*ZS

      //ABar_ab
    #define BASIC_VARIABLE_6_NAME         					     ABar_DD
    #define BASIC_VARIABLE_6_NAME__OpenCLDimensions      ABar_DD__OpenCLDimensions
    #define BASIC_VARIABLE_6_NAME__OpenCLSize            ABar_DD__OpenCLSize
    #define BASIC_VARIABLE_6_NAME__OpenCL 					     ABar_DD__OpenCL
    #define BASIC_VARIABLE_6_NAME__OpenGL 					     ABar_DD__OpenGL
    #define BASIC_VARIABLE_6_TYPE         					     N_REAL
    #define BASIC_VARIABLE_6_DIMENSIONS                  3
    #define BASIC_VARIABLE_6_BRACKETS     					     [A]
    #define BASIC_VARIABLE_6_SIZE         					     XS*YS*ZS
    #define BASIC_VARIABLE_6_FOR          					     F_A6

      //GammaBar^a
    #define BASIC_VARIABLE_7_NAME         					     GammaBar_U
    #define BASIC_VARIABLE_7_NAME__OpenCLDimensions      GammaBar_U__OpenCLDimensions
    #define BASIC_VARIABLE_7_NAME__OpenCLSize            GammaBar_U__OpenCLSize
    #define BASIC_VARIABLE_7_NAME__OpenCL 					     GammaBar_U__OpenCL
    #define BASIC_VARIABLE_7_NAME__OpenGL 					     GammaBar_U__OpenGL
    #define BASIC_VARIABLE_7_TYPE         					     N_VECTOR
    #define BASIC_VARIABLE_7_DIMENSIONS                  3
    #define BASIC_VARIABLE_7_SIZE         					     XS*YS*ZS
  #elif EQUATION==_12_EM || EQUATION==_12
      //alpha
    #define BASIC_VARIABLE_3_NAME                        alpha
    #define BASIC_VARIABLE_3_NAME__OpenCLDimensions      alpha__OpenCLDimensions
    #define BASIC_VARIABLE_3_NAME__OpenCLSize            alpha__OpenCLSize
    #define BASIC_VARIABLE_3_NAME__OpenCL                alpha__OpenCL
    #define BASIC_VARIABLE_3_NAME__OpenGL                alpha__OpenGL
    #define BASIC_VARIABLE_3_TYPE                        N_REAL
    #define BASIC_VARIABLE_3_DIMENSIONS                  3
    #define BASIC_VARIABLE_3_SIZE                        XS*YS*ZS

      //beta^a
    #define BASIC_VARIABLE_4_NAME         					     beta_U
    #define BASIC_VARIABLE_4_NAME__OpenCLDimensions      beta_U__OpenCLDimensions
    #define BASIC_VARIABLE_4_NAME__OpenCLSize            beta_U__OpenCLSize
    #define BASIC_VARIABLE_4_NAME__OpenCL 					     beta_U__OpenCL
    #define BASIC_VARIABLE_4_NAME__OpenGL 					     beta_U__OpenGL
    #define BASIC_VARIABLE_4_TYPE         					     N_VECTOR
    #define BASIC_VARIABLE_4_DIMENSIONS                  3
    #define BASIC_VARIABLE_4_SIZE         					     XS*YS*ZS

      //b^a
    #define BASIC_VARIABLE_5_NAME         					     b_U
    #define BASIC_VARIABLE_5_NAME__OpenCLDimensions      b_U__OpenCLDimensions
    #define BASIC_VARIABLE_5_NAME__OpenCLSize            b_U__OpenCLSize
    #define BASIC_VARIABLE_5_NAME__OpenCL 					     b_U__OpenCL
    #define BASIC_VARIABLE_5_NAME__OpenGL 					     b_U__OpenGL
    #define BASIC_VARIABLE_5_TYPE         					     N_VECTOR
    #define BASIC_VARIABLE_5_DIMENSIONS                  3
    #define BASIC_VARIABLE_5_SIZE         					     XS*YS*ZS

      //B
    #define BASIC_VARIABLE_6_NAME                        B
    #define BASIC_VARIABLE_6_NAME__OpenCLDimensions      B__OpenCLDimensions
    #define BASIC_VARIABLE_6_NAME__OpenCLSize            B__OpenCLSize
    #define BASIC_VARIABLE_6_NAME__OpenCL                B__OpenCL
    #define BASIC_VARIABLE_6_NAME__OpenGL                B__OpenGL
    #define BASIC_VARIABLE_6_TYPE                        N_REAL
    #define BASIC_VARIABLE_6_DIMENSIONS                  3
    #define BASIC_VARIABLE_6_SIZE                        XS*YS*ZS

      //gammaBar_ab
    #define BASIC_VARIABLE_7_NAME         					     gammaBar_DD
    #define BASIC_VARIABLE_7_NAME__OpenCLDimensions      gammaBar_DD__OpenCLDimensions
    #define BASIC_VARIABLE_7_NAME__OpenCLSize            gammaBar_DD__OpenCLSize
    #define BASIC_VARIABLE_7_NAME__OpenCL 					     gammaBar_DD__OpenCL
    #define BASIC_VARIABLE_7_NAME__OpenGL 					     gammaBar_DD__OpenGL
    #define BASIC_VARIABLE_7_TYPE         					     N_REAL
    #define BASIC_VARIABLE_7_DIMENSIONS                  3
    #define BASIC_VARIABLE_7_BRACKETS     					     [A]
    #define BASIC_VARIABLE_7_SIZE         					     XS*YS*ZS
    #define BASIC_VARIABLE_7_FOR          					     F_A6

      //K
    #define BASIC_VARIABLE_8_NAME                        K
    #define BASIC_VARIABLE_8_NAME__OpenCLDimensions      K__OpenCLDimensions
    #define BASIC_VARIABLE_8_NAME__OpenCLSize            K__OpenCLSize
    #define BASIC_VARIABLE_8_NAME__OpenCL                K__OpenCL
    #define BASIC_VARIABLE_8_NAME__OpenGL                K__OpenGL
    #define BASIC_VARIABLE_8_TYPE                        N_REAL
    #define BASIC_VARIABLE_8_DIMENSIONS                  3
    #define BASIC_VARIABLE_8_SIZE                        XS*YS*ZS

      //ABar_ab
    #define BASIC_VARIABLE_9_NAME         					     ABar_DD
    #define BASIC_VARIABLE_9_NAME__OpenCLDimensions      ABar_DD__OpenCLDimensions
    #define BASIC_VARIABLE_9_NAME__OpenCLSize            ABar_DD__OpenCLSize
    #define BASIC_VARIABLE_9_NAME__OpenCL 					     ABar_DD__OpenCL
    #define BASIC_VARIABLE_9_NAME__OpenGL 					     ABar_DD__OpenGL
    #define BASIC_VARIABLE_9_TYPE         					     N_REAL
    #define BASIC_VARIABLE_9_DIMENSIONS                  3
    #define BASIC_VARIABLE_9_BRACKETS     					     [A]
    #define BASIC_VARIABLE_9_SIZE         					     XS*YS*ZS
    #define BASIC_VARIABLE_9_FOR          					     F_A6

      //GammaBar^a
    #define BASIC_VARIABLE_10_NAME         					     GammaBar_U
    #define BASIC_VARIABLE_10_NAME__OpenCLDimensions     GammaBar_U__OpenCLDimensions
    #define BASIC_VARIABLE_10_NAME__OpenCLSize           GammaBar_U__OpenCLSize
    #define BASIC_VARIABLE_10_NAME__OpenCL 					     GammaBar_U__OpenCL
    #define BASIC_VARIABLE_10_NAME__OpenGL 					     GammaBar_U__OpenGL
    #define BASIC_VARIABLE_10_TYPE         					     N_VECTOR
    #define BASIC_VARIABLE_10_DIMENSIONS                 3
    #define BASIC_VARIABLE_10_SIZE         					     XS*YS*ZS
  #elif EQUATION==_012 || EQUATION==_C_012
      //alpha
    #define BASIC_VARIABLE_4_NAME                        alpha
    #define BASIC_VARIABLE_4_NAME__OpenCLDimensions      alpha__OpenCLDimensions
    #define BASIC_VARIABLE_4_NAME__OpenCLSize            alpha__OpenCLSize
    #define BASIC_VARIABLE_4_NAME__OpenCL                alpha__OpenCL
    #define BASIC_VARIABLE_4_NAME__OpenGL                alpha__OpenGL
    #define BASIC_VARIABLE_4_TYPE                        N_REAL_OR_COMPLEX
    #define BASIC_VARIABLE_4_DIMENSIONS                  3
    #define BASIC_VARIABLE_4_SIZE                        XS*YS*ZS

      //beta^a
    #define BASIC_VARIABLE_5_NAME         					     beta_U
    #define BASIC_VARIABLE_5_NAME__OpenCLDimensions      beta_U__OpenCLDimensions
    #define BASIC_VARIABLE_5_NAME__OpenCLSize            beta_U__OpenCLSize
    #define BASIC_VARIABLE_5_NAME__OpenCL 					     beta_U__OpenCL
    #define BASIC_VARIABLE_5_NAME__OpenGL 					     beta_U__OpenGL
    #define BASIC_VARIABLE_5_TYPE         					     N_RC_VECTOR
    #define BASIC_VARIABLE_5_DIMENSIONS                  3
    #define BASIC_VARIABLE_5_SIZE         					     XS*YS*ZS

      //b^a
    #define BASIC_VARIABLE_6_NAME         					     b_U
    #define BASIC_VARIABLE_6_NAME__OpenCLDimensions      b_U__OpenCLDimensions
    #define BASIC_VARIABLE_6_NAME__OpenCLSize            b_U__OpenCLSize
    #define BASIC_VARIABLE_6_NAME__OpenCL 					     b_U__OpenCL
    #define BASIC_VARIABLE_6_NAME__OpenGL 					     b_U__OpenGL
    #define BASIC_VARIABLE_6_TYPE         					     N_RC_VECTOR
    #define BASIC_VARIABLE_6_DIMENSIONS                  3
    #define BASIC_VARIABLE_6_SIZE         					     XS*YS*ZS

      //B
    #define BASIC_VARIABLE_7_NAME                        B
    #define BASIC_VARIABLE_7_NAME__OpenCLDimensions      B__OpenCLDimensions
    #define BASIC_VARIABLE_7_NAME__OpenCLSize            B__OpenCLSize
    #define BASIC_VARIABLE_7_NAME__OpenCL                B__OpenCL
    #define BASIC_VARIABLE_7_NAME__OpenGL                B__OpenGL
    #define BASIC_VARIABLE_7_TYPE                        N_REAL_OR_COMPLEX
    #define BASIC_VARIABLE_7_DIMENSIONS                  3
    #define BASIC_VARIABLE_7_SIZE                        XS*YS*ZS

      //gammaBar_ab
    #define BASIC_VARIABLE_8_NAME         					     gammaBar_DD
    #define BASIC_VARIABLE_8_NAME__OpenCLDimensions      gammaBar_DD__OpenCLDimensions
    #define BASIC_VARIABLE_8_NAME__OpenCLSize            gammaBar_DD__OpenCLSize
    #define BASIC_VARIABLE_8_NAME__OpenCL 					     gammaBar_DD__OpenCL
    #define BASIC_VARIABLE_8_NAME__OpenGL 					     gammaBar_DD__OpenGL
    #define BASIC_VARIABLE_8_TYPE         					     N_REAL_OR_COMPLEX
    #define BASIC_VARIABLE_8_DIMENSIONS                  3
    #define BASIC_VARIABLE_8_BRACKETS     					     [A]
    #define BASIC_VARIABLE_8_SIZE         					     XS*YS*ZS
    #define BASIC_VARIABLE_8_FOR          					     F_A6

      //K
    #define BASIC_VARIABLE_9_NAME                        K
    #define BASIC_VARIABLE_9_NAME__OpenCLDimensions      K__OpenCLDimensions
    #define BASIC_VARIABLE_9_NAME__OpenCLSize            K__OpenCLSize
    #define BASIC_VARIABLE_9_NAME__OpenCL                K__OpenCL
    #define BASIC_VARIABLE_9_NAME__OpenGL                K__OpenGL
    #define BASIC_VARIABLE_9_TYPE                        N_REAL_OR_COMPLEX
    #define BASIC_VARIABLE_9_DIMENSIONS                  3
    #define BASIC_VARIABLE_9_SIZE                        XS*YS*ZS

      //ABar_ab
    #define BASIC_VARIABLE_10_NAME         					     ABar_DD
    #define BASIC_VARIABLE_10_NAME__OpenCLDimensions     ABar_DD__OpenCLDimensions
    #define BASIC_VARIABLE_10_NAME__OpenCLSize           ABar_DD__OpenCLSize
    #define BASIC_VARIABLE_10_NAME__OpenCL 					     ABar_DD__OpenCL
    #define BASIC_VARIABLE_10_NAME__OpenGL 					     ABar_DD__OpenGL
    #define BASIC_VARIABLE_10_TYPE         					     N_REAL_OR_COMPLEX
    #define BASIC_VARIABLE_10_DIMENSIONS                 3
    #define BASIC_VARIABLE_10_BRACKETS     					     [A]
    #define BASIC_VARIABLE_10_SIZE         					     XS*YS*ZS
    #define BASIC_VARIABLE_10_FOR          					     F_A6

      //GammaBar^a
    #define BASIC_VARIABLE_11_NAME         					     GammaBar_U
    #define BASIC_VARIABLE_11_NAME__OpenCLDimensions     GammaBar_U__OpenCLDimensions
    #define BASIC_VARIABLE_11_NAME__OpenCLSize           GammaBar_U__OpenCLSize
    #define BASIC_VARIABLE_11_NAME__OpenCL 					     GammaBar_U__OpenCL
    #define BASIC_VARIABLE_11_NAME__OpenGL 					     GammaBar_U__OpenGL
    #define BASIC_VARIABLE_11_TYPE         					     N_RC_VECTOR
    #define BASIC_VARIABLE_11_DIMENSIONS                 3
    #define BASIC_VARIABLE_11_SIZE         					     XS*YS*ZS
  #endif
  #if EQUATION==_3
      //phi^A
    #define BASIC_VARIABLE_0_NAME         					     phi_U
    #define BASIC_VARIABLE_0_NAME__OpenCLDimensions      phi_U__OpenCLDimensions
    #define BASIC_VARIABLE_0_NAME__OpenCLSize            phi_U__OpenCLSize
    #define BASIC_VARIABLE_0_NAME__OpenCL 					     phi_U__OpenCL
    #define BASIC_VARIABLE_0_NAME__OpenGL 					     phi_U__OpenGL
    #define BASIC_VARIABLE_0_TYPE         					     N_VECTOR
    #define BASIC_VARIABLE_0_DIMENSIONS                  3
    #define BASIC_VARIABLE_0_SIZE         					     XS*YS*ZS

      //B^A_a
    #define BASIC_VARIABLE_1_NAME         					     B_UD
    #define BASIC_VARIABLE_1_NAME__OpenCLDimensions      B_UD__OpenCLDimensions
    #define BASIC_VARIABLE_1_NAME__OpenCLSize            B_UD__OpenCLSize
    #define BASIC_VARIABLE_1_NAME__OpenCL 					     B_UD__OpenCL
    #define BASIC_VARIABLE_1_NAME__OpenGL 					     B_UD__OpenGL
    #define BASIC_VARIABLE_1_TYPE         					     N_VECTOR
    #define BASIC_VARIABLE_1_DIMENSIONS                  3
    #define BASIC_VARIABLE_1_BRACKETS     					     [A]
    #define BASIC_VARIABLE_1_SIZE         					     XS*YS*ZS
    #define BASIC_VARIABLE_1_FOR          					     F_A3

      //E^Aa
    #define BASIC_VARIABLE_2_NAME         					     E_UU
    #define BASIC_VARIABLE_2_NAME__OpenCLDimensions      E_UU__OpenCLDimensions
    #define BASIC_VARIABLE_2_NAME__OpenCLSize            E_UU__OpenCLSize
    #define BASIC_VARIABLE_2_NAME__OpenCL 					     E_UU__OpenCL
    #define BASIC_VARIABLE_2_NAME__OpenGL 					     E_UU__OpenGL
    #define BASIC_VARIABLE_2_TYPE         					     N_VECTOR
    #define BASIC_VARIABLE_2_DIMENSIONS                  3
    #define BASIC_VARIABLE_2_BRACKETS     					     [A]
    #define BASIC_VARIABLE_2_SIZE         					     XS*YS*ZS
    #define BASIC_VARIABLE_2_FOR          					     F_A3
  #endif
  #if EQUATION==_4
      //rho
    #define BASIC_VARIABLE_0_NAME                        rho
    #define BASIC_VARIABLE_0_NAME__OpenCLDimensions      rho__OpenCLDimensions
    #define BASIC_VARIABLE_0_NAME__OpenCLSize            rho__OpenCLSize
    #define BASIC_VARIABLE_0_NAME__OpenCL                rho__OpenCL
    #define BASIC_VARIABLE_0_NAME__OpenGL                rho__OpenGL
    #define BASIC_VARIABLE_0_TYPE                        N_REAL
    #define BASIC_VARIABLE_0_DIMENSIONS                  3
    #define BASIC_VARIABLE_0_SIZE                        XS*YS*ZS

      //v^a
    #define BASIC_VARIABLE_1_NAME         					     v_U
    #define BASIC_VARIABLE_1_NAME__OpenCLDimensions      v_U__OpenCLDimensions
    #define BASIC_VARIABLE_1_NAME__OpenCLSize            v_U__OpenCLSize
    #define BASIC_VARIABLE_1_NAME__OpenCL 					     v_U__OpenCL
    #define BASIC_VARIABLE_1_NAME__OpenGL 					     v_U__OpenGL
    #define BASIC_VARIABLE_1_TYPE         					     N_VECTOR
    #define BASIC_VARIABLE_1_DIMENSIONS                  3
    #define BASIC_VARIABLE_1_SIZE         					     XS*YS*ZS

      //p
    #define BASIC_VARIABLE_2_NAME                        p
    #define BASIC_VARIABLE_2_NAME__OpenCLDimensions      p__OpenCLDimensions
    #define BASIC_VARIABLE_2_NAME__OpenCLSize            p__OpenCLSize
    #define BASIC_VARIABLE_2_NAME__OpenCL                p__OpenCL
    #define BASIC_VARIABLE_2_NAME__OpenGL                p__OpenGL
    #define BASIC_VARIABLE_2_TYPE                        N_REAL
    #define BASIC_VARIABLE_2_DIMENSIONS                  3
    #define BASIC_VARIABLE_2_SIZE                        XS*YS*ZS
  #endif
#else
    //x^a
  #define BASIC_VARIABLE_0_NAME         					     	 x
  #define BASIC_VARIABLE_0_NAME__OpenCLDimensions        x__OpenCLDimensions
  #define BASIC_VARIABLE_0_NAME__OpenCLSize              x__OpenCLSize
  #define BASIC_VARIABLE_0_NAME__OpenCL 					       x__OpenCL
  #define BASIC_VARIABLE_0_NAME__OpenGL 					       x__OpenGL
  #define BASIC_VARIABLE_0_TYPE         					       N_VECTOR
  #define BASIC_VARIABLE_0_DIMENSIONS                    1
  #define BASIC_VARIABLE_0_SIZE         					       PARTICLES

    //v^a
  #define BASIC_VARIABLE_1_NAME         					       v
  #define BASIC_VARIABLE_1_NAME__OpenCLDimensions        v__OpenCLDimensions
  #define BASIC_VARIABLE_1_NAME__OpenCLSize              v__OpenCLSize
  #define BASIC_VARIABLE_1_NAME__OpenCL 					       v__OpenCL
  #define BASIC_VARIABLE_1_NAME__OpenGL 					       v__OpenGL
  #define BASIC_VARIABLE_1_TYPE         					       N_REAL
  #define BASIC_VARIABLE_1_DIMENSIONS                    1
  #define BASIC_VARIABLE_1_SIZE         					       PARTICLES

  #if EQUATION==0
      //psi_r
    #define BASIC_VARIABLE_2_NAME         					     psiR
    #define BASIC_VARIABLE_2_NAME__OpenCLDimensions      psiR__OpenCLDimensions
    #define BASIC_VARIABLE_2_NAME__OpenCLSize            psiR__OpenCLSize
    #define BASIC_VARIABLE_2_NAME__OpenCL 					     psiR__OpenCL
    #define BASIC_VARIABLE_2_NAME__OpenGL 					     psiR__OpenGL
    #define BASIC_VARIABLE_2_TYPE         					     N_REAL
    #define BASIC_VARIABLE_2_DIMENSIONS                  1
    #define BASIC_VARIABLE_2_SIZE         					     XS

      //psi_i
    #define BASIC_VARIABLE_3_NAME         					     psiI
    #define BASIC_VARIABLE_3_NAME__OpenCLDimensions      psiI__OpenCLDimensions
    #define BASIC_VARIABLE_3_NAME__OpenCLSize            psiI__OpenCLSize
    #define BASIC_VARIABLE_3_NAME__OpenCL 					     psiI__OpenCL
    #define BASIC_VARIABLE_3_NAME__OpenGL 					     psiI__OpenGL
    #define BASIC_VARIABLE_3_TYPE         					     N_REAL
    #define BASIC_VARIABLE_3_DIMENSIONS                  1
    #define BASIC_VARIABLE_3_SIZE         					     XS
  #endif
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //automatic management of ancillary fields
#if CARRIER==1
  #if    EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012 || EQUATION==_4\
      || (EQUATION==_0 || EQUATION==_1 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_3 || EQUATION==_5 || EQUATION==_51) && (RADIATION_BOUNDARY || DISSIPATION==1)
      //lhs
    #define ANCILLARY_FIELD_0_NAME         				       lhs
    #define ANCILLARY_FIELD_0_NAME__OpenCLDimensions     lhs__OpenCLDimensions
    #define ANCILLARY_FIELD_0_NAME__OpenCLSize           lhs__OpenCLSize
    #define ANCILLARY_FIELD_0_NAME__OpenCL 				       lhs__OpenCL
    #define ANCILLARY_FIELD_0_NAME__OpenGL 				       lhs__OpenGL
    #define ANCILLARY_FIELD_0_TYPE         				       REAL_OR_COMPLEX
    #define ANCILLARY_FIELD_0_DIMENSIONS                 3
    #define ANCILLARY_FIELD_0_BRACKETS                   [A]
    #define ANCILLARY_FIELD_0_SIZE                       XS*YS*ZS
    #if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      #define ANCILLARY_FIELD_0_FOR                      F_A6
    #elif EQUATION==_4
      #define ANCILLARY_FIELD_0_FOR                      F_A3
    #elif RADIATION_BOUNDARY || DISSIPATION==1
      #if EQUATION==_0 || EQUATION==_5
        #define ANCILLARY_FIELD_0_FOR                    F_A1
      #elif EQUATION==_1 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_3 || EQUATION==_51
        #define ANCILLARY_FIELD_0_FOR                    F_A3
      #endif
    #endif
  #endif
  #if EQUATION==_2 || EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
      //d_t GammaBar^a
    #define ANCILLARY_FIELD_1_NAME         				       d_t__GammaBar_U
    #define ANCILLARY_FIELD_1_NAME__OpenCLDimensions     d_t__GammaBar_U__OpenCLDimensions
    #define ANCILLARY_FIELD_1_NAME__OpenCLSize           d_t__GammaBar_U__OpenCLSize
    #define ANCILLARY_FIELD_1_NAME__OpenCL 				       d_t__GammaBar_U__OpenCL
    #define ANCILLARY_FIELD_1_NAME__OpenGL 				       d_t__GammaBar_U__OpenGL
    #define ANCILLARY_FIELD_1_TYPE         				       RC_VECTOR
    #define ANCILLARY_FIELD_1_DIMENSIONS                 3
    #define ANCILLARY_FIELD_1_SIZE                       XS*YS*ZS
  #endif
  #if ANCILLARY
    #if EQUATION==_1 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_51
      #if !RADIATION_BOUNDARY && DISSIPATION==0
          //B^a
        #define ANCILLARY_FIELD_0_NAME         				   B_U
        #define ANCILLARY_FIELD_0_NAME__OpenCLDimensions B_U__OpenCLDimensions
        #define ANCILLARY_FIELD_0_NAME__OpenCLSize       B_U__OpenCLSize
        #define ANCILLARY_FIELD_0_NAME__OpenCL 				   B_U__OpenCL
        #define ANCILLARY_FIELD_0_NAME__OpenGL 				   B_U__OpenGL
        #define ANCILLARY_FIELD_0_TYPE         				   RC_VECTOR
        #define ANCILLARY_FIELD_0_DIMENSIONS             3
        #define ANCILLARY_FIELD_0_SIZE                   XS*YS*ZS

          //grad_a E^a
        #define ANCILLARY_FIELD_1_NAME         				   divE
        #define ANCILLARY_FIELD_1_NAME__OpenCLDimensions divE__OpenCLDimensions
        #define ANCILLARY_FIELD_1_NAME__OpenCLSize       divE__OpenCLSize
        #define ANCILLARY_FIELD_1_NAME__OpenCL 				   divE__OpenCL
        #define ANCILLARY_FIELD_1_NAME__OpenGL 				   divE__OpenGL
        #define ANCILLARY_FIELD_1_TYPE         				   REAL_OR_COMPLEX
        #define ANCILLARY_FIELD_1_DIMENSIONS             3
        #define ANCILLARY_FIELD_1_SIZE                   XS*YS*ZS
      #else
          //B^a
        #define ANCILLARY_FIELD_1_NAME         				   B_U
        #define ANCILLARY_FIELD_1_NAME__OpenCLDimensions B_U__OpenCLDimensions
        #define ANCILLARY_FIELD_1_NAME__OpenCLSize       B_U__OpenCLSize
        #define ANCILLARY_FIELD_1_NAME__OpenCL 				   B_U__OpenCL
        #define ANCILLARY_FIELD_1_NAME__OpenGL 				   B_U__OpenGL
        #define ANCILLARY_FIELD_1_TYPE         				   RC_VECTOR
        #define ANCILLARY_FIELD_1_DIMENSIONS             3
        #define ANCILLARY_FIELD_1_SIZE                   XS*YS*ZS

          //grad_a E^a
        #define ANCILLARY_FIELD_2_NAME         				   divE
        #define ANCILLARY_FIELD_2_NAME__OpenCLDimensions divE__OpenCLDimensions
        #define ANCILLARY_FIELD_2_NAME__OpenCLSize       divE__OpenCLSize
        #define ANCILLARY_FIELD_2_NAME__OpenCL 				   divE__OpenCL
        #define ANCILLARY_FIELD_2_NAME__OpenGL 				   divE__OpenGL
        #define ANCILLARY_FIELD_2_TYPE         				   REAL_OR_COMPLEX
        #define ANCILLARY_FIELD_2_DIMENSIONS             3
        #define ANCILLARY_FIELD_2_SIZE                   XS*YS*ZS
      #endif
    #elif EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
        //B^a
      #define ANCILLARY_FIELD_2_NAME         				     B_U
      #define ANCILLARY_FIELD_2_NAME__OpenCLDimensions   B_U__OpenCLDimensions
      #define ANCILLARY_FIELD_2_NAME__OpenCLSize         B_U__OpenCLSize
      #define ANCILLARY_FIELD_2_NAME__OpenCL 				     B_U__OpenCL
      #define ANCILLARY_FIELD_2_NAME__OpenGL 				     B_U__OpenGL
      #define ANCILLARY_FIELD_2_TYPE         				     RC_VECTOR
      #define ANCILLARY_FIELD_2_DIMENSIONS               3
      #define ANCILLARY_FIELD_2_SIZE                     XS*YS*ZS

        //grad_a E^a
      #define ANCILLARY_FIELD_3_NAME         				     divE
      #define ANCILLARY_FIELD_3_NAME__OpenCLDimensions   divE__OpenCLDimensions
      #define ANCILLARY_FIELD_3_NAME__OpenCLSize         divE__OpenCLSize
      #define ANCILLARY_FIELD_3_NAME__OpenCL 				     divE__OpenCL
      #define ANCILLARY_FIELD_3_NAME__OpenGL 				     divE__OpenGL
      #define ANCILLARY_FIELD_3_TYPE         				     REAL_OR_COMPLEX
      #define ANCILLARY_FIELD_3_DIMENSIONS               3
      #define ANCILLARY_FIELD_3_SIZE                     XS*YS*ZS
    #endif
    #if EQUATION==_2
        //Phi
      #define ANCILLARY_FIELD_2_NAME         				     Phi
      #define ANCILLARY_FIELD_2_NAME__OpenCLDimensions   Phi__OpenCLDimensions
      #define ANCILLARY_FIELD_2_NAME__OpenCLSize         Phi__OpenCLSize
      #define ANCILLARY_FIELD_2_NAME__OpenCL 				     Phi__OpenCL
      #define ANCILLARY_FIELD_2_NAME__OpenGL 				     Phi__OpenGL
      #define ANCILLARY_FIELD_2_TYPE         				     REAL
      #define ANCILLARY_FIELD_2_DIMENSIONS               3
      #define ANCILLARY_FIELD_2_SIZE                     XS*YS*ZS

        //gammaBar
      #define ANCILLARY_FIELD_3_NAME         				     gammaBar
      #define ANCILLARY_FIELD_3_NAME__OpenCLDimensions   gammaBar__OpenCLDimensions
      #define ANCILLARY_FIELD_3_NAME__OpenCLSize         gammaBar__OpenCLSize
      #define ANCILLARY_FIELD_3_NAME__OpenCL 				     gammaBar__OpenCL
      #define ANCILLARY_FIELD_3_NAME__OpenGL 				     gammaBar__OpenGL
      #define ANCILLARY_FIELD_3_TYPE         				     REAL
      #define ANCILLARY_FIELD_3_DIMENSIONS               3
      #define ANCILLARY_FIELD_3_SIZE                     XS*YS*ZS

        //ABar
      #define ANCILLARY_FIELD_4_NAME         				     ABar
      #define ANCILLARY_FIELD_4_NAME__OpenCLDimensions   ABar__OpenCLDimensions
      #define ANCILLARY_FIELD_4_NAME__OpenCLSize         ABar__OpenCLSize
      #define ANCILLARY_FIELD_4_NAME__OpenCL 				     ABar__OpenCL
      #define ANCILLARY_FIELD_4_NAME__OpenGL 				     ABar__OpenGL
      #define ANCILLARY_FIELD_4_TYPE         				     REAL
      #define ANCILLARY_FIELD_4_DIMENSIONS               3
      #define ANCILLARY_FIELD_4_SIZE                     XS*YS*ZS

        //deviationGammaBar^a
      #define ANCILLARY_FIELD_5_NAME         				     deviationGammaBar_U
      #define ANCILLARY_FIELD_5_NAME__OpenCLDimensions   deviationGammaBar_U__OpenCLDimensions
      #define ANCILLARY_FIELD_5_NAME__OpenCLSize         deviationGammaBar_U__OpenCLSize
      #define ANCILLARY_FIELD_5_NAME__OpenCL 				     deviationGammaBar_U__OpenCL
      #define ANCILLARY_FIELD_5_NAME__OpenGL 				     deviationGammaBar_U__OpenGL
      #define ANCILLARY_FIELD_5_TYPE         				     VECTOR
      #define ANCILLARY_FIELD_5_DIMENSIONS               3
      #define ANCILLARY_FIELD_5_SIZE                     XS*YS*ZS

        //H
      #define ANCILLARY_FIELD_6_NAME         				     H
      #define ANCILLARY_FIELD_6_NAME__OpenCLDimensions   H__OpenCLDimensions
      #define ANCILLARY_FIELD_6_NAME__OpenCLSize         H__OpenCLSize
      #define ANCILLARY_FIELD_6_NAME__OpenCL 				     H__OpenCL
      #define ANCILLARY_FIELD_6_NAME__OpenGL 				     H__OpenGL
      #define ANCILLARY_FIELD_6_TYPE         				     REAL
      #define ANCILLARY_FIELD_6_DIMENSIONS               3
      #define ANCILLARY_FIELD_6_SIZE                     XS*YS*ZS

        //H_a
      #define ANCILLARY_FIELD_7_NAME         				     H_D
      #define ANCILLARY_FIELD_7_NAME__OpenCLDimensions   H_D__OpenCLDimensions
      #define ANCILLARY_FIELD_7_NAME__OpenCLSize         H_D__OpenCLSize
      #define ANCILLARY_FIELD_7_NAME__OpenCL 				     H_D__OpenCL
      #define ANCILLARY_FIELD_7_NAME__OpenGL 				     H_D__OpenGL
      #define ANCILLARY_FIELD_7_TYPE         				     VECTOR
      #define ANCILLARY_FIELD_7_DIMENSIONS               3
      #define ANCILLARY_FIELD_7_SIZE                     XS*YS*ZS
    #elif EQUATION==_12_EM || EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012
        //Phi
      #define ANCILLARY_FIELD_4_NAME         				     Phi
      #define ANCILLARY_FIELD_4_NAME__OpenCLDimensions   Phi__OpenCLDimensions
      #define ANCILLARY_FIELD_4_NAME__OpenCLSize         Phi__OpenCLSize
      #define ANCILLARY_FIELD_4_NAME__OpenCL 				     Phi__OpenCL
      #define ANCILLARY_FIELD_4_NAME__OpenGL 				     Phi__OpenGL
      #define ANCILLARY_FIELD_4_TYPE         				     REAL_OR_COMPLEX
      #define ANCILLARY_FIELD_4_DIMENSIONS               3
      #define ANCILLARY_FIELD_4_SIZE                     XS*YS*ZS

        //gammaBar
      #define ANCILLARY_FIELD_5_NAME         				     gammaBar
      #define ANCILLARY_FIELD_5_NAME__OpenCLDimensions   gammaBar__OpenCLDimensions
      #define ANCILLARY_FIELD_5_NAME__OpenCLSize         gammaBar__OpenCLSize
      #define ANCILLARY_FIELD_5_NAME__OpenCL 				     gammaBar__OpenCL
      #define ANCILLARY_FIELD_5_NAME__OpenGL 				     gammaBar__OpenGL
      #define ANCILLARY_FIELD_5_TYPE         				     REAL_OR_COMPLEX
      #define ANCILLARY_FIELD_5_DIMENSIONS               3
      #define ANCILLARY_FIELD_5_SIZE                     XS*YS*ZS

        //ABar
      #define ANCILLARY_FIELD_6_NAME         				     ABar
      #define ANCILLARY_FIELD_6_NAME__OpenCLDimensions   ABar__OpenCLDimensions
      #define ANCILLARY_FIELD_6_NAME__OpenCLSize         ABar__OpenCLSize
      #define ANCILLARY_FIELD_6_NAME__OpenCL 				     ABar__OpenCL
      #define ANCILLARY_FIELD_6_NAME__OpenGL 				     ABar__OpenGL
      #define ANCILLARY_FIELD_6_TYPE         				     REAL_OR_COMPLEX
      #define ANCILLARY_FIELD_6_DIMENSIONS               3
      #define ANCILLARY_FIELD_6_SIZE                     XS*YS*ZS

        //deviationGammaBar^a
      #define ANCILLARY_FIELD_7_NAME         				     deviationGammaBar_U
      #define ANCILLARY_FIELD_7_NAME__OpenCLDimensions   deviationGammaBar_U__OpenCLDimensions
      #define ANCILLARY_FIELD_7_NAME__OpenCLSize         deviationGammaBar_U__OpenCLSize
      #define ANCILLARY_FIELD_7_NAME__OpenCL 				     deviationGammaBar_U__OpenCL
      #define ANCILLARY_FIELD_7_NAME__OpenGL 				     deviationGammaBar_U__OpenGL
      #define ANCILLARY_FIELD_7_TYPE         				     RC_VECTOR
      #define ANCILLARY_FIELD_7_DIMENSIONS               3
      #define ANCILLARY_FIELD_7_SIZE                     XS*YS*ZS
    #endif
    #if EQUATION==_12_EM || EQUATION==_12 || (EQUATION==_012 || EQUATION==_C_012) && UPDATE__lambda==0
        //H
      #define ANCILLARY_FIELD_8_NAME         				     H
      #define ANCILLARY_FIELD_8_NAME__OpenCLDimensions   H__OpenCLDimensions
      #define ANCILLARY_FIELD_8_NAME__OpenCLSize         H__OpenCLSize
      #define ANCILLARY_FIELD_8_NAME__OpenCL 				     H__OpenCL
      #define ANCILLARY_FIELD_8_NAME__OpenGL 				     H__OpenGL
      #define ANCILLARY_FIELD_8_TYPE         				     REAL_OR_COMPLEX
      #define ANCILLARY_FIELD_8_DIMENSIONS               3
      #define ANCILLARY_FIELD_8_SIZE                     XS*YS*ZS
    #endif
    #if EQUATION==_12_EM || (EQUATION==_12 || EQUATION==_012 || EQUATION==_C_012) && UPDATE__E_U==0
        //H_a
      #define ANCILLARY_FIELD_9_NAME         				     H_D
      #define ANCILLARY_FIELD_9_NAME__OpenCLDimensions   H_D__OpenCLDimensions
      #define ANCILLARY_FIELD_9_NAME__OpenCLSize         H_D__OpenCLSize
      #define ANCILLARY_FIELD_9_NAME__OpenCL 				     H_D__OpenCL
      #define ANCILLARY_FIELD_9_NAME__OpenGL 				     H_D__OpenGL
      #define ANCILLARY_FIELD_9_TYPE         				     RC_VECTOR
      #define ANCILLARY_FIELD_9_DIMENSIONS               3
      #define ANCILLARY_FIELD_9_SIZE                     XS*YS*ZS
    #endif
    #if EQUATION==_3
        //(weak constraint)^A
      #if !RADIATION_BOUNDARY && DISSIPATION==0
        #define ANCILLARY_FIELD_0_NAME         				   constraint_U
        #define ANCILLARY_FIELD_0_NAME__OpenCLDimensions constraint_U__OpenCLDimensions
        #define ANCILLARY_FIELD_0_NAME__OpenCLSize       constraint_U__OpenCLSize
        #define ANCILLARY_FIELD_0_NAME__OpenCL 				   constraint_U__OpenCL
        #define ANCILLARY_FIELD_0_NAME__OpenGL 				   constraint_U__OpenGL
        #define ANCILLARY_FIELD_0_TYPE         				   VECTOR
        #define ANCILLARY_FIELD_0_DIMENSIONS             3
        #define ANCILLARY_FIELD_0_SIZE                   XS*YS*ZS
      #else
        #define ANCILLARY_FIELD_1_NAME         				   constraint_U
        #define ANCILLARY_FIELD_1_NAME__OpenCLDimensions constraint_U__OpenCLDimensions
        #define ANCILLARY_FIELD_1_NAME__OpenCLSize       constraint_U__OpenCLSize
        #define ANCILLARY_FIELD_1_NAME__OpenCL 				   constraint_U__OpenCL
        #define ANCILLARY_FIELD_1_NAME__OpenGL 				   constraint_U__OpenGL
        #define ANCILLARY_FIELD_1_TYPE         				   VECTOR
        #define ANCILLARY_FIELD_1_DIMENSIONS             3
        #define ANCILLARY_FIELD_1_SIZE                   XS*YS*ZS
      #endif
    #endif
    #if EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG
      //blur
      #if !RADIATION_BOUNDARY && DISSIPATION==0
        #define ANCILLARY_FIELD_2_NAME         				     blur
        #define ANCILLARY_FIELD_2_NAME__OpenCLDimensions   blur__OpenCLDimensions
        #define ANCILLARY_FIELD_2_NAME__OpenCLSize         blur__OpenCLSize
        #define ANCILLARY_FIELD_2_NAME__OpenCL 				     blur__OpenCL
        #define ANCILLARY_FIELD_2_NAME__OpenGL 				     blur__OpenGL
        #define ANCILLARY_FIELD_2_TYPE         				     REAL
        #define ANCILLARY_FIELD_2_DIMENSIONS               3
        #define ANCILLARY_FIELD_2_SIZE                     XS*YS*ZS
      #else
        #define ANCILLARY_FIELD_3_NAME         				     blur
        #define ANCILLARY_FIELD_3_NAME__OpenCLDimensions   blur__OpenCLDimensions
        #define ANCILLARY_FIELD_3_NAME__OpenCLSize         blur__OpenCLSize
        #define ANCILLARY_FIELD_3_NAME__OpenCL 				     blur__OpenCL
        #define ANCILLARY_FIELD_3_NAME__OpenGL 				     blur__OpenGL
        #define ANCILLARY_FIELD_3_TYPE         				     REAL
        #define ANCILLARY_FIELD_3_DIMENSIONS               3
        #define ANCILLARY_FIELD_3_SIZE                     XS*YS*ZS
      #endif
    #endif
  #endif
#elif CARRIER==2
    //counter
  #define ANCILLARY_FIELD_0_NAME         					     	 counter
  #define ANCILLARY_FIELD_0_NAME__OpenCLDimensions     	 counter__OpenCLDimensions
  #define ANCILLARY_FIELD_0_NAME__OpenCLSize           	 counter__OpenCLSize
  #define ANCILLARY_FIELD_0_NAME__OpenCL 					     	 counter__OpenCL
  #define ANCILLARY_FIELD_0_NAME__OpenGL 					     	 counter__OpenGL
  #define ANCILLARY_FIELD_0_TYPE         					     	 long
  #define ANCILLARY_FIELD_0_DIMENSIONS                 	 1
  #define ANCILLARY_FIELD_0_SIZE         					     	 XS

    //rho
  #define ANCILLARY_FIELD_1_NAME         					       rho
  #define ANCILLARY_FIELD_1_NAME__OpenCLDimensions       rho__OpenCLDimensions
  #define ANCILLARY_FIELD_1_NAME__OpenCLSize             rho__OpenCLSize
  #define ANCILLARY_FIELD_1_NAME__OpenCL 					       rho__OpenCL
  #define ANCILLARY_FIELD_1_NAME__OpenGL 					       rho__OpenGL
  #define ANCILLARY_FIELD_1_TYPE         					       REAL
  #define ANCILLARY_FIELD_1_DIMENSIONS                   1
  #define ANCILLARY_FIELD_1_SIZE         					       XS

  #if EQUATION==0
      //rand0To1
    #define ANCILLARY_FIELD_2_NAME         					     rand0To1
    #define ANCILLARY_FIELD_2_NAME__OpenCLDimensions     rand0To1__OpenCLDimensions
    #define ANCILLARY_FIELD_2_NAME__OpenCLSize           rand0To1__OpenCLSize
    #define ANCILLARY_FIELD_2_NAME__OpenCL 					     rand0To1__OpenCL
    #define ANCILLARY_FIELD_2_NAME__OpenGL 					     rand0To1__OpenGL
    #define ANCILLARY_FIELD_2_TYPE         					     REAL
    #define ANCILLARY_FIELD_2_DIMENSIONS                 1
    #define ANCILLARY_FIELD_2_SIZE         					     PARTICLES

      //V
    #define ANCILLARY_FIELD_3_NAME         					     V
    #define ANCILLARY_FIELD_3_NAME__OpenCLDimensions     V__OpenCLDimensions
    #define ANCILLARY_FIELD_3_NAME__OpenCLSize           V__OpenCLSize
    #define ANCILLARY_FIELD_3_NAME__OpenCL 					     V__OpenCL
    #define ANCILLARY_FIELD_3_NAME__OpenGL 					     V__OpenGL
    #define ANCILLARY_FIELD_3_TYPE         					     REAL
    #define ANCILLARY_FIELD_3_DIMENSIONS                 1
    #define ANCILLARY_FIELD_3_SIZE         					     XS

    #if ANCILLARY
        //V2
      #define ANCILLARY_FIELD_4_NAME         					   V2
      #define ANCILLARY_FIELD_4_NAME__OpenCLDimensions   V2__OpenCLDimensions
      #define ANCILLARY_FIELD_4_NAME__OpenCLSize         V2__OpenCLSize
      #define ANCILLARY_FIELD_4_NAME__OpenCL 					   V2__OpenCL
      #define ANCILLARY_FIELD_4_NAME__OpenGL 					   V2__OpenGL
      #define ANCILLARY_FIELD_4_TYPE         					   REAL
      #define ANCILLARY_FIELD_4_DIMENSIONS               1
      #define ANCILLARY_FIELD_4_SIZE         					   XS
    #endif
  #else
      //rand0To1
    #if POTENTIAL>0
      #define ANCILLARY_FIELD_2_NAME         					   rand0To1
      #define ANCILLARY_FIELD_2_NAME__OpenCLDimensions   rand0To1__OpenCLDimensions
      #define ANCILLARY_FIELD_2_NAME__OpenCLSize         rand0To1__OpenCLSize
      #define ANCILLARY_FIELD_2_NAME__OpenCL 					   rand0To1__OpenCL
      #define ANCILLARY_FIELD_2_NAME__OpenGL 					   rand0To1__OpenGL
      #define ANCILLARY_FIELD_2_TYPE         					   VECTOR
      #define ANCILLARY_FIELD_2_DIMENSIONS               1
      #if POTENTIAL==1
        #define ANCILLARY_FIELD_2_SIZE         					 PARTICLES
      #else
        #define ANCILLARY_FIELD_2_SIZE         					 XS
      #endif
    #endif

    #if ANCILLARY
        //V
      #if POTENTIAL==0
        #define ANCILLARY_FIELD_2_NAME         					 V
        #define ANCILLARY_FIELD_2_NAME__OpenCLDimensions V__OpenCLDimensions
        #define ANCILLARY_FIELD_2_NAME__OpenCLSize       V__OpenCLSize
        #define ANCILLARY_FIELD_2_NAME__OpenCL 					 V__OpenCL
        #define ANCILLARY_FIELD_2_NAME__OpenGL 					 V__OpenGL
        #define ANCILLARY_FIELD_2_TYPE         					 REAL
        #define ANCILLARY_FIELD_2_DIMENSIONS             1
        #define ANCILLARY_FIELD_2_SIZE         					 XS
      #else
        #define ANCILLARY_FIELD_3_NAME         					 V
        #define ANCILLARY_FIELD_3_NAME__OpenCLDimensions V__OpenCLDimensions
        #define ANCILLARY_FIELD_3_NAME__OpenCLSize       V__OpenCLSize
        #define ANCILLARY_FIELD_3_NAME__OpenCL 					 V__OpenCL
        #define ANCILLARY_FIELD_3_NAME__OpenGL 					 V__OpenGL
        #define ANCILLARY_FIELD_3_TYPE         					 REAL
        #define ANCILLARY_FIELD_3_DIMENSIONS             1
        #define ANCILLARY_FIELD_3_SIZE         					 XS
      #endif
    #endif
  #endif
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  //automatic kernel management
#if CARRIER==0
  #define KERNEL_0 																	     update__x
  #define KERNEL_1 																	     update__v
#elif CARRIER==1
  #if EQUATION==_0 || EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG || EQUATION==_5
    #define KERNEL_0 																     update__lambda
  #endif
  #if EQUATION==_012 || EQUATION==_C_012
    #define KERNEL_0 																     compute__lambda
    #define KERNEL_1 																     update__lambda
  #endif
  #if EQUATION==_0 || EQUATION==_5
    #define KERNEL_1 																     update__mu
  #endif
  #if EQUATION==_1 || EQUATION==_12_EM || EQUATION==_12
    #define KERNEL_0 																     update__phi
    #define KERNEL_1 																     update__A_D
    #define KERNEL_2 																     update__E_U
    #define KERNEL_3 																     compute__B_U
    #define KERNEL_4 																     compute__divE
  #elif EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG
    #define KERNEL_1 																     update__phi
    #define KERNEL_2 																     update__A_D
    #define KERNEL_3 																     update__E_U
    #define KERNEL_4 																     compute__B_U
    #define KERNEL_5 																     compute__divE
  #elif EQUATION==_012 || EQUATION==_C_012
    #define KERNEL_2 																     update__phi
    #define KERNEL_3 																     update__A_D
    #define KERNEL_4 																     compute__E_U
    #define KERNEL_5 																     update__E_U
    #define KERNEL_6 																     compute__B_U
    #define KERNEL_7 																     compute__divE
  #elif EQUATION==_51
    #define KERNEL_4 																     update__phi
    #define KERNEL_5 																     update__A_D
    #define KERNEL_6 																     compute__E_U
    #define KERNEL_7 																     update__E_U
    #define KERNEL_8 																     compute__B_U
    #define KERNEL_9 																     compute__divE
  #endif
  #if EQUATION==_012_KG || EQUATION==_012_C_KG
    #define KERNEL_6 																     update__Phi
    #define KERNEL_7 																     update__d_t__Phi
  #endif
  #if EQUATION==_2
    #define KERNEL_0 																     update__alpha
    #define KERNEL_1 																     update__beta_U
    #define KERNEL_2 																     update__b_U
    #define KERNEL_3 																     update__B
    #define KERNEL_4 																     update__gammaBar_DD
    #define KERNEL_5 																     update__K
    #define KERNEL_6 																     update__ABar_DD
    #define KERNEL_7 																     compute__GammaBar_U
    #define KERNEL_8 																     update__GammaBar_U
    #define KERNEL_9 																     compute__Phi
    #define KERNEL_10																     compute__gammaBar
    #define KERNEL_11 															     compute__ABar
    #define KERNEL_12 															     compute__deviationGammaBar_U
    #define KERNEL_13 															     compute__H
    #define KERNEL_14 															     compute__H_D
  #elif EQUATION==_12_EM || EQUATION==_12
    #define KERNEL_5 																     update__alpha
    #define KERNEL_6 																     update__beta_U
    #define KERNEL_7 																     update__b_U
    #define KERNEL_8 																     update__B
    #define KERNEL_9 																     update__gammaBar_DD
    #define KERNEL_10																     update__K
    #define KERNEL_11																     update__ABar_DD
    #define KERNEL_12																     compute__GammaBar_U
    #define KERNEL_13																     update__GammaBar_U
    #define KERNEL_14																     compute__Phi
    #define KERNEL_15 															     compute__gammaBar
    #define KERNEL_16 															     compute__ABar
    #define KERNEL_17 															     compute__deviationGammaBar_U
    #define KERNEL_18																     compute__H
    #if EQUATION==_12_EM || UPDATE__E_U==0
      #define KERNEL_19 														     compute__H_D
    #endif
  #elif EQUATION==_012 || EQUATION==_C_012
    #define KERNEL_8 																     update__alpha
    #define KERNEL_9 																     update__beta_U
    #define KERNEL_10																     update__b_U
    #define KERNEL_11																     update__B
    #define KERNEL_12 															     update__gammaBar_DD
    #define KERNEL_13																     update__K
    #define KERNEL_14																     update__ABar_DD
    #define KERNEL_15																     compute__GammaBar_U
    #define KERNEL_16																     update__GammaBar_U
    #define KERNEL_17																     compute__Phi
    #define KERNEL_18 															     compute__gammaBar
    #define KERNEL_19 															     compute__ABar
    #define KERNEL_20 															     compute__deviationGammaBar_U
    #if UPDATE__lambda_U==0
      #define KERNEL_21															     compute__H
    #endif
    #if UPDATE__E_U==0
      #define KERNEL_22															     compute__H_D
    #endif
  #endif
  #if EQUATION==_3
    #define KERNEL_0 																     update__phi_U
    #define KERNEL_1 																     update__B1_D
    #define KERNEL_2 																     update__B2_D
    #define KERNEL_3 																     update__B3_D
    #define KERNEL_4 																     update__E1_U
    #define KERNEL_5 																     update__E2_U
    #define KERNEL_6 																     update__E3_U
    #define KERNEL_7 																     compute__constraint_U
  #endif
  #if EQUATION==_4
    #define KERNEL_0 																     update__rho
    #define KERNEL_1 																     update__v_U
    #define KERNEL_2 																     update__p
  #endif
  #if EQUATION==_51
    #define KERNEL_0 																     update__psiR
    #define KERNEL_1 																     update__psiI
    #define KERNEL_2 																     update__d_t__psiR
    #define KERNEL_3 																     update__d_t__psiI
  #endif
  #if EQUATION==_01 || EQUATION==_012_KG || EQUATION==_012_C_KG
    #define KERNEL_8 	  															   compute__blur
  #endif
#else
  #define KERNEL_0 																	     update__x
  #define KERNEL_1 																	     update__v
  #if EQUATION==0
    #define KERNEL_2 																	   update__psiR
    #define KERNEL_3 																	   update__psiI
    #define KERNEL_4																	   limit__x
    #define KERNEL_5																	   damp__v
    #define KERNEL_6 																	   compute__rho__from__psi
    #define KERNEL_7 																	   compute__V__from__psi
    #define KERNEL_8 																	   compute__rho__counterFromParticles
    #define KERNEL_9 																	   compute__V__counterFromParticles
    #define KERNEL_10 																   compute__V2__counterFromParticles
    #define KERNEL_11																	   compute__momentFromCounter
    #define KERNEL_12 																   compute__V2
  #else
    #define KERNEL_2 																	   compute__rho__counterFromParticles
    #define KERNEL_3																	   compute__momentFromCounter
    #define KERNEL_4																	   compute__V
  #endif
#endif
