# CMakeList.txt: проект CMake для paterns_issue; включите исходный код и определения,
# укажите здесь логику для конкретного проекта.
#

# Добавьте источник в исполняемый файл этого проекта.
add_executable (adapter "main.cpp"  "robot.h" "demo1.cpp" "demo2.cpp" "demo3.cpp"  "tester.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET adapter PROPERTY CXX_STANDARD 20)
endif()

# TODO: Добавьте тесты и целевые объекты, если это необходимо.
