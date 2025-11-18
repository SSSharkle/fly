#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QPixmap>
#include <QTimer>
#include <QRandomGenerator>

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();


protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private slots:
    void moveButterfly();
    void animateWings();




private:
    Ui::Widget *ui;
    QPixmap wing1, wing2, currentWing;
    QTimer *moveTimer, *animationTimer;
    int dx, dy;
    bool showFirstWing;



    void removeBlackBackground();


};
#endif // WIDGET_H
