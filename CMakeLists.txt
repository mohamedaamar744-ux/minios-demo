cmake_minimum_required(VERSION 3.16)
project(MiniOS LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Your original simulation code, shared by both programs
add_library(minios_core STATIC
    src/core/OperatingSystem.cpp src/core/Process.cpp src/core/ReadyQueue.cpp src/core/Scheduler.cpp
    src/core/PriorityScheduler.cpp src/core/AgingPriorityScheduler.cpp src/core/GanttEntry.cpp src/core/TimeSlice.cpp)
# Do NOT add this folder to the include path: Windows file names ignore case, so
# the system header <process.h> would then resolve to our Process.h.

# Original console application
add_executable(MiniOS src/main.cpp)
target_link_libraries(MiniOS PRIVATE minios_core)

# GUI application (Qt 6 or Qt 5)
find_package(QT NAMES Qt6 Qt5 QUIET COMPONENTS Widgets)
if(QT_FOUND)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
    set(CMAKE_AUTOMOC ON)
    if(QT_VERSION_MAJOR EQUAL 6)
        qt_add_executable(MiniOSGui)
    else()
        add_executable(MiniOSGui)
    endif()
    target_sources(MiniOSGui PRIVATE
        src/gui/main_gui.cpp src/gui/MainWindow.cpp src/gui/SimulationController.cpp src/gui/Widgets.cpp
        src/gui/Desktop.cpp src/gui/MonitorPages.cpp src/gui/ProcessPage.cpp src/gui/SchedulerPage.cpp
        src/gui/RunPages.cpp src/gui/ComparisonPage.cpp src/gui/SystemPage.cpp
        src/gui/MainWindow.h src/gui/SimulationController.h src/gui/Desktop.h src/gui/Pages.h)
    target_link_libraries(MiniOSGui PRIVATE minios_core Qt${QT_VERSION_MAJOR}::Widgets)
    set_target_properties(MiniOSGui PROPERTIES WIN32_EXECUTABLE ON)
    # Web build: lets dialog exec() calls work in the browser
    if(EMSCRIPTEN)
        target_link_options(MiniOSGui PRIVATE -sASYNCIFY -Os)
    endif()
else()
    message(WARNING "Qt was not found: only the console application will be built.")
endif()
