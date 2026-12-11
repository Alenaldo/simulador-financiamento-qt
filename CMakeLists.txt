cmake_minimum_required(VERSION 3.16)
project(simulador_financiamento LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# Funciona com Qt 6 ou Qt 5.15.
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Test)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Test)

# Regra de negócio e model, sem interface gráfica: é o que os testes exercitam.
add_library(financiamento_core
    src/core/financiamento.cpp
    src/core/tabela_model.cpp
)
target_include_directories(financiamento_core PUBLIC src/core)
target_link_libraries(financiamento_core PUBLIC Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Gui)
target_compile_options(financiamento_core PRIVATE -Wall -Wextra -Werror)

add_executable(simulador_financiamento
    src/app/main.cpp
    src/app/janela_principal.cpp
)
target_link_libraries(simulador_financiamento PRIVATE financiamento_core Qt${QT_VERSION_MAJOR}::Widgets)
target_compile_options(simulador_financiamento PRIVATE -Wall -Wextra -Werror)

enable_testing()
add_executable(tst_financiamento tests/tst_financiamento.cpp)
target_link_libraries(tst_financiamento PRIVATE financiamento_core Qt${QT_VERSION_MAJOR}::Test)
add_test(NAME tst_financiamento COMMAND tst_financiamento)
