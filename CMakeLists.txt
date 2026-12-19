# Minimi vaadittu CMaken versio
cmake_minimum_required(VERSION 3.18)

# Projektin nimi
project(JohdantoPelimoottoriohjelmointiin)

# Enabloi C++ 20 tuki
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# Lisää freetype kirjasto solutioniin
add_subdirectory("ext/freetype-2.13.2")



# Lisää SFML solutioniin
# Käännä SFML staattisena kirjastona
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
# Disabloi SFML:n Audio
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
# Tämä lisää SFML kirjaston ext kansiosta
add_subdirectory("ext/SFML-2.6.0")

# Include SFML and Freetype directories if needed
include_directories(${SFML_INCLUDE_DIR})
include_directories(${FREETYPE_INCLUDE_DIRS})


# Nämä kaksi seuraavaa riviä määrittää 2 muuttujaa Cmakelle: ENGINE_INC_FILES ja ENGINE_SRC_FILES
# ENGINE_INC_FILES muuttujaan haetaan kaikki .h tiedostot include/engine-kansiosta ja
# ENGINE_SRC_FILES muuttujaan haetaan kaikki .cpp tiedostot src/engine.
file(GLOB_RECURSE ENGINE_INC_FILES "include/engine/*.h")
file(GLOB_RECURSE ENGINE_SRC_FILES "src/engine/*.cpp")

# Määritä "Additional include directory", jotta voidaan incluudata enginen headereitä tyyliin <engine/application.h>
include_directories("include")


# Lataa LDtkLoader manuaalisesti
include(FetchContent)

FetchContent_Declare(
  LDtkLoader
  GIT_REPOSITORY https://github.com/Madour/LDtkLoader.git
  GIT_TAG        master # Or specify a tag like v1.5.3
)

FetchContent_MakeAvailable(LDtkLoader)



#add_subdirectory("ext/LDtkLoader")

add_executable(peliprojekti src/peliprojekti.cpp ${ENGINE_INC_FILES} ${ENGINE_SRC_FILES})

target_link_libraries(peliprojekti PRIVATE sfml-graphics freetype LDtkLoader::LDtkLoader)

target_include_directories(peliprojekti PRIVATE ${LDtkLoader_INCLUDE_DIRS})



# Tämä kopioi sfml_window projektia kännettessä kaikki assetit
# "assets"-kansiosta build -kansioon automaattisesti.
add_custom_command(TARGET peliprojekti POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_directory
	"${CMAKE_CURRENT_SOURCE_DIR}/assets"
	"${PROJECT_BINARY_DIR}/assets"
	COMMENT "Copying asset files to binary directory")