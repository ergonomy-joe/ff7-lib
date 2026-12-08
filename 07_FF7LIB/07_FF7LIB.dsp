# Microsoft Developer Studio Project File - Name="07_FF7LIB" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 5.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=07_FF7LIB - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "07_FF7LIB.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "07_FF7LIB.mak" CFG="07_FF7LIB - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "07_FF7LIB - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "07_FF7LIB - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe

!IF  "$(CFG)" == "07_FF7LIB - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /FD /c
# ADD CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /FD /c
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo

!ELSEIF  "$(CFG)" == "07_FF7LIB - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /MT /W3 /GX /Zi /Oi /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /YX /FD /c
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo

!ENDIF 

# Begin Target

# Name "07_FF7LIB - Win32 Release"
# Name "07_FF7LIB - Win32 Debug"
# Begin Group "65fac0~6bf4e0"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\mem.cpp
# End Source File
# Begin Source File

SOURCE=.\C_00660370.cpp
# End Source File
# Begin Source File

SOURCE=.\g_drv.cpp
# End Source File
# Begin Source File

SOURCE=.\psx.cpp
# End Source File
# Begin Source File

SOURCE=.\dx_dbg.cpp
# End Source File
# Begin Source File

SOURCE=.\dx_3d2d.cpp
# End Source File
# Begin Source File

SOURCE=.\C_00666AB0.cpp
# End Source File
# Begin Source File

SOURCE=.\psxgraph.cpp
# End Source File
# Begin Source File

SOURCE=.\C_0066C3D0.cpp
# End Source File
# Begin Source File

SOURCE=.\C_0066C4F0.cpp
# End Source File
# Begin Source File

SOURCE=.\dx_spr.cpp
# End Source File
# Begin Source File

SOURCE=.\dx_sfx.cpp
# End Source File
# Begin Source File

SOURCE=.\rsd.cpp
# End Source File
# Begin Source File

SOURCE=.\is_lib.cpp

!IF  "$(CFG)" == "NEWFF7 - Win32 Release"

!ELSEIF  "$(CFG)" == "NEWFF7 - Win32 Debug"

# ADD CPP /Ob1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\directx.cpp
# End Source File
# Begin Source File

SOURCE=.\dx_mat.cpp
# End Source File
# Begin Source File

SOURCE=.\WinMain.cpp
# End Source File
# Begin Source File

SOURCE=.\C_0067DED0.cpp
# End Source File
# Begin Source File

SOURCE=.\C_0067F5F0.cpp
# End Source File
# Begin Source File

SOURCE=.\sw.cpp
# End Source File
# Begin Source File

SOURCE=.\file.cpp
# End Source File
# Begin Source File

SOURCE=.\C_00682D80.cpp
# End Source File
# Begin Source File

SOURCE=.\anm.cpp
# End Source File
# Begin Source File

SOURCE=.\dx_stat.cpp
# End Source File
# Begin Source File

SOURCE=.\dx_graph.cpp
# End Source File
# Begin Source File

SOURCE=.\thread.cpp
# End Source File
# Begin Source File

SOURCE=.\render.cpp
# End Source File
# Begin Source File

SOURCE=.\dx_rendi.cpp
# End Source File
# Begin Source File

SOURCE=.\C_0068CF70.cpp
# End Source File
# Begin Source File

SOURCE=.\C_0068D6F0.cpp
# End Source File
# Begin Source File

SOURCE=.\instance.cpp
# End Source File
# Begin Source File

SOURCE=.\direct.cpp
# End Source File
# Begin Source File

SOURCE=.\plytopd.cpp
# End Source File
# Begin Source File

SOURCE=.\tim.cpp
# End Source File
# Begin Source File

SOURCE=.\polygon.cpp
# End Source File
# Begin Source File

SOURCE=.\list.cpp
# End Source File
# Begin Source File

SOURCE=.\C_0069B660.cpp
# End Source File
# Begin Source File

SOURCE=.\C_0069BC10.cpp
# End Source File
# Begin Source File

SOURCE=.\light.cpp
# End Source File
# Begin Source File

SOURCE=.\trans.cpp
# End Source File
# Begin Source File

SOURCE=.\TexCache.cpp

!IF  "$(CFG)" == "NEWFF7 - Win32 Release"

!ELSEIF  "$(CFG)" == "NEWFF7 - Win32 Debug"

# ADD CPP /Ob1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\dx_rend.cpp
# End Source File
# Begin Source File

SOURCE=.\stack.cpp
# End Source File
# Begin Source File

SOURCE=.\shp.cpp
# End Source File
# Begin Source File

SOURCE=.\dx_rend5.cpp
# End Source File
# Begin Source File

SOURCE=.\sort.cpp
# End Source File
# Begin Source File

SOURCE=.\heap.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006A5A70.cpp
# End Source File
# Begin Source File

SOURCE=.\dx_pal.cpp
# End Source File
# Begin Source File

SOURCE=.\driver.cpp
# End Source File
# Begin Source File

SOURCE=.\dx_rendx.cpp
# End Source File
# Begin Source File

SOURCE=.\gl_code.cpp
# End Source File
# Begin Source File

SOURCE=.\registry.cpp
# End Source File
# Begin Source File

SOURCE=.\dx_view.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006A9B60.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006A9DF0.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006AA080.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006AA340.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006AAAE0.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006AB1D0.cpp
# End Source File
# Begin Source File

SOURCE=.\z.cpp
# End Source File
# Begin Source File

SOURCE=.\sw_vert.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006AC860.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006AD110.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006AF160.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006B1D60.cpp
# End Source File
# Begin Source File

SOURCE=.\dx_mesh.cpp
# End Source File
# Begin Source File

SOURCE=.\token.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006B3CA0.cpp
# End Source File
# Begin Source File

SOURCE=.\gl.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006B6180.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006B6A10.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006B76F0.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006B77F0.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006B9200.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006BBBD0.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006BBDC0.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006BC180.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006BC2E0.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006BC350.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006BE300.cpp
# End Source File
# Begin Source File

SOURCE=.\C_006BF220.cpp
# End Source File
# End Group
# End Target
# End Project
