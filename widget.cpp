#include "widget.h"
#include "ui_widget.h"
#include"mythread.h"
Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    Generate *gen=new Generate;
    BubbleSort *bubble=new BubbleSort;
    QuickSort* quick=new QuickSort;
    connect(this, &Widget::starting, gen, &Generate::recvnum);

    // 提前连接
    connect(gen, &Generate::sendArray, bubble, &BubbleSort::recvArray);
    connect(gen, &Generate::sendArray, quick,  &QuickSort::recvArray);

    // 点击按钮：只启动生成线程
    connect(ui->start_button, &QPushButton::clicked, this, [=]() {
        emit starting(10000);
        gen->start();
    });

    // 显示生成的随机数
    connect(gen, &Generate::sendArray, this, [=](QVector<int> list) {
        for (int i=0; i<list.size(); ++i) {
            ui->random_listWidget->addItem(QString::number(list.at(i)));
        }
    });

    // 显示冒泡结果
    connect(bubble, &BubbleSort::finish, this, [=](QVector<int> list) {
        for (int i=0; i<list.size(); ++i) {
            ui->double_listWidget->addItem(QString::number(list.at(i)));
        }
    });

    // 显示快排结果
    connect(quick, &QuickSort::finish, this, [=](QVector<int> list) {
        for (int i=0; i<list.size(); ++i) {
            ui->quick_listWidget->addItem(QString::number(list.at(i)));
        }
    });
}

Widget::~Widget()
{
    delete ui;
}
