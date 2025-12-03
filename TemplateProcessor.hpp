#pragma once

#include <QString>

/// \brief Утилита для подстановки имён Name1 / Name2 / Name3 в текст шаблонов.
class TemplateProcessor
{
public:
    /// \brief Выполнить замену всех вхождений Name1, Name2, Name3.
    ///
    /// \param tmpl   Исходный текст шаблона.
    /// \param name1  Значение для подстановки вместо Name1.
    /// \param name2  Значение для подстановки вместо Name2.
    /// \param name3  Значение для подстановки вместо Name3.
    /// \return Новый текст с выполненной подстановкой.
    /// /// Дополнительно:
    ///   - "name1" заменяется на Name1 с маленькой первой буквой.
    static QString apply(const QString &tmpl,
                         const QString &name1,
                         const QString &name2,
                         const QString &name3);
};
