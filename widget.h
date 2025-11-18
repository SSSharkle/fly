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
    void moveSpider();
    void animateWings();




private:
    Ui::Widget *ui;
    QTimer *moveTimer, *animationTimer,*spiderMoveTimer;

    QPixmap wing1, wing2, currentWing;
    int dx, dy;
    bool showFirstWing;

    // 蜘蛛相关变量
    QPixmap spiderImage;
    int spiderDx, spiderDy;

    void removeBlackBackground();
    QPixmap removeBackground(const QPixmap &inputPixmap);


};
#endif // WIDGET_H
