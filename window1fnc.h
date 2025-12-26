#ifndef WINDOW1FNC_H
#define WINDOW1FNC_H

#include <QMainWindow>
#include <QMap>
#include <QPushButton>

QT_BEGIN_NAMESPACE
namespace Ui {
class window1FNC;
}
QT_END_NAMESPACE

struct Product {
    QString name;
    int price;
    int calories;
    int stock;
    QString catalog;
};


struct Catalog {
    QString name;
    QString imagePath;
};


struct Order {
    QString id;
    QString time;
    QString items;
    int total;
};

struct HistoryItem {
    QString id;
    QString time;
    QString items;
    int total;
};

class window1FNC : public QMainWindow
{
    Q_OBJECT

public:
    window1FNC(QWidget *parent = nullptr);
    ~window1FNC();

private slots:
    void on_btnHistory_clicked();
    void on_btnAdmin_clicked();

    void on_btnPlus_clicked();
    void on_btnMinus_clicked();
    void on_btnClear_clicked();
    void on_btnPay_clicked();
    void refreshHistory();

    void onCatalogClicked();
    void onProductClicked();

    void on_btnOrder_clicked();
    void on_btn2order_clicked();
    void on_btn3order_clicked();
    void on_btn2history_clicked();
    void on_btn2ap_clicked();
    void on_btn3history_clicked();
    void on_btn3ap_clicked();

    void on_btnSaveHistory_clicked();

    void on_btnCreateCatalog_clicked();
    void on_btnChooseImage_clicked();
    void on_btnDeleteCatalog_clicked();

    void on_btnAddProduct_clicked();
    void on_btnDeleteProduct_clicked();

    void refreshProductList();
    void saveCatalogs();
    void saveProducts();
    void updateCatalogCombo();
    void onStackChanged(int);
    void loadCatalogs();
    void saveHistory();
    void loadHistory();

    void on_btnaboutauthor_clicked();
    void on_buttonaboutauthor2_clicked();
    void on_buttonaboutauthor3_clicked();

private:
    Ui::window1FNC *ui;

    QMap<QString, int> cart;
    QVector<Order> history;
    QPushButton *btnBackCatalog;

    QMap<QString, Product> products;
    QMap<QString, Catalog> catalogs;
    bool inCatalogView = false;
    QString currentCatalog;
    void showEvent(QShowEvent *event) override;

    void loadProducts();
    void renderCatalogs();
    void renderProducts(const QString &catalog);
    void refreshCart();
    void clearCatalogGrid();
    void positionBackButton();

    void createBackButton();
    int totalSum() const;
    void openEditProductDialog(const QString &name);

};
#endif // WINDOW1FNC_H
