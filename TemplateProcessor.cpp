#include "TemplateProcessor.hpp"

/// \brief Простая последовательная замена Name1 / Name2 / Name3 + name1.
QString TemplateProcessor::apply(const QString &tmpl,
                                 const QString &name1,
                                 const QString &name2,
                                 const QString &name3)
{
    QString result = tmpl;

    // Вариант Name1 с маленькой первой буквой для имён экземпляров.
    QString lowerName1 = name1;
    if (!lowerName1.isEmpty())
        lowerName1[0] = lowerName1[0].toLower();

    // Порядок важен только в том смысле, что сначала меняем Name1, потом name1.
    // Тогда строка "Name1Form_Menu name1Form_Menu" станет, например:
    // "SettingsForm_Menu name1Form_Menu" → "SettingsForm_Menu settingsForm_Menu".
    result.replace(QStringLiteral("Name1"), name1);
    result.replace(QStringLiteral("name1"), lowerName1);

    result.replace(QStringLiteral("Name2"), name2);
    result.replace(QStringLiteral("Name3"), name3);

    return result;
}
