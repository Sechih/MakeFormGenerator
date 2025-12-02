# Шаблон deploy для Qt‑проектов (CMake + Qt Creator)

## 1. Универсальный шаблон для CMake (install + deploy + цель `deploy_<проект>`)

**Куда вставлять:**

- в конец `CMakeLists.txt`;
- после `add_executable/qt_add_executable` и `target_link_libraries`;
- убрать старый `qt_finalize_executable(<имя>)`, который Qt Creator добавляет в конце (иначе будет два вызова).

```cmake
# ===================================================================
#  УНИВЕРСАЛЬНЫЙ БЛОК: install + deploy для Qt‑приложения
#
#  Предполагается:
#    - цель приложения называется ${PROJECT_NAME}
#    - Qt 6 (для Qt 5 блок с qt_generate_deploy_app_script просто не сработает)
#    - qt_finalize_executable(${PROJECT_NAME}) больше НИГДЕ в CMakeLists.txt нет
# ===================================================================

include(GNUInstallDirs)

# --- Куда ставим exe и библиотеки при `cmake --install` ---
install(TARGETS ${PROJECT_NAME}
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

# --- Qt 6: генерация скрипта деплоя (внутри вызовет windeployqt/macdeployqt и т.п.) ---
if (QT_VERSION_MAJOR EQUAL 6)
    qt_generate_deploy_app_script(
        TARGET ${PROJECT_NAME}
        OUTPUT_SCRIPT qt_deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
    )
    install(SCRIPT ${qt_deploy_script})

    # ВАЖНО: финализируем исполняемый файл ТОЛЬКО здесь
    qt_finalize_executable(${PROJECT_NAME})
endif()

# --- Удобная цель deploy_<имя_проекта> для Windows ---
if (WIN32 AND QT_VERSION_MAJOR EQUAL 6)
    # Куда класть готовый деплой (по умолчанию: <корень_проекта>/deploy)
    set(APP_DEPLOY_PREFIX "${CMAKE_SOURCE_DIR}/deploy"
        CACHE PATH "Install / deploy prefix")

    # Цель deploy_<проект>, которую будем вызывать из Qt Creator / консоли
    add_custom_target(deploy_${PROJECT_NAME}
        COMMAND "${CMAKE_COMMAND}" --install "${CMAKE_BINARY_DIR}"
                --config $<CONFIG>
                --prefix "${APP_DEPLOY_PREFIX}"
        COMMENT "Deploying ${PROJECT_NAME} to ${APP_DEPLOY_PREFIX}"
    )

    # Перед деплоем обязательно собрать само приложение
    add_dependencies(deploy_${PROJECT_NAME} ${PROJECT_NAME})
endif()
```

После этого у тебя всегда есть цель `deploy_<имя проекта>`, например:  
проект `MakeFormGenerator` → цель `deploy_MakeFormGenerator`.

### Вызов из консоли

```bash
cmake --build <build_dir> --target deploy_MakeFormGenerator --config Release
```

Для MinGW `--config` можно не писать, но мешать не будет.

---

## 2. Настройка Qt Creator: Build Settings → Build Steps → Add Build Step → Custom Process Step

Делаем универсально, чтобы не править при смене имени проекта.

### Поля шага Custom Process Step

- **Command**

  ```text
  cmake
  ```

- **Arguments**

  ```text
  --build . --target deploy_%{CurrentProject:Name} --config %{CurrentBuild:Name}
  ```

- **Working directory**

  ```text
  %{buildDir}
  ```

### Пояснение

- `%{CurrentProject:Name}` → имя текущего проекта → даёт цель `deploy_<ИмяПроекта>`;
- `%{CurrentBuild:Name}` → текущая конфигурация (`Debug` / `Release` и т.п.);
- для MinGW `--config` игнорируется, для Visual Studio / мульти‑конфигурации он обязателен.

Итог: Qt Creator при этом шаге делает примерно:

```bash
cd %{buildDir}
cmake --build . --target deploy_<имя_проекта> --config <Debug/Release>
```

а внутри цель `deploy_<проект>` уже выполняет:

```bash
cmake --install <buildDir> --config <Debug/Release> --prefix <корень>/deploy
```

---

## 3. Как пользоваться (чек‑лист)

1. Создать новый Qt‑проект (Widgets / Quick — не важно).
2. Убедиться, что исполняемая цель называется `${PROJECT_NAME}` (как обычно делает Qt Creator).
3. Вставить в `CMakeLists.txt` блок из раздела **1**  
   и удалить старый `qt_finalize_executable(...)`, если он был.
4. В Qt Creator один раз настроить **Custom Process Step** как в разделе **2**.
5. Когда нужен деплой:
   - включить галочку у Custom Process Step;
   - собрать `Release` (или нужный конфиг);
   - забрать готовый деплой из папки `deploy` в корне проекта.
