#include "window2editproducts.h"
#include "ui_window2editproducts.h"
#include "window1fnc.h"

#include <QGraphicsDropShadowEffect>
#include <QMouseEvent>
#include <QApplication>

window2editproducts::window2editproducts(
    Product &p,
    const QStringList &catalogs,
    QWidget *parent
    )
    : QDialog(parent)
    , ui(new Ui::window2editproducts)
    , product(p)
{
    ui->setupUi(this);

    setFixedSize(width(), height());
    setWindowFlags(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);

    int x = 500;
    int y = 200;

    int w = 600;
    int h = 400;

    setGeometry(x, y, w, h);

    //mainwindow
    ui->bgWidget->setStyleSheet(
        "QWidget {"
        " background-color: #1E1E1E;"
        " border-radius: 16px;"
        "}"
    );

    //лейбли
    ui->catalogs->setStyleSheet(
        "QLabel {"
        " border-radius: 0px;"
        " background: transparent;"
        " border: none;"
        "}"
    );
    ui->name->setStyleSheet(
        "QLabel {"
        " border-radius: 0px;"
        " background: transparent;"
        " border: none;"
        "}"
    );
    ui->price->setStyleSheet(
        "QLabel {"
        " border-radius: 0px;"
        " background: transparent;"
        " border: none;"
        "}"
        );
    ui->stock->setStyleSheet(
        "QLabel {"
        " border-radius: 0px;"
        " background: transparent;"
        " border: none;"
        "}"
        );
    ui->kal->setStyleSheet(
        "QLabel {"
        " border-radius: 0px;"
        " background: transparent;"
        " border: none;"
        "}"
        );
    ui->label->setStyleSheet(
        "QLabel {"
        " border-radius: 0px;"
        " background: transparent;"
        " border: none;"
        "}"
        );
    // лейбли
    // widgets
    ui->cbCatalog->setStyleSheet(
        "QComboBox {"
        " border-radius: 0px;"
        "}"
        );
    ui->editName->setStyleSheet(
        "QLineEdit {"
        " border-radius: 0px;"
        "}"
        );
    ui->spinPrice->setStyleSheet(
        "QSpinBox {"
        "border-radius: 0px;"
        "padding-right: 24px;"
        "}"

        "QSpinBox::up-button {"
        "subcontrol-origin: border;"
        "subcontrol-position: top right;"
        "width: 24px;"
        "}"

       "QSpinBox::down-button {"
        "subcontrol-origin: border;"
        "subcontrol-position: bottom right;"
        "width: 24px;"
        "}"
    ")"
    );
    ui->spinStock->setStyleSheet(
        "QSpinBox {"
        "border-radius: 0px;"
        "padding-right: 24px;"
        "}"

        "QSpinBox::up-button {"
        "subcontrol-origin: border;"
        "subcontrol-position: top right;"
        "width: 24px;"
        "}"

        "QSpinBox::down-button {"
        "subcontrol-origin: border;"
        "subcontrol-position: bottom right;"
        "width: 24px;"
        "}"
        );
    ui->spinCalories->setStyleSheet(
        "QSpinBox {"
        "border-radius: 0px;"
        "padding-right: 24px;"
        "}"

        "QSpinBox::up-button {"
        "subcontrol-origin: border;"
        "subcontrol-position: top right;"
        "width: 24px;"
        "}"

        "QSpinBox::down-button {"
        "subcontrol-origin: border;"
        "subcontrol-position: bottom right;"
        "width: 24px;"
        "}"
        );


    auto *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(30);
    shadow->setOffset(0, 0);
    shadow->setColor(QColor(0, 0, 0, 160));
    ui->bgWidget->setGraphicsEffect(shadow);

    ui->windoweditorexitbtn->setFixedSize(32, 32);
    ui->windoweditorexitbtn->setText("✕");
    ui->windoweditorexitbtn->setCursor(Qt::PointingHandCursor);

    connect(ui->windoweditorexitbtn, &QPushButton::clicked, this, &QDialog::close);

    ui->spinStock->setRange(0, 1000);
    ui->spinPrice->setRange(0, 10000);
    ui->spinCalories->setRange(0, 5000);

    ui->editName->setText(p.name);
    ui->spinPrice->setValue(p.price);
    ui->spinStock->setValue(p.stock);
    ui->spinCalories->setValue(p.calories);

    ui->cbCatalog->addItems(catalogs);
    ui->cbCatalog->setCurrentText(p.catalog);


}

window2editproducts::~window2editproducts()
{
}

void window2editproducts::on_btnSave_clicked()
{
    QString newName = ui->editName->text().trimmed();
    QString oldName = product.name;

    if (newName.isEmpty())
        return;

    product.price    = ui->spinPrice->value();
    product.stock    = ui->spinStock->value();
    product.calories = ui->spinCalories->value();
    product.catalog  = ui->cbCatalog->currentText();

    if (newName != oldName) {
        product.name = newName;
    }

    accept();
}


void window2editproducts::on_btnCancel_clicked()
{
    reject();
}

void window2editproducts::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        QWidget *child = childAt(event->pos());

        if (child && (qobject_cast<QPushButton*>(child)
                      || qobject_cast<QComboBox*>(child)
                      || qobject_cast<QLineEdit*>(child)
                      || qobject_cast<QSpinBox*>(child))) {
            dragging = false;
            return;
        }

        dragging = true;
        dragPos = event->globalPosition().toPoint() - frameGeometry().topLeft();
        event->accept();
    }
}

void window2editproducts::mouseMoveEvent(QMouseEvent *event)
{
    if (dragging && (event->buttons() & Qt::LeftButton)) {
        move(event->globalPosition().toPoint() - dragPos);
        event->accept();
    }
}

void window2editproducts::mouseReleaseEvent(QMouseEvent *)
{
    dragging = false;
}


void window2editproducts::on_windoweditorexitbtn_clicked()
{
    reject();
}
