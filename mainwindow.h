#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE


class FormGenerator;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
   explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private slots:
    /// \brief Обработчик нажатия на кнопку "Создать".
    void on_btnCreate_clicked();
private:
    Ui::MainWindow *ui;
    FormGenerator *m_generator;  ///< Объект, который создаёт каталоги и файлы.

    /// \brief Проверяет корректность введённых имён Name1/Name2/Name3.
    ///
    /// Проверяем:
    /// - не пустые;
    /// - длина не больше 15 символов (для Name3 немного строже);
    /// - только латиница, цифры и '_'.
    ///
    /// \return true, если всё ок; false, если есть ошибка (в этом случае покажет QMessageBox).
    bool validateInput(const QString &name1,
                       const QString &name2,
                       const QString &name3);

};
#endif // MAINWINDOW_H
