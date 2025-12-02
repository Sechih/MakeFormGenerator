#include "TemplateProcessor.hpp"

/// \brief Простая последовательная замена Name1 / Name2 / Name3.
QString TemplateProcessor::apply(const QString &tmpl,
                                 const QString &name1,
                                 const QString &name2,
                                 const QString &name3)
{
    QString result = tmpl;

    result.replace(QStringLiteral("Name1"), name1);
    result.replace(QStringLiteral("Name2"), name2);
    result.replace(QStringLiteral("Name3"), name3);

    return result;
}
