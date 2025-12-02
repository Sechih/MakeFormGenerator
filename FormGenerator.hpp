#pragma once

#include <QObject>
#include <QString>

/// \brief Класс, который создаёт каталог Name1Form и три файла меню.
class FormGenerator : public QObject
{
    Q_OBJECT
public:
    /// \brief Конструктор.
    explicit FormGenerator(QObject *parent = nullptr);

    /// \brief Создать каталог и три файла по заданным именам.
    ///
    /// Структура:
    ///   <baseDir>/
    ///       Name1Form/
    ///           Name1Form_ui.hpp
    ///           Name1FormMenu.cpp
    ///           Name1FormMenu.hpp
    ///
    /// Внутри файлов все вхождения Name1/Name2/Name3 будут заменены.
    ///
    /// \param baseDir  Каталог, внутри которого создаётся папка Name1Form.
    /// \param name1    Имя каталога и класса (Name1).
    /// \param name2    Имя формы (Name2).
    /// \param name3    Имя кнопок (Name3).
    /// \param error    При ошибке сюда вернётся текст ошибки.
    /// \return true, если всё прошло успешно.
    bool generate(const QString &baseDir,
                  const QString &name1,
                  const QString &name2,
                  const QString &name3,
                  QString *error = nullptr) const;

    /// \brief Сформировать текст блока CMakeLists.txt для данной формы.
    ///
    /// \param name1 Имя каталога (Name1).
    /// \return Готовый текст, где Name1 заменён.
    QString makeCMakeSnippet(const QString &name1) const;
};
