cmake_minimum_required(VERSION 3.16)

project(MakeFormGenerator VERSION 0.1 LANGUAGES CXX)

# --- Qt автоген ---
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Qt ---
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets LinguistTools)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets LinguistTools)

# --- Переводы ---
set(TS_FILES MakeFormGenerator_ru_RU.ts)

# --- Источники ---
set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui

    # ==== наши новые файлы генератора ====
    FormGenerator.cpp
    FormGenerator.hpp
    TemplateProcessor.cpp
    TemplateProcessor.hpp
    FormTemplates.cpp
    FormTemplates.hpp
    # ======================================

    ${TS_FILES}
)

# --- Исполняемый файл ---
if (QT_VERSION_MAJOR GREATER_EQUAL 6)
    qt_add_executable(MakeFormGenerator
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )

    qt_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
else()
    if(ANDROID)
        add_library(MakeFormGenerator SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(MakeFormGenerator
            ${PROJECT_SOURCES}
        )
    endif()

    qt5_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
endif()

target_link_libraries(MakeFormGenerator PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# --- Свойства приложения (bundle/Win32) ---
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.MakeFormGenerator)
endif()

set_target_properties(MakeFormGenerator PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

# --- Установка (install-дерево) ---
include(GNUInstallDirs)
install(TARGETS MakeFormGenerator
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# --- Qt-деплой при cmake --install ---
if (QT_VERSION_MAJOR EQUAL 6)
    # Qt 6 сам сгенерирует скрипт, который внутри вызовет windeployqt
    qt_generate_deploy_app_script(
        TARGET MakeFormGenerator
        OUTPUT_SCRIPT mfg_deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
        # DEPLOY_TOOL_OPTIONS --no-compiler-runtime
    )
    install(SCRIPT ${mfg_deploy_script})

    # ВАЖНО: вызываем qt_finalize_executable ОДИН раз – здесь, в самом конце
    qt_finalize_executable(MakeFormGenerator)
endif()

# ----------------------------------------------------------------------
# Удобная цель для деплоя: deploy_<имя проекта>
# Пример: deploy_MakeFormGenerator
# ----------------------------------------------------------------------
if (WIN32 AND QT_VERSION_MAJOR EQUAL 6)
    # Куда складывать готовое приложение (по умолчанию ./deploy в корне проекта)
    set(APP_DEPLOY_PREFIX "${CMAKE_SOURCE_DIR}/deploy"
        CACHE PATH "Install / deploy prefix")

    # Создаём кастомную цель: deploy_MakeFormGenerator
    add_custom_target(deploy_${PROJECT_NAME}
        COMMAND "${CMAKE_COMMAND}" --install "${CMAKE_BINARY_DIR}"
                --prefix "${APP_DEPLOY_PREFIX}"
        COMMENT "Deploying ${PROJECT_NAME} to ${APP_DEPLOY_PREFIX}"
    )

    # Перед деплоем обязательно собрать exe
    add_dependencies(deploy_${PROJECT_NAME} ${PROJECT_NAME})
endif()
