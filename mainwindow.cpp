#include "mainwindow.h"
#include "ui_MainWindow.h"
#include <QRegularExpressionValidator>
#include "FormGenerator.hpp"

#include <QFileDialog>
#include <QMessageBox>
#include <QRegularExpression>

/// \brief Конструктор главного окна.
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_generator(new FormGenerator(this))
{
    ui->setupUi(this);


    ui->lineEditName1->setMaxLength(15);
    ui->lineEditName2->setMaxLength(15);
    ui->lineEditName3->setMaxLength(11);

    /// @brief Валидатор: только латинские буквы, цифры и '_'.
    auto re = QRegularExpression(QStringLiteral("^[A-Za-z0-9_]*$"));
    auto *validator = new QRegularExpressionValidator(re, this);
    ui->lineEditName1->setValidator(validator);
    ui->lineEditName2->setValidator(validator);
    ui->lineEditName3->setValidator(validator);


    // Сделаем поле с CMake только для чтения.
    ui->textEditCMake->setReadOnly(true);

    // Если не хочешь полагаться на авто-соединения по имени слота,
    // можно раскомментировать явный connect:
    // connect(ui->btnCreate, &QPushButton::clicked,
    //         this, &MainWindow::on_btnCreate_clicked);
}

/// \brief Деструктор.
MainWindow::~MainWindow()
{
    delete ui;
    // m_generator удалится автоматически, так как parent = this.
}

/// \brief Проверка введённых имён.
bool MainWindow::validateInput(const QString &name1,
                               const QString &name2,
                               const QString &name3)
{
    auto checkLengthAndChars = [this](const QString &value,
                                      const QString &caption,
                                      int maxLen) -> bool
    {
        if (value.isEmpty())
        {
            QMessageBox::warning(this, tr("Некорректное значение"),
                                 caption + tr(" не может быть пустым."));
            return false;
        }

        if (value.length() > maxLen)
        {
            QMessageBox::warning(this, tr("Некорректное значение"),
                                 caption
                                     + tr(" должен быть не длиннее %1 символов.").arg(maxLen));
            return false;
        }

        // Разрешаем только латинские буквы, цифры и подчёркивание.
        QRegularExpression re(QStringLiteral("^[A-Za-z0-9_]+$"));
        if (!re.match(value).hasMatch())
        {
            QMessageBox::warning(this, tr("Некорректное значение"),
                                 caption
                                     + tr(" может содержать только латинские буквы, цифры и подчёркивание."));
            return false;
        }

        return true;
    };

    // Name1 — имя каталога/класса, 16 байт включая '\0' => максимум 15 символов.
    if (!checkLengthAndChars(name1, tr("Имя каталога (Name1)"), 15))
        return false;

    // Name2 — имя формы, тоже максимум 15 символов.
    if (!checkLengthAndChars(name2, tr("Имя формы (Name2)"), 15))
        return false;

    // Name3 — префикс кнопок. Чтобы "Name3Btn1" влезало в 16-байтную строку,
    // оставляем 11 символов под Name3: 11 + 4 ("BtnX") = 15.
    if (!checkLengthAndChars(name3, tr("Имя кнопок (Name3)"), 11))
        return false;

    return true;
}

/// \brief Слот нажатия на кнопку "Создать".
void MainWindow::on_btnCreate_clicked()
{
    const QString name1 = ui->lineEditName1->text().trimmed();
    const QString name2 = ui->lineEditName2->text().trimmed();
    const QString name3 = ui->lineEditName3->text().trimmed();

    if (!validateInput(name1, name2, name3))
        return;

    // Выбор базового каталога, внутри которого создаём папку Name1Form.
    const QString baseDir = QFileDialog::getExistingDirectory(
        this,
        tr("Выберите каталог, куда создавать форму"),
        QString(),
        QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);

    if (baseDir.isEmpty())
        return; // пользователь отменил диалог

    QString error;
    if (!m_generator->generate(baseDir, name1, name2, name3, &error))
    {
        QMessageBox::critical(this, tr("Ошибка при создании файлов"), error);
        return;
    }

    // Сформировать и вывести блок для CMakeLists.txt
    const QString cmakeText = m_generator->makeCMakeSnippet(name1);
    ui->textEditCMake->setPlainText(cmakeText);

    statusBar()->showMessage(tr("Каталог и файлы успешно созданы."), 5000);
}
