cmake_minimum_required(VERSION 4.0)
project(ncrawler LANGUAGES C)


				

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Verbatim from https://cmake.org/cmake/help/latest/module/FindCurses.html
find_package(Curses)
if(Curses_FOUND AND NOT TARGET Curses::Curses)
  add_library(Curses::Curses INTERFACE IMPORTED)
  set_target_properties(
    Curses::Curses
    PROPERTIES
      INTERFACE_LINK_LIBRARIES "${CURSES_LIBRARIES}"
      INTERFACE_INCLUDE_DIRECTORIES "${CURSES_INCLUDE_DIRS}"
  )
endif()

add_executable(ncrawler

		src/main.c
		src/graphics.c
		src/logic.c
		src/gameboard.c
		
		src/minigames/arrow.c
		src/minigames/fight.c
		src/minigames/jump.c)

file(COPY
	"${CMAKE_SOURCE_DIR}/maps"
	"${CMAKE_SOURCE_DIR}/graphics"
	DESTINATION "${CMAKE_BINARY_DIR}")

target_include_directories(ncrawler PRIVATE
				        ${CMAKE_CURRENT_SOURCE_DIR}
					${CMAKE_CURRENT_SOURCE_DIR}/src
					${CMAKE_CURRENT_SOURCE_DIR}/src/minigames)

set(CMAKE_BUILD_TYPE Debug)
target_compile_options(ncrawler PRIVATE
				$<$<CONFIG:Debug>:-g>
				$<$<CONFIG:Debug>:-O0>)
				    
target_link_libraries(ncrawler PRIVATE Curses::Curses)
