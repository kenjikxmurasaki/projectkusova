#ifndef WINDOW2EDITPRODUCTS_H
#define WINDOW2EDITPRODUCTS_H

#include <QDialog>
#include <QMap>
#include <QMouseEvent>

struct Product;

namespace Ui {
class window2editproducts;
}

class window2editproducts : public QDialog
{
    Q_OBJECT

public:
    explicit window2editproducts(Product &product, const QStringList &catalogs,QWidget *parent = nullptr);
    ~window2editproducts();

private slots:
    void on_btnSave_clicked();
    void on_btnCancel_clicked();

    void on_windoweditorexitbtn_clicked();

    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    Ui::window2editproducts *ui;
    Product &product;
    bool dragging = false;
    QPoint dragPos;
};

#endif // WINDOW2EDITPRODUCTS_H
