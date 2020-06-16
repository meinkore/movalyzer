cmake_minimum_required(VERSION 3.0)
project(movalyzer)

# Set CMAKE_MODULE_PATH variable to the project cmake folder.
set(CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/cmake ${CMAKE_MODULE_PATH})
# Find includes in corresponding build directories.
set(CMAKE_INCLUDE_CURRENT_DIR ON)
# Instruct CMake to run moc automatically when needed.
#set(CMAKE_AUTOMOC ON)
# Instruct CMake to create code from Qt designer ui files.
#set(CMAKE_AUTOUIC ON)

# Find the QtWidgets library
find_package(Qt5Widgets CONFIG REQUIRED)
find_package(Qwt REQUIRED)
find_package(OpenCV 4 REQUIRED)

set(movalyzer_SRCS
  src/main.cpp
  src/cmainwindow.cpp
  src/cmotion.cpp
  src/cframe.cpp
  src/canalysisabs.cpp
  src/cgapanalysis.cpp
  src/cspeedanalysis.cpp
  src/cstepanalysis.cpp
  src/cmarkerselectdialog.cpp
  src/cspeedanalysisconfig.cpp
  src/cstepanalysisconfig.cpp
  src/cvideoprocessor.cpp
)

set(movalyzer_MOC_HDRS
  src/cmainwindow.h
  src/cmarkerselectdialog.h
  src/cspeedanalysisconfig.h
  src/cstepanalysisconfig.h
  src/cvideoprocessor.h
)

set(movalyzer_UI_FILES
  src/cmainwindow.ui
  src/cmarkerselectdialog.ui
  src/cspeedanalysisconfig.ui
)

set(movalyzer_RES_FILES
  res/resources.qrc
)

qt5_wrap_ui(movalyzer_UI_SRCS ${movalyzer_UI_FILES})
qt5_wrap_cpp(movalyzer_MOC_SRCS ${movalyzer_MOC_HDRS})
qt5_add_resources(movalyzer_RES_SRCS ${movalyzer_RES_FILES})

# Tell CMake to create the executable
add_executable(movalyzer ${movalyzer_SRCS} ${movalyzer_MOC_SRCS} ${movalyzer_UI_SRCS} ${movalyzer_RES_SRCS})

# Include library files to the project
target_include_directories(movalyzer PUBLIC
	${PROJECT_SOURCE_DIR}/include
	${QWT_INCLUDE_DIR}
	${OpenCV_INCLUDE_DIRS}
)

# Use the Widgets module from Qt5
target_link_libraries(movalyzer Qt5::Widgets
	${QWT_LIBRARY}
	${OpenCV_LIBS}
)

# Install the executable
#install(TARGETS movalyzer DESTINATION bin)
