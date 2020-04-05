cmake_minimum_required(VERSION 3.0)
project(movalyzer)

# Find includes in corresponding build directories
set(CMAKE_INCLUDE_CURRENT_DIR ON)
# Instruct CMake to run moc automatically when needed.
#set(CMAKE_AUTOMOC ON)
# Instruct CMake to create code from Qt designer ui files
#set(CMAKE_AUTOUIC ON)

# Find the QtWidgets library
find_package(Qt5Widgets CONFIG REQUIRED)
find_package(QwtQt5 REQUIRED)

find_package(Threads)

set(movalyzer_SRCS
  src/main.cpp
  src/cmainwindow.cpp
  src/cmotion.cpp
  src/cframe.cpp
  src/canalysisabs.cpp
  src/cgapanalysis.cpp
  src/cmarkerselectdialog.cpp
)

set(movalyzer_MOC_HDRS
  src/cmainwindow.h
  src/cmarkerselectdialog.h
)

set(movalyzer_UI_FILES
  src/cmainwindow.ui
  src/cmarkerselectdialog.ui
)

#set(movalyzer_RES_FILES
#)

qt5_wrap_ui(movalyzer_UI_SRCS ${movalyzer_UI_FILES})
qt5_wrap_cpp(movalyzer_MOC_SRCS ${movalyzer_MOC_HDRS})
#qt5_add_resources(movalyzer_RES_SRCS ${movalyzer_RES_FILES})

# Tell CMake to create the executable
add_executable(movalyzer ${movalyzer_SRCS} ${movalyzer_MOC_SRCS} ${movalyzer_UI_SRCS})

# Include library files to the project
target_include_directories(movalyzer PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/include
	${QWT_INCLUDE_DIR}
)

# Use the Widgets module from Qt5
target_link_libraries(movalyzer Qt5::Widgets
	${CMAKE_THREAD_LIBS_INIT}
	${QWT_DBG_LIBRARY}
)

# Install the executable
#install(TARGETS movalyzer DESTINATION bin)
