###################################################################
#################### MAIN TARGET CONFIGURATION ####################
###################################################################

set(movalyzer_SRCS
  main.cpp
  cmainwindow.cpp
  cmotion.cpp
  cframe.cpp
  canalysisabs.cpp
  cgapanalysis.cpp
  cspeedanalysis.cpp
  cstepanalysis.cpp
  cmarkerselectdialog.cpp
  cspeedanalysisconfig.cpp
  cstepanalysisconfig.cpp
  cvideoprocessor.cpp
)

set(movalyzer_MOC_HDRS
  cmainwindow.h
  cmarkerselectdialog.h
  cspeedanalysisconfig.h
  cstepanalysisconfig.h
  cvideoprocessor.h
)

set(movalyzer_UI_FILES
  cmainwindow.ui
  cmarkerselectdialog.ui
  cspeedanalysisconfig.ui
)

set(movalyzer_RES_FILES
  ../res/resources.qrc
)

qt5_wrap_ui(movalyzer_UI_SRCS ${movalyzer_UI_FILES})
qt5_wrap_cpp(movalyzer_MOC_SRCS ${movalyzer_MOC_HDRS})
qt5_add_resources(movalyzer_RES_SRCS ${movalyzer_RES_FILES})

# Tell CMake to create the main executable
add_executable(${CMAKE_PROJECT_NAME}
	${movalyzer_SRCS}
	${movalyzer_MOC_SRCS}
	${movalyzer_UI_SRCS}
	${movalyzer_RES_SRCS}
)

# Include library paths to the main executable
target_include_directories(${CMAKE_PROJECT_NAME} PUBLIC
	${QWT_INCLUDE_DIR}
	${OpenCV_INCLUDE_DIRS}
)

# Link necessary libraries to the main executable
target_link_libraries(${CMAKE_PROJECT_NAME}
	Qt5::Widgets
	${QWT_LIBRARY}
	${OpenCV_LIBS}
)

###################################################################
#################### TEST LIBRARY CONFIGURATION ###################
###################################################################

add_library(${CMAKE_PROJECT_NAME}_lib STATIC
	${movalyzer_SRCS}
	${movalyzer_MOC_SRCS}
	${movalyzer_UI_SRCS}
	${movalyzer_RES_SRCS}
)

target_include_directories(${CMAKE_PROJECT_NAME}_lib PUBLIC
	${Qt5Widgets_INCLUDE_DIRS}
	${QWT_INCLUDE_DIR}
	${OpenCV_INCLUDE_DIRS}
)

# Install the executable
#install(TARGETS movalyzer DESTINATION bin)
