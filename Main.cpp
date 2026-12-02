/*
 * @author: YuZhangWang
 * @date: 2022-02-13 17:30:57
 * @link: https://yuzhang.wang/
 */

#include "stdio.h"
#include <iostream>
#include "string.h"
#include <iomanip>

using namespace std;

const int MAXJOB = 100;  // 定义表最大记录数
typedef struct Node
{
    int Start;
    int Length;
    char Tag[20];
} Job;
Job Frees[MAXJOB];  // 定义空闲区表
int FreeQuantity;
Job Occupys[MAXJOB];  // 定义已分配区表
int OccupyQuantity;

void Initial()  // 初始化函数
{
    int I;
    for (I = 0; I < MAXJOB; I++)
    {
        Frees[I].Start = -1;
        Frees[I].Length = 0;
        strcpy(Frees[I].Tag, "free");
        Occupys[I].Start = -1;
        Occupys[I].Length = 0;
        strcpy(Occupys[I].Tag, "");
    }
    FreeQuantity = 0;
    OccupyQuantity = 0;
}

int ReadData()  // 读数据函数
{
    FILE* Fp;
    char Fname[20];
    cout << "请输入初始空闲表文件名:";
    cin >> Fname;
    if ((Fp = fopen(Fname, "r")) == NULL)
    {
        cout << "错误,文件打不开,请检查文件名" << endl;
    }
    else
    {
        while (!feof(Fp))
        {
            fscanf(Fp, "%d,%d", &Frees[FreeQuantity].Start, &Frees[FreeQuantity].Length);
            FreeQuantity++;
        }
        return 1;
    }
    return 0;
}

void Sort()  // 空闲链表排序
{
    int I, J, P;
    for (I = 0; I < FreeQuantity - 1; I++)
    {
        P = I;
        for (J = I + 1; J < FreeQuantity; J++)
        {
            if (Frees[J].Start < Frees[P].Start)
            {
                P = J;
            }
        }
        if (P != I)
        {
            Frees[FreeQuantity] = Frees[I];
            Frees[I] = Frees[P];
            Frees[P] = Frees[FreeQuantity];
        }
    }
}

void View()  // 显示函数
{
    int I;
    cout << endl << "----------------------------------------------------------" << endl;
    cout << "当前空闲表:" << endl;
    cout << "起始地址 长度 状态" << endl;
    for (I = 0; I < FreeQuantity; I++)
    {
        cout.setf(static_cast<_Ios_Fmtflags>(2));
        cout.width(12);
        cout << Frees[I].Start;
        cout.width(10);
        cout << Frees[I].Length;
        cout.width(8);
        cout << Frees[I].Tag << endl;
    }
    cout << endl << "----------------------------------------------------------" << endl;
    cout << "当前已分配表:" << endl;
    cout << "起始地址 长度 占用作业名" << endl;
    for (I = 0; I < OccupyQuantity; I++)
    {
        cout.setf(static_cast<_Ios_Fmtflags>(2));
        cout.width(12);
        cout << Occupys[I].Start;
        cout.width(10);
        cout << Occupys[I].Length;
        cout.width(8);
        cout << Occupys[I].Tag << endl;
    }
}

void Earliest(int Th)  // 内存分配
{
    char JobName[20];
    int JobLength;
    int I, J, Flag, Index;
    cout << "请输入新申请内存空间的作业名和空间大小:";
    cin >> JobName;
    cin >> JobLength;
    Flag = 0;
    for (I = 0; I < FreeQuantity; I++)
    {
        if (Frees[I].Length >= JobLength)
        {
            Flag = 1;
            Index = I;
            break;
        }
    }
    if (Flag == 0)
    {
        cout << endl << "Sorry,当前没有能满足你申请长度的空闲内存,请稍候再试" << endl;
    }
    else
    {
        I = Index;

        Occupys[OccupyQuantity].Start = Frees[I].Start;
        strcpy(Occupys[OccupyQuantity].Tag, JobName);
        if (Frees[I].Length > JobLength + Th)
        {
            Occupys[OccupyQuantity].Length = JobLength;
            Frees[I].Start += JobLength;
            Frees[I].Length -= JobLength;
        }
        else
        {
            Occupys[OccupyQuantity].Length = Frees[I].Length;

            for (J = I; J < FreeQuantity - 1; J++)
            {
                Frees[J] = Frees[J + 1];
            }
            FreeQuantity--;
        }
        cout << "内存空间成功:)" << endl;
        OccupyQuantity++;
    }
}

void Finished()  // 内存回收
{
    char JobName[20];
    int I, J, Flag, P = 0;
    int Start;
    int Length;

    cout << "请输入要撤消的作业名:";
    cin >> JobName;
    Flag = -1;
    for (I = 0; I < OccupyQuantity; I++)
    {
        if (!strcmp(Occupys[I].Tag, JobName))
        {
            Flag = I;
            Start = Occupys[I].Start;
            Length = Occupys[I].Length;
        }
    }
    if (Flag == -1)
    {
        cout << "没有这个作业名" << endl;
    }
    else
    {
        // 加入空闲表
        for (I = 0; I < FreeQuantity; I++)
        {
            if ((Frees[I].Start + Frees[I].Length) == Start)
            {
                if (((I + 1) < FreeQuantity) && (Frees[I + 1].Start == Start + Length))
                {
                    Frees[I].Length = Frees[I].Length + Frees[I + 1].Length + Length;
                    for (J = I + 1; J < FreeQuantity; J++)
                    {
                        Frees[J] = Frees[J + 1];
                    }
                    FreeQuantity--;
                    P = 1;
                }
                else
                {
                    Frees[I].Length += Length;
                    P = 1;
                }
            }
            if (Frees[I].Start == (Start + Length))
            {
                Frees[I].Start = Start;
                Frees[I].Length += Length;
                P = 1;
            }
        }
        if (P == 0)
        {
            Frees[FreeQuantity].Start = Start;
            Frees[FreeQuantity].Length = Length;
            FreeQuantity++;
        }
        // 删除分配表中的该作业
        for (I = Flag; I < OccupyQuantity; I++)
        {
            Occupys[I] = Occupys[I + 1];
        }
        OccupyQuantity--;
    }
}

int main()
{
    int Flag = 0;
    int T = 1;
    int Chioce = 0;
    cout << " 　　　 　可变分区存储管理模拟系统　 　　　　  " << endl;
    cout << "       ━━━━━━━━━━━━━━━━━━━━━━━         " << endl;
    Initial();
    Flag = ReadData();
    while (Flag == 1)
    {
        Sort();
        cout << endl << endl << "==================================================" << endl;
        cout << " 可变分区存储管理模拟系统" << endl;
        cout << "=========================================================" << endl;
        cout << " 1.申请空间 2.撤消作业 3.显示空闲表和分配表 0.退出" << endl;
        cout << "请选择:";
        cin >> Chioce;
        switch (Chioce)
        {
        case 1:
            Earliest(1);
            break;
        case 2:
            Finished();
            break;
        case 3:
            View();
            break;
        case 0:
            Flag = 0;
            break;
        default:
            cout << "选择错误!" << endl;
        }
    }
}