#include "window1fnc.h"
#include "ui_window1fnc.h"
#include "window2editproducts.h"

#include <QFile>
#include <QFileDialog>
#include <QTextStream>
#include <QMessageBox>

#include <QJsonDocument>
#include <QJsonObject>
#include <QPushButton>
#include <QHeaderView>
#include <QCoreApplication>
#include <QScreen>
#include <QGuiApplication>
#include <QDateTime>

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

window1FNC::window1FNC(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::window1FNC)
{
    ui->setupUi(this);

    setFixedSize(1280, 800);
    setWindowTitle("Програмне забезпечення 'Кафе: замовлення та облік продукції");
    ui->stack->setCurrentIndex(0);

    loadCatalogs();
    loadProducts();
    refreshHistory();
    loadHistory();

    updateCatalogCombo();
    renderCatalogs();
    refreshProductList();
    refreshCart();

    ui->cbCatalog->clear();
    for (auto it = catalogs.begin(); it != catalogs.end(); ++it)
        ui->cbCatalog->addItem(it.key());

    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeometry = screen->availableGeometry();

    int x = (screenGeometry.width() - width()) / 2;
    int y = screenGeometry.top();

    move(x, y);

    btnBackCatalog = new QPushButton("НАЗАД", ui->pageOrder);
    btnBackCatalog->setFixedSize(140, 60);
    btnBackCatalog->hide();

    connect(ui->stack, &QStackedWidget::currentChanged,
            this, &window1FNC::onStackChanged);

    connect(btnBackCatalog, &QPushButton::clicked, this, [this]() {
        inCatalogView = false;
        currentCatalog.clear();

        renderCatalogs();
        btnBackCatalog->hide();
    });


    ui->btnOrder->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        " color: black;"
        " border-radius: 10px;"
        " padding: 10px;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #01d08c"
        "}"
    );
    ui->btnHistory->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        " color: black;"
        " border-radius: 10px;"
        " padding: 10px;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #ebef74"
        "}"
    );
    ui->btnAdmin->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        " color: black;"
        " border-radius: 10px;"
        " padding: 10px;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #e40445"
        "}"
    );
    ui->btnaboutauthor->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        " color: black;"
        " border-radius: 10px;"
        " padding: 10px;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #111010"
        "}"
        );
    ui->buttonaboutauthor2->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        " color: black;"
        " border-radius: 10px;"
        " padding: 10px;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #111010"
        "}"
        );
    ui->buttonaboutauthor3->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        " color: black;"
        " border-radius: 10px;"
        " padding: 10px;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #111010"
        "}"
        );
        //menuhistory
    ui->btn2order->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        " color: black;"
        " border-radius: 10px;"
        " padding: 10px;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #01d08c"
        "}"
        );
    ui->btn2history->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        " color: black;"
        " border-radius: 10px;"
        " padding: 10px;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #ebef74"
        "}"
        );
    ui->btn2ap->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        " color: black;"
        " border-radius: 10px;"
        " padding: 10px;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #e40445"
        "}"
        );
        //menuadmi
    ui->btn3order->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        " color: black;"
        " border-radius: 10px;"
        " padding: 10px;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #01d08c"
        "}"
        );
    ui->btn3history->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        " color: black;"
        " border-radius: 10px;"
        " padding: 10px;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #ebef74"
        "}"
        );
    ui->btn3ap->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        " color: black;"
        " border-radius: 10px;"
        " padding: 10px;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #e40445"
        "}"
        );
    // -}
    // orderlistbuttons {
    ui->btnPlus->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #871c90"
        "}"
        );
    ui->btnMinus->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #ebef74"
        "}"
        );
    ui->btnPay->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #01d08c"
        "}"
        );
    ui->btnClear->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #01d08c"
        "}"
        );
    // }
    // adminpanelbuttons {
    //btnAddProduct btnDeleteCatalog btn3history btnDeleteProduct btn3ap btn3order btnCreateCatalog btnChooseImage
    ui->btnAddProduct->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #01d08c"
        "}"
        );
    ui->btnDeleteCatalog->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #e40445"
        "}"
        );
    ui->btnDeleteProduct->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #e40445"
        "}"
        );
    ui->btnCreateCatalog->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #01d08c"
        "}"
        );
    ui->btnChooseImage->setStyleSheet(
        "QPushButton {"
        " background-color: white;"
        "}"
        "QPushButton:hover {"
        " background-color: #D0D0D0;"
        "}"
        "QPushButton:pressed {"
        " background-color: #ebef74"
        "}"
        );
    //}
    //розміри кнопок
    ui->btnOrder->setGeometry(19, 9, 160, 90);
    ui->btnHistory->setGeometry(194, 9, 160, 90);
    ui->btnAdmin->setGeometry(369, 9, 160, 90);
    //2
    ui->btn2order->setGeometry(19, 9, 160, 90);
    ui->btn2history->setGeometry(194, 9, 160, 90);
    ui->btn2ap->setGeometry(369, 9, 160, 90);
    //3
    ui->btn3order->setGeometry(19, 9, 160, 90);
    ui->btn3history->setGeometry(194, 9, 160, 90);
    ui->btn3ap->setGeometry(369, 9, 160, 90);

    ui->catalogGrid1->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    ui->catalogGrid1->setHorizontalSpacing(20);
    ui->catalogGrid1->setVerticalSpacing(20);
    ui->catalogGrid1->setContentsMargins(20, 20, 20, 20);

    ui->cartTable->setColumnCount(4);
    ui->cartTable->setHorizontalHeaderLabels(
        {"Товар", "Кількість", "Ціна", "Сума"}
        );
    ui->cartTable->horizontalHeader()->setStretchLastSection(true);
    ui->cartTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->cartTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    loadProducts();
    renderCatalogs();
    refreshCart();

    ui->historyTable->setColumnCount(4);
    ui->historyTable->setHorizontalHeaderLabels(
        {"ID", "Дата", "Товари", "Сума"}
        );
    ui->historyTable->horizontalHeader()->setStretchLastSection(true);
    ui->historyTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->historyTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->spinStock->setRange(0, 1000);
    ui->spinPrice->setRange(0, 10000);
    ui->spinCalories->setRange(0, 5000);

}

window1FNC::~window1FNC() {
    delete ui;
}

void window1FNC::loadProducts()
{
    QFile file("data/products.json");
    if (!file.open(QIODevice::ReadOnly))
        return;

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    QJsonObject root = doc.object();

    products.clear();
    catalogs.clear();

    for (auto it = root.begin(); it != root.end(); ++it) {
        QJsonObject o = it.value().toObject();

        Product p;
        p.name     = it.key();
        p.price    = o["price"].toInt();
        p.calories = o["calories"].toInt();
        p.stock    = o["stock"].toInt();
        p.catalog  = o["catalog"].toString();

        products[p.name] = p;


        if (!p.catalog.isEmpty() && !catalogs.contains(p.catalog)) {
            catalogs[p.catalog] = { p.catalog, "" };
        }
    }
}


void window1FNC::renderCatalogs()
{
    clearCatalogGrid();

    int cols = 3;
    int row = 0, col = 0;

    for (auto it = catalogs.constBegin(); it != catalogs.constEnd(); ++it) {
        const QString &cat = it.key();
        const QString &imgPath = it.value().imagePath;

        QPushButton *btn = new QPushButton;
        btn->setFixedSize(200, 160);
        btn->setProperty("catalog", cat);

        if (!imgPath.isEmpty() && QFile::exists(imgPath)) {
            btn->setStyleSheet(
                "QPushButton {"
                "border-radius: 12px;"
                "background-image: url(" + imgPath + ");"
                            "background-position: center;"
                            "background-repeat: no-repeat;"
                            "background-size: cover;"
                            "color: white;"
                            "font-weight: bold;"
                            "}"
                );
            btn->setText(cat);
        } else {
            btn->setText(cat);
        }

        connect(btn, &QPushButton::clicked,
                this, &window1FNC::onCatalogClicked);

        ui->catalogGrid1->addWidget(btn, row, col);

        col++;
        if (col >= cols) {
            col = 0;
            row++;
        }
    }
}

void window1FNC::loadCatalogs()
{
    QFile file("data/catalogs.json");
    if (!file.open(QIODevice::ReadOnly))
        return;

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    QJsonObject root = doc.object();

    catalogs.clear();

    for (auto it = root.begin(); it != root.end(); ++it) {
        Catalog c;
        c.name = it.key();
        c.imagePath = it.value().toObject()["image"].toString();
        catalogs[c.name] = c;
    }
}


void window1FNC::onCatalogClicked()
{
    auto btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    currentCatalog = btn->property("catalog").toString();
    inCatalogView = true;

    renderProducts(currentCatalog);
    btnBackCatalog->show();
    positionBackButton();
}



void window1FNC::renderProducts(const QString &catalog)
{
    clearCatalogGrid();

    int cols = 2;
    int row = 0, col = 0;

    for (auto it = products.constBegin(); it != products.constEnd(); ++it) {
        const Product &p = it.value();
        if (p.catalog != catalog)
            continue;

        QString text =
            p.name + "\n" +
            "Ціна: " + QString::number(p.price) + " грн\n" +
            "Ккал: " + QString::number(p.calories) + "\n" +
            "На складі: " + QString::number(p.stock);

        QPushButton *btn = new QPushButton(text);
        btn->setFixedSize(320, 110);
        btn->setProperty("product", p.name);

        if (p.stock == 0) {
            btn->setEnabled(false);
            btn->setText(text + "\nНемає в наявності");
        }

        connect(btn, &QPushButton::clicked,
                this, &window1FNC::onProductClicked);

        ui->catalogGrid1->addWidget(btn, row, col);

        col++;
        if (col >= cols) {
            col = 0;
            row++;
        }
    }
}



void window1FNC::clearCatalogGrid()
{
    QLayoutItem *item;

    while ((item = ui->catalogGrid1->takeAt(0)) != nullptr) {
        if (item->widget()) {
            item->widget()->deleteLater();
        }
        delete item;
    }
}



void window1FNC::onProductClicked() {
    auto btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    QString name = btn->property("product").toString();
    if (!products.contains(name)) return;
    if (products[name].stock == 0) return;

    cart[name]++;
    if (products[name].stock > 0)
        products[name].stock--;

    refreshCart();
    renderProducts(products[name].catalog);
}

void window1FNC::refreshCart()
{
    QString selectedName;
    int selectedRow = ui->cartTable->currentRow();

    if (selectedRow >= 0)
        selectedName = ui->cartTable->item(selectedRow, 0)->text();

    ui->cartTable->setRowCount(0);

    int row = 0;
    for (auto it = cart.constBegin(); it != cart.constEnd(); ++it) {
        QString name = it.key();
        int qty = it.value();
        int price = products[name].price;

        ui->cartTable->insertRow(row);
        ui->cartTable->setItem(row, 0, new QTableWidgetItem(name));
        ui->cartTable->setItem(row, 1, new QTableWidgetItem(QString::number(qty)));
        ui->cartTable->setItem(row, 2, new QTableWidgetItem(QString::number(price)));
        ui->cartTable->setItem(row, 3, new QTableWidgetItem(QString::number(price * qty)));

        if (name == selectedName)
            ui->cartTable->selectRow(row);

        row++;
    }

    ui->lblTotal->setText(QString::number(totalSum()) + " грн");
}

int window1FNC::totalSum() const {
    int sum = 0;
    for (auto it = cart.constBegin(); it != cart.constEnd(); ++it)
        sum += it.value() * products[it.key()].price;
    return sum;
}

void window1FNC::on_btnPlus_clicked() {
    auto items = ui->cartTable->selectedItems();
    if (items.isEmpty()) return;

    int row = items.first()->row();
    QString name = ui->cartTable->item(row, 0)->text();

    if (products[name].stock == 0) return;

    cart[name]++;
    if (products[name].stock > 0)
        products[name].stock--;

    if (inCatalogView)
        renderProducts(currentCatalog);
    refreshCart();
    renderProducts(ui->cbCatalog->currentText());
}

void window1FNC::on_btnMinus_clicked() {
    auto items = ui->cartTable->selectedItems();
    if (items.isEmpty()) return;

    int row = items.first()->row();
    QString name = ui->cartTable->item(row, 0)->text();

    if (!cart.contains(name)) return;

    cart[name]--;
    if (products[name].stock >= 0)
        products[name].stock++;

    if (cart[name] <= 0)
        cart.remove(name);

    if (inCatalogView)
        renderProducts(currentCatalog);
    refreshCart();
    renderProducts(ui->cbCatalog->currentText());
}

void window1FNC::on_btnClear_clicked()
{
    for (auto it = cart.begin(); it != cart.end(); ++it) {
        products[it.key()].stock += it.value();
    }

    cart.clear();
    refreshCart();

    if (inCatalogView) {
        renderProducts(currentCatalog);
    } else {
        renderCatalogs();
    }
}


void window1FNC::on_btnPay_clicked()
{
    if (cart.isEmpty())
        return;

    QString id = QString::number(QDateTime::currentMSecsSinceEpoch());
    QString time = QDateTime::currentDateTime().toString("dd.MM.yyyy HH:mm");

    QStringList lines;
    int total = 0;

    QString receipt;
    receipt += "=====================================\n";
    receipt += "                          emptycode [ ] CAFE\n";
    receipt += "=====================================\n\n";
    receipt += "================= ЧЕК =================\n\n";
    receipt += "ID клієнта: " + id + "\n";
    receipt += "Дата: " + time + "\n";
    receipt += "\n-----------------------------------------------\n\n";
    for (auto it = cart.constBegin(); it != cart.constEnd(); ++it) {
        const QString &name = it.key();
        int qty = it.value();
        int price = products[name].price;
        int sum = price * qty;

        lines << QString("%1 x%2 = %3").arg(name).arg(qty).arg(sum);
        receipt += QString("%1 x%2  =  %3 грн\n").arg(name).arg(qty).arg(sum);
        receipt += "\n";

        total += sum;
    }
    receipt += "----------------------------------------------\n";
    receipt += "\n---------------------------\n";
    receipt += "СУМА: " + QString::number(total) + " грн\n";
    receipt += "================\n";

    history.push_back({ id, time, lines.join(", "), total });

    QDir dir(QCoreApplication::applicationDirPath());
    if (!dir.exists("checks"))
        dir.mkdir("checks");

    QString filePath = dir.filePath("checks/check_" + id + ".txt");

    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << receipt;
        file.close();
    }

    QMessageBox::information(this, "Чек", receipt);

    saveProducts();
    cart.clear();
    refreshCart();
    refreshHistory();
    saveHistory();
}

void window1FNC::refreshHistory() {
    ui->historyTable->setRowCount(0);

    int row = 0;
    for (const auto &o : history) {
        ui->historyTable->insertRow(row);
        ui->historyTable->setItem(row, 0, new QTableWidgetItem(o.id));
        ui->historyTable->setItem(row, 1, new QTableWidgetItem(o.time));
        ui->historyTable->setItem(row, 2, new QTableWidgetItem(o.items));
        ui->historyTable->setItem(row, 3, new QTableWidgetItem(QString::number(o.total)));
        row++;
    }
}


void window1FNC::on_btnOrder_clicked()
{
    ui->stack->setCurrentWidget(ui->pageOrder);

    if (inCatalogView) {
        renderProducts(currentCatalog);
        btnBackCatalog->show();
        positionBackButton();
    } else {
        renderCatalogs();
        btnBackCatalog->hide();
    }
}


void window1FNC::on_btnHistory_clicked() {
    ui->stack->setCurrentWidget(ui->pageHistory);

    if (inCatalogView) {
        renderProducts(currentCatalog);
        btnBackCatalog->show();
        positionBackButton();
    } else {
        renderCatalogs();
        btnBackCatalog->hide();
    }
    refreshHistory();
}
void window1FNC::on_btnAdmin_clicked() {
    ui->stack->setCurrentWidget(ui->pageAdmin);

    if (inCatalogView) {
        renderProducts(currentCatalog);
        btnBackCatalog->show();
        positionBackButton();
    } else {
        renderCatalogs();
        btnBackCatalog->hide();
    }
}

void window1FNC::on_btn2order_clicked()
{
    ui->stack->setCurrentWidget(ui->pageOrder);
    if (inCatalogView) {
        renderProducts(currentCatalog);
        btnBackCatalog->show();
        positionBackButton();
    } else {
        renderCatalogs();
        btnBackCatalog->hide();
    }
}

void window1FNC::on_btn2history_clicked()
{
    ui->stack->setCurrentWidget(ui->pageHistory);
    if (inCatalogView) {
        renderProducts(currentCatalog);
        btnBackCatalog->show();
        positionBackButton();
    } else {
        renderCatalogs();
        btnBackCatalog->hide();
    }
    refreshHistory();
}

void window1FNC::on_btn2ap_clicked()
{
    ui->stack->setCurrentWidget(ui->pageAdmin);
    if (inCatalogView) {
        renderProducts(currentCatalog);
        btnBackCatalog->show();
        positionBackButton();
    } else {
        renderCatalogs();
        btnBackCatalog->hide();
    }
}

void window1FNC::on_btn3order_clicked()
{
    ui->stack->setCurrentWidget(ui->pageOrder);
    if (inCatalogView) {
        renderProducts(currentCatalog);
        btnBackCatalog->show();
        positionBackButton();
    } else {
        renderCatalogs();
        btnBackCatalog->hide();
    }
}


void window1FNC::on_btn3history_clicked()
{
    ui->stack->setCurrentWidget(ui->pageHistory);
    if (inCatalogView) {
        renderProducts(currentCatalog);
        btnBackCatalog->show();
        positionBackButton();
    } else {
        renderCatalogs();
        btnBackCatalog->hide();
    }
    refreshHistory();
}


void window1FNC::on_btn3ap_clicked()
{
    ui->stack->setCurrentWidget(ui->pageAdmin);
    if (inCatalogView) {
        renderProducts(currentCatalog);
        btnBackCatalog->show();
        positionBackButton();
    } else {
        renderCatalogs();
        btnBackCatalog->hide();
    }
}

void window1FNC::saveHistory()
{
    QJsonArray arr;

    for (const auto &h : history) {
        QJsonObject o;
        o["id"] = h.id;
        o["time"] = h.time;
        o["items"] = h.items;
        o["total"] = h.total;
        arr.append(o);
    }

    QJsonObject root;
    root["history"] = arr;

    QFile file("data/history.json");
    if (!file.open(QIODevice::WriteOnly))
        return;

    file.write(QJsonDocument(root).toJson());
    file.close();
}

void window1FNC::loadHistory()
{
    QFile file("data/history.json");
    if (!file.open(QIODevice::ReadOnly))
        return;

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();

    if (!doc.isObject())
        return;

    QJsonArray arr = doc.object()["history"].toArray();

    history.clear();

    for (const auto &v : arr) {
        QJsonObject o = v.toObject();

        Order h;
        h.id = o["id"].toString();
        h.time = o["time"].toString();
        h.items = o["items"].toString();
        h.total = o["total"].toInt();

        history.push_back(h);
    }

}


void window1FNC::on_btnSaveHistory_clicked()
{
    if (history.isEmpty()) {
        QMessageBox::information(this, "Історія", "Історія замовлень порожня");
        return;
    }

    QString path = QFileDialog::getSaveFileName(
        this,
        "Зберегти історію замовлень",
        "",
        "Текстовий файл (*.txt)"
        );

    if (path.isEmpty())
        return;

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Помилка", "Не вдалося створити файл");
        return;
    }

    QTextStream out(&file);

    for (const auto &o : history) {
        out << "ID: " << o.id << "\n";
        out << "Дата: " << o.time << "\n";
        out << "Товари: " << o.items << "\n";
        out << "Сума: " << o.total << " грн\n";
        out << "-----------------------------\n";
    }

    file.close();

    QMessageBox::information(this, "Готово", "Історію збережено");
}


void window1FNC::positionBackButton()
{
    QWidget *view = ui->scrollCatalogs->viewport();

    int margin = 20;

    QPoint pos = view->mapTo(ui->pageOrder,
                             QPoint(
                                 view->width() - btnBackCatalog->width() - margin,
                                 view->height() - btnBackCatalog->height() - margin
                                 )
                             );

    btnBackCatalog->move(pos);
}


void window1FNC::on_btnCreateCatalog_clicked()
{
    QString name = ui->editCatalogName->text().trimmed();
    QString img  = ui->editCatalogImage->text().trimmed();

    if (name.isEmpty()) return;
    if (catalogs.contains(name)) return;

    catalogs[name] = { name, img };

    ui->cbCatalog->addItem(name);
    ui->editCatalogName->clear();
    ui->editCatalogImage->clear();
    catalogs[name] = { name, img };

    saveCatalogs();

    renderCatalogs();
    refreshProductList();

}

void window1FNC::on_btnChooseImage_clicked()
{
    QString path = QFileDialog::getOpenFileName(
        this, "Зображення", "", "Images (*.png *.jpg *.jpeg)"
        );
    if (!path.isEmpty())
        ui->editCatalogImage->setText(path);
}

void window1FNC::on_btnAddProduct_clicked()
{
    Product p{};
    p.name = ui->editName->text().trimmed();
    p.price = ui->spinPrice->value();
    p.calories = ui->spinCalories->value();
    p.catalog = ui->cbCatalog->currentText();
    p.stock = ui->spinStock->value();

    if (p.name.isEmpty() || p.catalog.isEmpty()) return;
    if (products.contains(p.name)) return;

    products[p.name] = p;

    saveProducts();
    loadProducts();

    renderCatalogs();
    refreshProductList();
}



void window1FNC::on_btnDeleteProduct_clicked()
{
    QListWidgetItem *item = ui->listProducts->currentItem();
    if (!item) return;

    QString name = item->data(Qt::UserRole).toString();
    if (name.isEmpty()) return;

    products.remove(name);
    delete item;

    saveProducts();
    refreshProductList();
    renderCatalogs();
    updateCatalogCombo();
}


void window1FNC::on_btnDeleteCatalog_clicked()
{
    int index = ui->cbCatalog->currentIndex();
    if (index < 0)
        return;

    QString cat = ui->cbCatalog->itemText(index);
    if (!catalogs.contains(cat))
        return;

    for (auto it = products.begin(); it != products.end(); ) {
        if (it.value().catalog == cat)
            it = products.erase(it);
        else
            ++it;
    }

    catalogs.remove(cat);

    saveCatalogs();
    saveProducts();
    updateCatalogCombo();
    renderCatalogs();
    refreshProductList();

    if (ui->cbCatalog->count() > 0)
        ui->cbCatalog->setCurrentIndex(0);
}

void window1FNC::updateCatalogCombo()
{
    ui->cbCatalog->blockSignals(true);

    QString prev = ui->cbCatalog->currentText();

    ui->cbCatalog->clear();

    for (auto it = catalogs.constBegin(); it != catalogs.constEnd(); ++it)
        ui->cbCatalog->addItem(it.key());

    int idx = ui->cbCatalog->findText(prev);
    if (idx != -1)
        ui->cbCatalog->setCurrentIndex(idx);

    ui->cbCatalog->blockSignals(false);
}



void window1FNC::refreshProductList()
{
    ui->listProducts->clear();

    for (auto it = products.begin(); it != products.end(); ++it) {
        const Product &p = it.value();

        QListWidgetItem *item = new QListWidgetItem(ui->listProducts);
        item->setSizeHint(QSize(0, 48));
        item->setData(Qt::UserRole, p.name);

        QWidget *rowWidget = new QWidget;
        QHBoxLayout *layout = new QHBoxLayout(rowWidget);
        layout->setContentsMargins(8, 4, 8, 4);

        QLabel *label = new QLabel(
            "[" + p.catalog + "] " +
            p.name + " | " +
            QString::number(p.price) + " грн | " +
            QString::number(p.calories) + " ккал | " +
            "склад: " + QString::number(p.stock)
            );

        QPushButton *btnEdit = new QPushButton("✏️");
        btnEdit->setFixedSize(36, 36);

        layout->addWidget(label);
        layout->addStretch();
        layout->addWidget(btnEdit);

        rowWidget->setLayout(layout);

        ui->listProducts->addItem(item);
        ui->listProducts->setItemWidget(item, rowWidget);

        connect(btnEdit, &QPushButton::clicked, this, [this, name = p.name]() {
            openEditProductDialog(name);
        });
    }
}

void window1FNC::openEditProductDialog(const QString &oldName)
{
    if (!products.contains(oldName))
        return;

    Product oldProduct = products[oldName];

    QStringList catalogList;
    for (auto it = catalogs.begin(); it != catalogs.end(); ++it)
        catalogList << it.key();

    window2editproducts dlg(oldProduct, catalogList, this);

    if (dlg.exec() == QDialog::Accepted) {

        products.remove(oldName);

        products[oldProduct.name] = oldProduct;

        saveProducts();
        loadProducts();

        renderCatalogs();
        refreshProductList();
    }
}

void window1FNC::saveCatalogs()
{
    QDir().mkpath("data");

    QJsonObject root;

    for (auto it = catalogs.begin(); it != catalogs.end(); ++it) {
        QJsonObject o;
        o["image"] = it.value().imagePath;
        root[it.key()] = o;
    }

    QFile file("data/catalogs.json");
    if (!file.open(QIODevice::WriteOnly))
        return;

    file.write(QJsonDocument(root).toJson());
    file.close();
}


void window1FNC::saveProducts()
{
    QJsonObject root;

    for (auto it = products.begin(); it != products.end(); ++it) {
        const Product &p = it.value();

        QJsonObject o;
        o["price"] = p.price;
        o["calories"] = p.calories;
        o["stock"] = p.stock;
        o["catalog"] = p.catalog;

        root[it.key()] = o;
    }

    QFile file("data/products.json");
    if (!file.open(QIODevice::WriteOnly)) return;

    file.write(QJsonDocument(root).toJson());
}

void window1FNC::showEvent(QShowEvent *event)
{
    QMainWindow::showEvent(event);

    ui->stack->setCurrentIndex(0);

    inCatalogView = false;
    currentCatalog.clear();
    btnBackCatalog->hide();
}

void window1FNC::onStackChanged(int)
{
    if (ui->stack->currentWidget() != ui->pageOrder) {
        btnBackCatalog->hide();
        return;
    }

    if (inCatalogView) {
        renderProducts(currentCatalog);
        btnBackCatalog->show();
        positionBackButton();
    } else {
        renderCatalogs();
        btnBackCatalog->hide();
    }
}


void window1FNC::on_btnaboutauthor_clicked()
{
    QMessageBox::information(
        this,
        "Про автора",
        "Курсовий проект на тему: 'Програмне забезпечення 'Кафе: замовлення та облік продукції'\n"
        "Автор програми:\n\n"
        "Остапів Олександр Андрійович\n"
        "Варіант: 13\n"
        "Група ІСТ-31\n"
        "Спеціальіснть: Інформаційні системи та технології\n\n"
        "Qt / C++"
        );
}


void window1FNC::on_buttonaboutauthor2_clicked()
{
    QMessageBox::information(
        this,
        "Про автора",
        "Курсовий проект на тему: 'Програмне забезпечення 'Кафе: замовлення та облік продукції'\n"
        "Автор програми:\n\n"
        "Остапів Олександр Андрійович\n"
        "Варіант: 13\n"
        "Група ІСТ-31\n"
        "Спеціальіснть: Інформаційні системи та технології\n\n"
        "Qt / C++"
        );
}

void window1FNC::on_buttonaboutauthor3_clicked()
{
    QMessageBox::information(
        this,
        "Про автора",
        "Курсовий проект на тему: 'Програмне забезпечення 'Кафе: замовлення та облік продукції'\n"
        "Автор програми:\n\n"
        "Остапів Олександр Андрійович\n"
        "Варіант: 13\n"
        "Група ІСТ-31\n"
        "Спеціальіснть: Інформаційні системи та технології\n\n"
        "Qt / C++"
        );
}

