#include "mythread.h"
#include<QElapsedTimer>
#include<QDebug>

Generate::Generate(QObject *parent)
    : QThread{parent}
{

}

void Generate::recvnum(int num)
{
    m_num=num;
}

void Generate::run()
{
    QVector<int>list;
    QElapsedTimer time;
    time.start();

    for(int i=0;i<m_num;i++)
    {
        list.push_back(QRandomGenerator::global()->bounded(10000));
    }
    int milsec=time.elapsed();
    qDebug()<<"product"<<"numbers"<<"cost"<<milsec;
    emit sendArray(list);
}

BubbleSort::BubbleSort(QObject *parent):QThread(parent)
{

}

void BubbleSort::recvArray(QVector<int> list)
{
    m_list=list;
    start();
}

void BubbleSort::run()
{
    qDebug()<<"bubbleSort work in"<<QThread::currentThread();
    QElapsedTimer time;
    time.start();
    int temp;
    for(int i=0;i<m_list.size();++i)
    {
        for(int j=0;j<m_list.size()-1;++j)
        {
            if(m_list[j]>m_list[j+1])
            {
                temp=m_list[j];
                m_list[j]=m_list[j+1];
                m_list[j+1]=temp;
            }
        }
    }
    int milsec=time.elapsed();
    qDebug()<<"bubbleSort"<<"numbers"<<"cost"<<milsec;
    emit finish(m_list);
}

QuickSort::QuickSort(QObject *parent):QThread(parent)
{

}

void QuickSort::recvArray(QVector<int> list)
{
    m_list=list;
    start();
}

void QuickSort::quickSort(QVector<int> &arr, int left, int right)
{
    if (left >= right) return; // 递归终止条件

    int i = left, j = right;
    int pivot = arr[left]; // 选最左边为基准

    while (i < j) {
        while (i < j && arr[j] >= pivot) j--; // 从右往左找比 pivot 小的
        if (i < j) arr[i++] = arr[j];

        while (i < j && arr[i] <= pivot) i++; // 从左往右找比 pivot 大的
        if (i < j) arr[j--] = arr[i];
    }
    arr[i] = pivot;

    // 递归排序左右两部分
    quickSort(arr, left, i - 1);
    quickSort(arr, i + 1, right);
}


void QuickSort::run()
{
    qDebug()<<"QuickSortwork in"<<QThread::currentThread();
    QElapsedTimer time;
    time.start();
    if (!m_list.isEmpty()) {
        quickSort(m_list, 0, m_list.size() - 1);
    }
    int milsec=time.elapsed();
    qDebug()<<"QuickSort"<<"numbers"<<"cost"<<milsec;
    emit finish(m_list);
}
