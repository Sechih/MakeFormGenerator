#include "FormGenerator.hpp"

#include "TemplateProcessor.hpp"
#include "FormTemplates.hpp"

#include <QDir>
#include <QFile>

/// \brief Конструктор генератора.
FormGenerator::FormGenerator(QObject *parent)
    : QObject(parent)
{
}

/// \brief Фактическое создание каталога и файлов.
bool FormGenerator::generate(const QString &baseDir,
                             const QString &name1,
                             const QString &name2,
                             const QString &name3,
                             QString *error) const
{
    // Каталог вида <baseDir>/Name1Form
    const QString dirName = QDir(baseDir).filePath(name1 + QStringLiteral("Form"));
    QDir dir;

    if (!dir.mkpath(dirName))
    {
        if (error)
            *error = tr("Не удалось создать каталог: %1").arg(dirName);
        return false;
    }

    // Подготовим тексты файлов (важно использовать fromLatin1,
    // чтобы байты вида \xCF не интерпретировались как UTF-8).
    const QString uiText = TemplateProcessor::apply(
                QString::fromLatin1(FormTemplates::Name1Form_ui_hpp),
                name1, name2, name3);
    const QString cppText = TemplateProcessor::apply(
                QString::fromLatin1(FormTemplates::Name1FormMenu_cpp),
                name1, name2, name3);
    const QString hppText = TemplateProcessor::apply(
                QString::fromLatin1(FormTemplates::Name1FormMenu_hpp),
                name1, name2, name3);

    // Вспомогательная лямбда для записи файла.
    auto writeFile = [&](const QString &relativeName, const QString &content) -> bool
    {
        const QString fullPath = QDir(dirName).filePath(relativeName);
        QFile file(fullPath);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
        {
            if (error)
                *error = tr("Не удалось открыть файл для записи: %1").arg(fullPath);
            return false;
        }

        const QByteArray bytes = content.toLatin1();
        if (file.write(bytes) != bytes.size())
        {
            if (error)
                *error = tr("Не удалось полностью записать файл: %1").arg(fullPath);
            return false;
        }

        return true;
    };

    // Имена файлов строго такие, как ты описал:
    if (!writeFile(name1 + QStringLiteral("Form_ui.hpp"), uiText))
        return false;

    if (!writeFile(name1 + QStringLiteral("FormMenu.cpp"), cppText))
        return false;

    if (!writeFile(name1 + QStringLiteral("FormMenu.hpp"), hppText))
        return false;

    return true;
}

/// \brief Построить блок для CMakeLists.txt.
QString FormGenerator::makeCMakeSnippet(const QString &name1) const
{
    QString cmake = QString::fromLatin1(FormTemplates::CMakeSnippet);
    cmake.replace(QStringLiteral("Name1"), name1);
    return cmake;
}
