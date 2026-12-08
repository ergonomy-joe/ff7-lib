# Microsoft Developer Studio Project File - Name="10_FF7SND" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 5.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=10_FF7SND - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "10_FF7SND.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "10_FF7SND.mak" CFG="10_FF7SND - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "10_FF7SND - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "10_FF7SND - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe

!IF  "$(CFG)" == "10_FF7SND - Win32 Release"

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

!ELSEIF  "$(CFG)" == "10_FF7SND - Win32 Debug"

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

# Name "10_FF7SND - Win32 Release"
# Name "10_FF7SND - Win32 Debug"
# Begin Group "740d80~74ba80"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\C_00740D80.cpp
# End Source File
# Begin Source File

SOURCE=.\midi1.cpp

!IF  "$(CFG)" == "NEWFF7 - Win32 Release"

!ELSEIF  "$(CFG)" == "NEWFF7 - Win32 Debug"

# ADD CPP /Ob1

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\sound.cpp
# End Source File
# Begin Source File

SOURCE=.\C_00749940.cpp
# End Source File
# Begin Source File

SOURCE=.\C_00749C50.cpp
# End Source File
# Begin Source File

SOURCE=.\C_00749EE0.cpp
# End Source File
# Begin Source File

SOURCE=.\C_0074A0D0.cpp
# End Source File
# Begin Source File

SOURCE=.\dx_snd.cpp
# End Source File
# Begin Source File

SOURCE=.\acm.cpp
# End Source File
# Begin Source File

SOURCE=.\C_0074AB90.cpp
# End Source File
# Begin Source File

SOURCE=.\sfutils.cpp
# End Source File
# Begin Source File

SOURCE=.\C_0074B8C0.cpp
# End Source File
# End Group
# End Target
# End Project
