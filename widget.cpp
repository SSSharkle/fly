#include "widget.h"
#include "ui_widget.h"
#include <QPainter>
#include <QApplication>
#include <QScreen>
#include <QMouseEvent>
#include <QRandomGenerator>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget), dx(2), dy(1), showFirstWing(true)
{
    ui->setupUi(this);
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);

    // 加载蝴蝶图片
    wing1.load(":/new/source/1.png");
    wing2.load(":/new/source/2.png");

    // 去背处理

    removeBlackBackground();

    // 设置窗口大小为图片大小
    if (!wing1.isNull()) {
        resize(wing1.size());
    } else {
        resize(100, 60); // 默认大小
    }

    // 初始化当前位置为屏幕中心
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();
    move(screenGeometry.center() - rect().center());

    // 创建定时器
    moveTimer = new QTimer(this);
    animationTimer = new QTimer(this);

    // 连接信号槽
    connect(moveTimer, &QTimer::timeout, this, &Widget::moveButterfly);
    connect(animationTimer, &QTimer::timeout, this, &Widget::animateWings);

    // 启动定时器
    moveTimer->start(30);  // 每30ms移动一次
    animationTimer->start(150); // 每150ms切换翅膀

    // 初始化当前显示的翅膀
    animateWings();
}


void Widget::removeBlackBackground()
{
    auto processPixmap = [](QPixmap &pixmap) {
        if (pixmap.isNull()) return;

        QImage image = pixmap.toImage();
        image = image.convertToFormat(QImage::Format_ARGB32);

        for (int y = 0; y < image.height(); ++y) {
            for (int x = 0; x < image.width(); ++x) {
                {
                    QRgb pixel = image.pixel(x, y);
                    QColor color(pixel);

                    // 判断是否为黑色背景
                    // 可以根据实际情况调整阈值
                    if (color.red() < 35 && color.green() < 35 && color.blue() < 35) {
                        image.setPixel(x, y, qRgba(0, 0, 0, 0)); // 设置为完全透明
                    }
                }
            }
        }
        pixmap = QPixmap::fromImage(image);
    };

    processPixmap(wing1);
    processPixmap(wing2);
}



void Widget::moveButterfly()
{
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();

    // 计算新位置
    int newX = x() + dx;
    int newY = y() + dy;

    // 边界碰撞检测
    if (newX <= 0 || newX >= screenGeometry.width() - width()) {
        dx = -dx;
        newX = qMax(0, qMin(newX, screenGeometry.width() - width()));

        // 25%概率改变垂直方向
        if (QRandomGenerator::global()->bounded(100) < 75) {
            dy = (QRandomGenerator::global()->bounded(2) == 0) ? -1 : 1;
        }
    }

    if (newY <= 0 || newY >= screenGeometry.height() - height()) {
        dy = -dy;
        newY = qMax(0, qMin(newY, screenGeometry.height() - height()));

        // 15%概率改变水平方向
        if (QRandomGenerator::global()->bounded(100) < 85) {
            dx = (QRandomGenerator::global()->bounded(2) == 0) ? -1 : 1;
        }
    }

    // 小概率随机改变方向（更自然的飞行）
    if (QRandomGenerator::global()->bounded(500) == 0) {
        dx = (QRandomGenerator::global()->bounded(2) == 0) ? -abs(dx) : abs(dx);
        dy = (QRandomGenerator::global()->bounded(2) == 0) ? -abs(dy) : abs(dy);
    }

    move(newX, newY);
}

void Widget::animateWings()
{
    showFirstWing = !showFirstWing;

    // 根据方向和当前帧选择图片
    const QPixmap* selectedWing = showFirstWing ? &wing1 : &wing2;

    // 如果向左飞，需要镜像图片
    if (dx < 0) {
        currentWing = selectedWing->transformed(QTransform().scale(-1, 1));
    } else {
        currentWing = *selectedWing;
    }

    update(); // 请求重绘
}

void Widget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);

    if (!currentWing.isNull()) {
        painter.drawPixmap(rect(), currentWing);
    }
}

void Widget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        close(); // 左键点击退出
    }
}



Widget::~Widget()
{
    delete ui;
}
