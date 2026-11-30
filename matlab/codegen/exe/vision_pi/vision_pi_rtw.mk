###########################################################################
## Makefile generated for component 'vision_pi'. 
## 
## Makefile     : vision_pi_rtw.mk
## Generated on : Mon Nov 30 07:58:54 2026
## Final product: $(START_DIR)/vision_pi.elf
## Product type : executable
## 
###########################################################################

###########################################################################
## MACROS
###########################################################################

# Macro Descriptions:
# PRODUCT_NAME            Name of the system to build
# MAKEFILE                Name of this makefile

PRODUCT_NAME              = vision_pi
MAKEFILE                  = vision_pi_rtw.mk
MATLAB_ROOT               = $(MATLAB_WORKSPACE)/usr/local/MATLAB/R2026a
MATLAB_BIN                = $(MATLAB_WORKSPACE)/usr/local/MATLAB/R2026a/bin
MATLAB_ARCH_BIN           = $(MATLAB_BIN)/glnxa64
START_DIR                 = $(MATLAB_WORKSPACE)/home/sourcera/Desktop/sistemas_emb/reto/p5/matlab
TGT_FCN_LIB               = ISO_C
SOLVER_OBJ                = 
CLASSIC_INTERFACE         = 0
MODEL_HAS_DYNAMICALLY_LOADED_SFCNS = 
RELATIVE_PATH_TO_ANCHOR   = ../../..
LINUX_TARGET_CUSTOM_LIBS  = -lSDL -lmwraspiperipheral -lgpiod
CUSTOM_C_FLAGS            = 
CUSTOM_CPP_FLAGS          = 
C_STANDARD_OPTS           = 
CPP_STANDARD_OPTS         = 

###########################################################################
## TOOLCHAIN SPECIFICATIONS
###########################################################################

# Toolchain Name:          GNU GCC RPIUtils
# Supported Version(s):    
# ToolchainInfo Version:   2026a
# Specification Revision:  1.0
# 

#-----------
# MACROS
#-----------

CCOUTPUTFLAG = --output_file=
LDOUTPUTFLAG = --output_file=

TOOLCHAIN_SRCS = 
TOOLCHAIN_INCS = 
TOOLCHAIN_LIBS = -lm -lrt -lpthread -ldl -lm -lstdc++ -lrt -lpthread -ldl

FORMAT_FOR_ECHO_SH               = ""'$1'
FORMAT_FOR_ECHO                  = $(FORMAT_FOR_ECHO_SH)
HASH                             = \#
SEMICOLON                        = ;
OPEN_PAREN                       = (
CLOSE_PAREN                      = )
ESCAPE_SPECIAL_CHARS             = $(strip $(subst $(CLOSE_PAREN),\$(CLOSE_PAREN),\
	$(subst $(OPEN_PAREN),\$(OPEN_PAREN),\
	$(subst &,\&,\
	$(subst ~,\~,\
	$(subst ?,\?,\
	$(subst *,\*,\
	$(subst },\},\
	$(subst {,\{,\
	$(subst >,\>,\
	$(subst <,\<,\
	$(subst !,\!,\
	$(subst ],\],\
	$(subst [,\[,\
	$(subst $(HASH),\$(HASH),\
	$(subst \\,\\\,\
	$(subst ',\',\
	$(subst ",\",\
	$1))))))))))))))))))

#------------------------
# BUILD TOOL COMMANDS
#------------------------

# Assembler: GNU GCC RPIUtils Assembler
AS = as

# C Compiler: GNU GCC RPIUtils C Compiler
CC = gcc

# Linker: GNU GCC RPIUtils Linker
LD = gcc

# C++ Compiler: GNU GCC RPIUtils C++ Compiler
CPP = g++

# C++ Linker: GNU GCC RPIUtils C++ Linker
CPP_LD = g++

# Archiver: GNU GCC RPIUtils Archiver
AR = ar

# MEX Tool: MEX Tool
MEX_PATH = $(MATLAB_ARCH_BIN)
MEX = "$(MEX_PATH)/mex"

# Download: Download
DOWNLOAD =

# Execute: Execute
EXECUTE = $(PRODUCT)

# Builder: Make Tool
MAKE = make


#-------------------------
# Directives/Utilities
#-------------------------

ASDEBUG             = -g
AS_OUTPUT_FLAG      = -o
CDEBUG              = -g
C_OUTPUT_FLAG       = -o
LDDEBUG             = -g
OUTPUT_FLAG         = -o
CPPDEBUG            = -g
CPP_OUTPUT_FLAG     = -o
CPPLDDEBUG          = -g
OUTPUT_FLAG         = -o
ARDEBUG             =
STATICLIB_OUTPUT_FLAG =
MEX_DEBUG           = -g
RM                  =
ECHO                = echo
MV                  =
RUN                 =

#--------------------------------------
# "Faster Runs" Build Configuration
#--------------------------------------

ARFLAGS              = -r
ASFLAGS              = -c \
                       $(ASFLAGS_ADDITIONAL) \
                       $(INCLUDES)
CFLAGS               = -c \
                       -MMD -MP -MF"$(@:%.o=%.dep)" -MT"$@"  \
                       -O2 \
                        -DMW_NUM_CORES=$(shell nproc)  \
                       $(CUSTOM_C_FLAGS)
CPPFLAGS             = -c \
                       -MMD -MP -MF"$(@:%.o=%.dep)" -MT"$@"  \
                       -fpermissive  \
                       -O2 \
                        -DMW_NUM_CORES=$(shell nproc)  \
                       $(CUSTOM_CPP_FLAGS)
CPP_LDFLAGS          = -Wl,--no-as-needed
CPP_SHAREDLIB_LDFLAGS  = -shared  \
                         -Wl,--no-as-needed
DOWNLOAD_FLAGS       =
EXECUTE_FLAGS        =
LDFLAGS              = -Wl,--no-as-needed
MEX_CPPFLAGS         =
MEX_CPPLDFLAGS       =
MEX_CFLAGS           =
MEX_LDFLAGS          =
MAKE_FLAGS           = -j$(($(nproc)+1)) -Otarget -f $(MAKEFILE)
SHAREDLIB_LDFLAGS    = -shared  \
                       -Wl,--no-as-needed



###########################################################################
## OUTPUT INFO
###########################################################################

PRODUCT = $(START_DIR)/vision_pi.elf
PRODUCT_TYPE = "executable"
BUILD_TYPE = "Executable"

###########################################################################
## INCLUDE PATHS
###########################################################################

INCLUDES_BUILDINFO = -I$(START_DIR)/codegen/exe/vision_pi -I$(START_DIR) -I$(MATLAB_ROOT)/toolbox/rpib/rpiutils/include -I$(MATLAB_ROOT)/toolbox/rpib/raspiML/unifiedserver -I$(START_DIR)/codegen/exe/vision_pi/examples -I$(MATLAB_ROOT)/toolbox/rpib/raspiML/include -I$(MATLAB_ROOT)/toolbox/coder/rtiostream/src/utils -I$(MATLAB_ROOT)/extern/include

INCLUDES = $(INCLUDES_BUILDINFO)

###########################################################################
## DEFINES
###########################################################################

DEFINES_ = -D_MW_MATLABTGT_ -D__MW_TARGET_USE_HARDWARE_RESOURCES_H__ -DMW_MATLABTARGET
DEFINES_CUSTOM = 
DEFINES_SKIPFORSIL = -D__linux__ -DARM_PROJECT -D_USE_TARGET_UDP_ -D_RUNONTARGETHARDWARE_BUILD_ -DSTACK_SIZE=200000
DEFINES_STANDARD = -DMODEL=vision_pi

DEFINES = $(DEFINES_) $(DEFINES_CUSTOM) $(DEFINES_SKIPFORSIL) $(DEFINES_STANDARD)

###########################################################################
## SOURCE FILES
###########################################################################

SRCS = $(MATLAB_ROOT)/toolbox/rpib/rpiutils/src/MW_SDL_video_display.c $(START_DIR)/codegen/exe/vision_pi/coder_posix_time.c $(START_DIR)/codegen/exe/vision_pi/vision_pi_main_terminate.c $(START_DIR)/codegen/exe/vision_pi/vision_pi_data.c $(START_DIR)/codegen/exe/vision_pi/rt_nonfinite.c $(START_DIR)/codegen/exe/vision_pi/rtGetNaN.c $(START_DIR)/codegen/exe/vision_pi/rtGetInf.c $(START_DIR)/codegen/exe/vision_pi/vision_pi_initialize.c $(START_DIR)/codegen/exe/vision_pi/vision_pi_terminate.c $(START_DIR)/codegen/exe/vision_pi/vision_pi.c $(START_DIR)/codegen/exe/vision_pi/raspi.c $(START_DIR)/codegen/exe/vision_pi/tic.c $(START_DIR)/codegen/exe/vision_pi/webcam.c $(START_DIR)/codegen/exe/vision_pi/eye.c $(START_DIR)/codegen/exe/vision_pi/procesar_frame.c $(START_DIR)/codegen/exe/vision_pi/hsv_mascara.c $(START_DIR)/codegen/exe/vision_pi/minOrMax.c $(START_DIR)/codegen/exe/vision_pi/ixfun.c $(START_DIR)/codegen/exe/vision_pi/findHelper.c $(START_DIR)/codegen/exe/vision_pi/morf.c $(START_DIR)/codegen/exe/vision_pi/bwlabel.c $(START_DIR)/codegen/exe/vision_pi/accumarray.c $(START_DIR)/codegen/exe/vision_pi/any.c $(START_DIR)/codegen/exe/vision_pi/mod.c $(START_DIR)/codegen/exe/vision_pi/trazar_contorno.c $(START_DIR)/codegen/exe/vision_pi/puntos_sin_distorsion.c $(START_DIR)/codegen/exe/vision_pi/sum.c $(START_DIR)/codegen/exe/vision_pi/ocv_aprox_poligono.c $(START_DIR)/codegen/exe/vision_pi/ocv_transformacion_perspectiva.c $(START_DIR)/codegen/exe/vision_pi/mldivide.c $(START_DIR)/codegen/exe/vision_pi/norm.c $(START_DIR)/codegen/exe/vision_pi/svd.c $(START_DIR)/codegen/exe/vision_pi/svd1.c $(START_DIR)/codegen/exe/vision_pi/xzlangeM.c $(START_DIR)/codegen/exe/vision_pi/xnrm2.c $(START_DIR)/codegen/exe/vision_pi/xdotc.c $(START_DIR)/codegen/exe/vision_pi/det.c $(START_DIR)/codegen/exe/vision_pi/diag.c $(START_DIR)/codegen/exe/vision_pi/all.c $(START_DIR)/codegen/exe/vision_pi/mrdivide_helper.c $(START_DIR)/codegen/exe/vision_pi/inv.c $(START_DIR)/codegen/exe/vision_pi/meshgrid.c $(START_DIR)/codegen/exe/vision_pi/interp2.c $(START_DIR)/codegen/exe/vision_pi/isequal.c $(START_DIR)/codegen/exe/vision_pi/abs.c $(START_DIR)/codegen/exe/vision_pi/combineVectorElements.c $(START_DIR)/codegen/exe/vision_pi/contornos_figuras.c $(START_DIR)/codegen/exe/vision_pi/primer_pixel.c $(START_DIR)/codegen/exe/vision_pi/separar_pegadas.c $(START_DIR)/codegen/exe/vision_pi/median.c $(START_DIR)/codegen/exe/vision_pi/quickselect.c $(START_DIR)/codegen/exe/vision_pi/nombre_color.c $(START_DIR)/codegen/exe/vision_pi/cat.c $(START_DIR)/codegen/exe/vision_pi/rasgos_forma.c $(START_DIR)/codegen/exe/vision_pi/sortLE.c $(START_DIR)/codegen/exe/vision_pi/diff.c $(START_DIR)/codegen/exe/vision_pi/colon.c $(START_DIR)/codegen/exe/vision_pi/contar_esquinas.c $(START_DIR)/codegen/exe/vision_pi/dibujar_vista.c $(START_DIR)/codegen/exe/vision_pi/letra_5x7.c $(START_DIR)/codegen/exe/vision_pi/toc.c $(START_DIR)/codegen/exe/vision_pi/CoderTimeAPI.c $(START_DIR)/codegen/exe/vision_pi/examples/main.c $(START_DIR)/codegen/exe/vision_pi/homografia_verde.c $(START_DIR)/codegen/exe/vision_pi/esquinas_desde_homografia.c $(START_DIR)/codegen/exe/vision_pi/pose_camara.c $(START_DIR)/codegen/exe/vision_pi/ocv_warp_perspectiva.c $(START_DIR)/codegen/exe/vision_pi/centro_camara.c $(START_DIR)/codegen/exe/vision_pi/analizar_piezas.c $(START_DIR)/codegen/exe/vision_pi/floor.c $(START_DIR)/codegen/exe/vision_pi/useConstantDim.c $(START_DIR)/codegen/exe/vision_pi/sqrt.c $(START_DIR)/codegen/exe/vision_pi/xaxpy.c $(START_DIR)/codegen/exe/vision_pi/xrotg.c $(START_DIR)/codegen/exe/vision_pi/xrot.c $(START_DIR)/codegen/exe/vision_pi/xswap.c $(START_DIR)/codegen/exe/vision_pi/rellenar_huecos.c $(START_DIR)/codegen/exe/vision_pi/vmedian.c $(START_DIR)/codegen/exe/vision_pi/sortrows.c $(START_DIR)/codegen/exe/vision_pi/sort.c $(START_DIR)/codegen/exe/vision_pi/sortIdx.c $(START_DIR)/codegen/exe/vision_pi/acos.c $(START_DIR)/codegen/exe/vision_pi/xzlascl.c $(START_DIR)/codegen/exe/vision_pi/find.c $(START_DIR)/codegen/exe/vision_pi/div.c $(START_DIR)/codegen/exe/vision_pi/ocv_centroide.c $(START_DIR)/codegen/exe/vision_pi/vision_pi_emxutil.c $(MATLAB_ROOT)/toolbox/rpib/raspiML/src/MW_raspi_init.c $(MATLAB_ROOT)/toolbox/rpib/raspiML/src/periphs/MW_Pyserver_control.c $(MATLAB_ROOT)/toolbox/rpib/raspiML/src/linuxtimelogger/linuxTimeLogger.c

ALL_SRCS = $(SRCS)

###########################################################################
## OBJECTS
###########################################################################

OBJS = MW_SDL_video_display.c.o coder_posix_time.c.o vision_pi_main_terminate.c.o vision_pi_data.c.o rt_nonfinite.c.o rtGetNaN.c.o rtGetInf.c.o vision_pi_initialize.c.o vision_pi_terminate.c.o vision_pi.c.o raspi.c.o tic.c.o webcam.c.o eye.c.o procesar_frame.c.o hsv_mascara.c.o minOrMax.c.o ixfun.c.o findHelper.c.o morf.c.o bwlabel.c.o accumarray.c.o any.c.o mod.c.o trazar_contorno.c.o puntos_sin_distorsion.c.o sum.c.o ocv_aprox_poligono.c.o ocv_transformacion_perspectiva.c.o mldivide.c.o norm.c.o svd.c.o svd1.c.o xzlangeM.c.o xnrm2.c.o xdotc.c.o det.c.o diag.c.o all.c.o mrdivide_helper.c.o inv.c.o meshgrid.c.o interp2.c.o isequal.c.o abs.c.o combineVectorElements.c.o contornos_figuras.c.o primer_pixel.c.o separar_pegadas.c.o median.c.o quickselect.c.o nombre_color.c.o cat.c.o rasgos_forma.c.o sortLE.c.o diff.c.o colon.c.o contar_esquinas.c.o dibujar_vista.c.o letra_5x7.c.o toc.c.o CoderTimeAPI.c.o main.c.o homografia_verde.c.o esquinas_desde_homografia.c.o pose_camara.c.o ocv_warp_perspectiva.c.o centro_camara.c.o analizar_piezas.c.o floor.c.o useConstantDim.c.o sqrt.c.o xaxpy.c.o xrotg.c.o xrot.c.o xswap.c.o rellenar_huecos.c.o vmedian.c.o sortrows.c.o sort.c.o sortIdx.c.o acos.c.o xzlascl.c.o find.c.o div.c.o ocv_centroide.c.o vision_pi_emxutil.c.o MW_raspi_init.c.o MW_Pyserver_control.c.o linuxTimeLogger.c.o

ALL_OBJS = $(OBJS)

###########################################################################
## PREBUILT OBJECT FILES
###########################################################################

PREBUILT_OBJS = 

###########################################################################
## LIBRARIES
###########################################################################

LIBS = $(LINUX_TARGET_LIBS_MACRO)

###########################################################################
## SYSTEM LIBRARIES
###########################################################################

SYSTEM_LIBS = 

###########################################################################
## ADDITIONAL TOOLCHAIN FLAGS
###########################################################################

#---------------
# C Compiler
#---------------

CFLAGS_ = -fopenmp
CFLAGS_BASIC = $(DEFINES) $(INCLUDES)

CFLAGS += $(CFLAGS_) $(CFLAGS_BASIC)

#-----------------
# C++ Compiler
#-----------------

CPPFLAGS_ = -fopenmp
CPPFLAGS_BASIC = $(DEFINES) $(INCLUDES)

CPPFLAGS += $(CPPFLAGS_) $(CPPFLAGS_BASIC)

#---------------
# C++ Linker
#---------------

CPP_LDFLAGS_ = -fopenmp

CPP_LDFLAGS += $(CPP_LDFLAGS_)

#------------------------------
# C++ Shared Library Linker
#------------------------------

CPP_SHAREDLIB_LDFLAGS_ = -fopenmp

CPP_SHAREDLIB_LDFLAGS += $(CPP_SHAREDLIB_LDFLAGS_)

#-----------
# Linker
#-----------

LDFLAGS_ = -fopenmp

LDFLAGS += $(LDFLAGS_)

#--------------------------
# Shared Library Linker
#--------------------------

SHAREDLIB_LDFLAGS_ = -fopenmp

SHAREDLIB_LDFLAGS += $(SHAREDLIB_LDFLAGS_)

###########################################################################
## INLINED COMMANDS
###########################################################################


DERIVED_SRCS = $(subst .o,.dep,$(OBJS))

build:

%.dep:



-include codertarget_assembly_flags.mk
-include *.dep


###########################################################################
## PHONY TARGETS
###########################################################################

.PHONY : all build buildobj clean info prebuild download execute


all : build
	echo $(call FORMAT_FOR_ECHO,### Successfully generated all binary outputs.)


build : prebuild $(PRODUCT)


buildobj : prebuild $(OBJS) $(PREBUILT_OBJS) $(LIBS)
	echo $(call FORMAT_FOR_ECHO,### Successfully generated all binary outputs.)


prebuild : 


download : $(PRODUCT)


execute : download
	echo $(call FORMAT_FOR_ECHO,### Invoking postbuild tool Execute ...)
	$(EXECUTE) $(EXECUTE_FLAGS)
	echo $(call FORMAT_FOR_ECHO,### Done invoking postbuild tool.)


###########################################################################
## FINAL TARGET
###########################################################################

#-------------------------------------------
# Create a standalone executable            
#-------------------------------------------

$(PRODUCT) : $(OBJS) $(PREBUILT_OBJS) $(LIBS)
	echo $(call FORMAT_FOR_ECHO,### Creating standalone executable "$(PRODUCT)" ...)
	$(LD) $(LDFLAGS) -o $(PRODUCT) $(OBJS) $(LIBS) $(SYSTEM_LIBS) $(TOOLCHAIN_LIBS)
	echo $(call FORMAT_FOR_ECHO,### Created: "$(PRODUCT)")


###########################################################################
## INTERMEDIATE TARGETS
###########################################################################

#---------------------
# SOURCE-TO-OBJECT
#---------------------

%.c.o : %.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.cpp.o : %.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.s.o : %.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.c.o : $(RELATIVE_PATH_TO_ANCHOR)/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.cpp.o : $(RELATIVE_PATH_TO_ANCHOR)/%.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.s.o : $(RELATIVE_PATH_TO_ANCHOR)/%.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.c.o : $(START_DIR)/codegen/exe/vision_pi/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.cpp.o : $(START_DIR)/codegen/exe/vision_pi/%.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.s.o : $(START_DIR)/codegen/exe/vision_pi/%.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.c.o : $(START_DIR)/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.cpp.o : $(START_DIR)/%.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.s.o : $(START_DIR)/%.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.c.o : $(START_DIR)/codegen/exe/vision_pi/examples/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.cpp.o : $(START_DIR)/codegen/exe/vision_pi/examples/%.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.s.o : $(START_DIR)/codegen/exe/vision_pi/examples/%.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


MW_SDL_video_display.c.o : $(MATLAB_ROOT)/toolbox/rpib/rpiutils/src/MW_SDL_video_display.c
	$(CC) $(CFLAGS) -o "$@" "$<"


coder_posix_time.c.o : $(START_DIR)/codegen/exe/vision_pi/coder_posix_time.c
	$(CC) $(CFLAGS) -o "$@" "$<"


vision_pi_main_terminate.c.o : $(START_DIR)/codegen/exe/vision_pi/vision_pi_main_terminate.c
	$(CC) $(CFLAGS) -o "$@" "$<"


vision_pi_data.c.o : $(START_DIR)/codegen/exe/vision_pi/vision_pi_data.c
	$(CC) $(CFLAGS) -o "$@" "$<"


rt_nonfinite.c.o : $(START_DIR)/codegen/exe/vision_pi/rt_nonfinite.c
	$(CC) $(CFLAGS) -o "$@" "$<"


rtGetNaN.c.o : $(START_DIR)/codegen/exe/vision_pi/rtGetNaN.c
	$(CC) $(CFLAGS) -o "$@" "$<"


rtGetInf.c.o : $(START_DIR)/codegen/exe/vision_pi/rtGetInf.c
	$(CC) $(CFLAGS) -o "$@" "$<"


vision_pi_initialize.c.o : $(START_DIR)/codegen/exe/vision_pi/vision_pi_initialize.c
	$(CC) $(CFLAGS) -o "$@" "$<"


vision_pi_terminate.c.o : $(START_DIR)/codegen/exe/vision_pi/vision_pi_terminate.c
	$(CC) $(CFLAGS) -o "$@" "$<"


vision_pi.c.o : $(START_DIR)/codegen/exe/vision_pi/vision_pi.c
	$(CC) $(CFLAGS) -o "$@" "$<"


raspi.c.o : $(START_DIR)/codegen/exe/vision_pi/raspi.c
	$(CC) $(CFLAGS) -o "$@" "$<"


tic.c.o : $(START_DIR)/codegen/exe/vision_pi/tic.c
	$(CC) $(CFLAGS) -o "$@" "$<"


webcam.c.o : $(START_DIR)/codegen/exe/vision_pi/webcam.c
	$(CC) $(CFLAGS) -o "$@" "$<"


eye.c.o : $(START_DIR)/codegen/exe/vision_pi/eye.c
	$(CC) $(CFLAGS) -o "$@" "$<"


procesar_frame.c.o : $(START_DIR)/codegen/exe/vision_pi/procesar_frame.c
	$(CC) $(CFLAGS) -o "$@" "$<"


hsv_mascara.c.o : $(START_DIR)/codegen/exe/vision_pi/hsv_mascara.c
	$(CC) $(CFLAGS) -o "$@" "$<"


minOrMax.c.o : $(START_DIR)/codegen/exe/vision_pi/minOrMax.c
	$(CC) $(CFLAGS) -o "$@" "$<"


ixfun.c.o : $(START_DIR)/codegen/exe/vision_pi/ixfun.c
	$(CC) $(CFLAGS) -o "$@" "$<"


findHelper.c.o : $(START_DIR)/codegen/exe/vision_pi/findHelper.c
	$(CC) $(CFLAGS) -o "$@" "$<"


morf.c.o : $(START_DIR)/codegen/exe/vision_pi/morf.c
	$(CC) $(CFLAGS) -o "$@" "$<"


bwlabel.c.o : $(START_DIR)/codegen/exe/vision_pi/bwlabel.c
	$(CC) $(CFLAGS) -o "$@" "$<"


accumarray.c.o : $(START_DIR)/codegen/exe/vision_pi/accumarray.c
	$(CC) $(CFLAGS) -o "$@" "$<"


any.c.o : $(START_DIR)/codegen/exe/vision_pi/any.c
	$(CC) $(CFLAGS) -o "$@" "$<"


mod.c.o : $(START_DIR)/codegen/exe/vision_pi/mod.c
	$(CC) $(CFLAGS) -o "$@" "$<"


trazar_contorno.c.o : $(START_DIR)/codegen/exe/vision_pi/trazar_contorno.c
	$(CC) $(CFLAGS) -o "$@" "$<"


puntos_sin_distorsion.c.o : $(START_DIR)/codegen/exe/vision_pi/puntos_sin_distorsion.c
	$(CC) $(CFLAGS) -o "$@" "$<"


sum.c.o : $(START_DIR)/codegen/exe/vision_pi/sum.c
	$(CC) $(CFLAGS) -o "$@" "$<"


ocv_aprox_poligono.c.o : $(START_DIR)/codegen/exe/vision_pi/ocv_aprox_poligono.c
	$(CC) $(CFLAGS) -o "$@" "$<"


ocv_transformacion_perspectiva.c.o : $(START_DIR)/codegen/exe/vision_pi/ocv_transformacion_perspectiva.c
	$(CC) $(CFLAGS) -o "$@" "$<"


mldivide.c.o : $(START_DIR)/codegen/exe/vision_pi/mldivide.c
	$(CC) $(CFLAGS) -o "$@" "$<"


norm.c.o : $(START_DIR)/codegen/exe/vision_pi/norm.c
	$(CC) $(CFLAGS) -o "$@" "$<"


svd.c.o : $(START_DIR)/codegen/exe/vision_pi/svd.c
	$(CC) $(CFLAGS) -o "$@" "$<"


svd1.c.o : $(START_DIR)/codegen/exe/vision_pi/svd1.c
	$(CC) $(CFLAGS) -o "$@" "$<"


xzlangeM.c.o : $(START_DIR)/codegen/exe/vision_pi/xzlangeM.c
	$(CC) $(CFLAGS) -o "$@" "$<"


xnrm2.c.o : $(START_DIR)/codegen/exe/vision_pi/xnrm2.c
	$(CC) $(CFLAGS) -o "$@" "$<"


xdotc.c.o : $(START_DIR)/codegen/exe/vision_pi/xdotc.c
	$(CC) $(CFLAGS) -o "$@" "$<"


det.c.o : $(START_DIR)/codegen/exe/vision_pi/det.c
	$(CC) $(CFLAGS) -o "$@" "$<"


diag.c.o : $(START_DIR)/codegen/exe/vision_pi/diag.c
	$(CC) $(CFLAGS) -o "$@" "$<"


all.c.o : $(START_DIR)/codegen/exe/vision_pi/all.c
	$(CC) $(CFLAGS) -o "$@" "$<"


mrdivide_helper.c.o : $(START_DIR)/codegen/exe/vision_pi/mrdivide_helper.c
	$(CC) $(CFLAGS) -o "$@" "$<"


inv.c.o : $(START_DIR)/codegen/exe/vision_pi/inv.c
	$(CC) $(CFLAGS) -o "$@" "$<"


meshgrid.c.o : $(START_DIR)/codegen/exe/vision_pi/meshgrid.c
	$(CC) $(CFLAGS) -o "$@" "$<"


interp2.c.o : $(START_DIR)/codegen/exe/vision_pi/interp2.c
	$(CC) $(CFLAGS) -o "$@" "$<"


isequal.c.o : $(START_DIR)/codegen/exe/vision_pi/isequal.c
	$(CC) $(CFLAGS) -o "$@" "$<"


abs.c.o : $(START_DIR)/codegen/exe/vision_pi/abs.c
	$(CC) $(CFLAGS) -o "$@" "$<"


combineVectorElements.c.o : $(START_DIR)/codegen/exe/vision_pi/combineVectorElements.c
	$(CC) $(CFLAGS) -o "$@" "$<"


contornos_figuras.c.o : $(START_DIR)/codegen/exe/vision_pi/contornos_figuras.c
	$(CC) $(CFLAGS) -o "$@" "$<"


primer_pixel.c.o : $(START_DIR)/codegen/exe/vision_pi/primer_pixel.c
	$(CC) $(CFLAGS) -o "$@" "$<"


separar_pegadas.c.o : $(START_DIR)/codegen/exe/vision_pi/separar_pegadas.c
	$(CC) $(CFLAGS) -o "$@" "$<"


median.c.o : $(START_DIR)/codegen/exe/vision_pi/median.c
	$(CC) $(CFLAGS) -o "$@" "$<"


quickselect.c.o : $(START_DIR)/codegen/exe/vision_pi/quickselect.c
	$(CC) $(CFLAGS) -o "$@" "$<"


nombre_color.c.o : $(START_DIR)/codegen/exe/vision_pi/nombre_color.c
	$(CC) $(CFLAGS) -o "$@" "$<"


cat.c.o : $(START_DIR)/codegen/exe/vision_pi/cat.c
	$(CC) $(CFLAGS) -o "$@" "$<"


rasgos_forma.c.o : $(START_DIR)/codegen/exe/vision_pi/rasgos_forma.c
	$(CC) $(CFLAGS) -o "$@" "$<"


sortLE.c.o : $(START_DIR)/codegen/exe/vision_pi/sortLE.c
	$(CC) $(CFLAGS) -o "$@" "$<"


diff.c.o : $(START_DIR)/codegen/exe/vision_pi/diff.c
	$(CC) $(CFLAGS) -o "$@" "$<"


colon.c.o : $(START_DIR)/codegen/exe/vision_pi/colon.c
	$(CC) $(CFLAGS) -o "$@" "$<"


contar_esquinas.c.o : $(START_DIR)/codegen/exe/vision_pi/contar_esquinas.c
	$(CC) $(CFLAGS) -o "$@" "$<"


dibujar_vista.c.o : $(START_DIR)/codegen/exe/vision_pi/dibujar_vista.c
	$(CC) $(CFLAGS) -o "$@" "$<"


letra_5x7.c.o : $(START_DIR)/codegen/exe/vision_pi/letra_5x7.c
	$(CC) $(CFLAGS) -o "$@" "$<"


toc.c.o : $(START_DIR)/codegen/exe/vision_pi/toc.c
	$(CC) $(CFLAGS) -o "$@" "$<"


CoderTimeAPI.c.o : $(START_DIR)/codegen/exe/vision_pi/CoderTimeAPI.c
	$(CC) $(CFLAGS) -o "$@" "$<"


main.c.o : $(START_DIR)/codegen/exe/vision_pi/examples/main.c
	$(CC) $(CFLAGS) -o "$@" "$<"


homografia_verde.c.o : $(START_DIR)/codegen/exe/vision_pi/homografia_verde.c
	$(CC) $(CFLAGS) -o "$@" "$<"


esquinas_desde_homografia.c.o : $(START_DIR)/codegen/exe/vision_pi/esquinas_desde_homografia.c
	$(CC) $(CFLAGS) -o "$@" "$<"


pose_camara.c.o : $(START_DIR)/codegen/exe/vision_pi/pose_camara.c
	$(CC) $(CFLAGS) -o "$@" "$<"


ocv_warp_perspectiva.c.o : $(START_DIR)/codegen/exe/vision_pi/ocv_warp_perspectiva.c
	$(CC) $(CFLAGS) -o "$@" "$<"


centro_camara.c.o : $(START_DIR)/codegen/exe/vision_pi/centro_camara.c
	$(CC) $(CFLAGS) -o "$@" "$<"


analizar_piezas.c.o : $(START_DIR)/codegen/exe/vision_pi/analizar_piezas.c
	$(CC) $(CFLAGS) -o "$@" "$<"


floor.c.o : $(START_DIR)/codegen/exe/vision_pi/floor.c
	$(CC) $(CFLAGS) -o "$@" "$<"


useConstantDim.c.o : $(START_DIR)/codegen/exe/vision_pi/useConstantDim.c
	$(CC) $(CFLAGS) -o "$@" "$<"


sqrt.c.o : $(START_DIR)/codegen/exe/vision_pi/sqrt.c
	$(CC) $(CFLAGS) -o "$@" "$<"


xaxpy.c.o : $(START_DIR)/codegen/exe/vision_pi/xaxpy.c
	$(CC) $(CFLAGS) -o "$@" "$<"


xrotg.c.o : $(START_DIR)/codegen/exe/vision_pi/xrotg.c
	$(CC) $(CFLAGS) -o "$@" "$<"


xrot.c.o : $(START_DIR)/codegen/exe/vision_pi/xrot.c
	$(CC) $(CFLAGS) -o "$@" "$<"


xswap.c.o : $(START_DIR)/codegen/exe/vision_pi/xswap.c
	$(CC) $(CFLAGS) -o "$@" "$<"


rellenar_huecos.c.o : $(START_DIR)/codegen/exe/vision_pi/rellenar_huecos.c
	$(CC) $(CFLAGS) -o "$@" "$<"


vmedian.c.o : $(START_DIR)/codegen/exe/vision_pi/vmedian.c
	$(CC) $(CFLAGS) -o "$@" "$<"


sortrows.c.o : $(START_DIR)/codegen/exe/vision_pi/sortrows.c
	$(CC) $(CFLAGS) -o "$@" "$<"


sort.c.o : $(START_DIR)/codegen/exe/vision_pi/sort.c
	$(CC) $(CFLAGS) -o "$@" "$<"


sortIdx.c.o : $(START_DIR)/codegen/exe/vision_pi/sortIdx.c
	$(CC) $(CFLAGS) -o "$@" "$<"


acos.c.o : $(START_DIR)/codegen/exe/vision_pi/acos.c
	$(CC) $(CFLAGS) -o "$@" "$<"


xzlascl.c.o : $(START_DIR)/codegen/exe/vision_pi/xzlascl.c
	$(CC) $(CFLAGS) -o "$@" "$<"


find.c.o : $(START_DIR)/codegen/exe/vision_pi/find.c
	$(CC) $(CFLAGS) -o "$@" "$<"


div.c.o : $(START_DIR)/codegen/exe/vision_pi/div.c
	$(CC) $(CFLAGS) -o "$@" "$<"


ocv_centroide.c.o : $(START_DIR)/codegen/exe/vision_pi/ocv_centroide.c
	$(CC) $(CFLAGS) -o "$@" "$<"


vision_pi_emxutil.c.o : $(START_DIR)/codegen/exe/vision_pi/vision_pi_emxutil.c
	$(CC) $(CFLAGS) -o "$@" "$<"


MW_raspi_init.c.o : $(MATLAB_ROOT)/toolbox/rpib/raspiML/src/MW_raspi_init.c
	$(CC) $(CFLAGS) -o "$@" "$<"


MW_Pyserver_control.c.o : $(MATLAB_ROOT)/toolbox/rpib/raspiML/src/periphs/MW_Pyserver_control.c
	$(CC) $(CFLAGS) -o "$@" "$<"


linuxTimeLogger.c.o : $(MATLAB_ROOT)/toolbox/rpib/raspiML/src/linuxtimelogger/linuxTimeLogger.c
	$(CC) $(CFLAGS) -o "$@" "$<"


###########################################################################
## DEPENDENCIES
###########################################################################

$(ALL_OBJS) : rtw_proj.tmw $(MAKEFILE)


###########################################################################
## MISCELLANEOUS TARGETS
###########################################################################

info : 
	echo $(call FORMAT_FOR_ECHO,### PRODUCT = $(PRODUCT))
	echo $(call FORMAT_FOR_ECHO,### PRODUCT_TYPE = $(PRODUCT_TYPE))
	echo $(call FORMAT_FOR_ECHO,### BUILD_TYPE = $(BUILD_TYPE))
	echo $(call FORMAT_FOR_ECHO,### INCLUDES = $(INCLUDES))
	echo $(call FORMAT_FOR_ECHO,### DEFINES = $(DEFINES))
	echo $(call FORMAT_FOR_ECHO,### ALL_SRCS = $(ALL_SRCS))
	echo $(call FORMAT_FOR_ECHO,### ALL_OBJS = $(ALL_OBJS))
	echo $(call FORMAT_FOR_ECHO,### LIBS = $(LIBS))
	echo $(call FORMAT_FOR_ECHO,### MODELREF_LIBS = $(MODELREF_LIBS))
	echo $(call FORMAT_FOR_ECHO,### SYSTEM_LIBS = $(SYSTEM_LIBS))
	echo $(call FORMAT_FOR_ECHO,### TOOLCHAIN_LIBS = $(TOOLCHAIN_LIBS))
	echo $(call FORMAT_FOR_ECHO,### ASFLAGS = $(ASFLAGS))
	echo $(call FORMAT_FOR_ECHO,### CFLAGS = $(CFLAGS))
	echo $(call FORMAT_FOR_ECHO,### LDFLAGS = $(LDFLAGS))
	echo $(call FORMAT_FOR_ECHO,### SHAREDLIB_LDFLAGS = $(SHAREDLIB_LDFLAGS))
	echo $(call FORMAT_FOR_ECHO,### CPPFLAGS = $(CPPFLAGS))
	echo $(call FORMAT_FOR_ECHO,### CPP_LDFLAGS = $(CPP_LDFLAGS))
	echo $(call FORMAT_FOR_ECHO,### CPP_SHAREDLIB_LDFLAGS = $(CPP_SHAREDLIB_LDFLAGS))
	echo $(call FORMAT_FOR_ECHO,### ARFLAGS = $(ARFLAGS))
	echo $(call FORMAT_FOR_ECHO,### MEX_CFLAGS = $(MEX_CFLAGS))
	echo $(call FORMAT_FOR_ECHO,### MEX_CPPFLAGS = $(MEX_CPPFLAGS))
	echo $(call FORMAT_FOR_ECHO,### MEX_LDFLAGS = $(MEX_LDFLAGS))
	echo $(call FORMAT_FOR_ECHO,### MEX_CPPLDFLAGS = $(MEX_CPPLDFLAGS))
	echo $(call FORMAT_FOR_ECHO,### DOWNLOAD_FLAGS = $(DOWNLOAD_FLAGS))
	echo $(call FORMAT_FOR_ECHO,### EXECUTE_FLAGS = $(EXECUTE_FLAGS))
	echo $(call FORMAT_FOR_ECHO,### MAKE_FLAGS = $(MAKE_FLAGS))


clean : 
	$(ECHO) "### Deleting all derived files ..."
	$(RM) $(PRODUCT)
	$(RM) $(ALL_OBJS)
	$(RM) *.c.dep
	$(RM) *.cpp.dep
	$(ECHO) "### Deleted all derived files."


