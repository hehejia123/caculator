#include "widget.h"
#include "./ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    this->setMaximumSize(210,300);
    this->setMinimumSize(210,300);
    this->setWindowTitle("计算器");
    //字体对象
    QFont f("仿宋",10);
    ui->mainlineEdit->setFont(f);
    //按钮上放图片
    QIcon con("D:\\soft\\QT\\QTproject\\caculator\\q.png");
    ui->delbutton->setIcon(con);
    //改变按钮背景颜色
    ui->equalbutton->setStyleSheet("background:orange");
}

Widget::~Widget()
{
    delete ui;
}

void Widget::on_onebutton_clicked()
{
    expression+='1';
    ui->mainlineEdit->setText(expression);
}


void Widget::on_twobutton_clicked()
{
    expression+='2';
    ui->mainlineEdit->setText(expression);
}



void Widget::on_threebutton_clicked()
{
    expression+='3';
    ui->mainlineEdit->setText(expression);
}


void Widget::on_fourbutton_clicked()
{
    expression+='4';
    ui->mainlineEdit->setText(expression);
}


void Widget::on_fivebutton_clicked()
{
    expression+='5';
    ui->mainlineEdit->setText(expression);
}


void Widget::on_sixbutton_clicked()
{
    expression+='6';
    ui->mainlineEdit->setText(expression);
}


void Widget::on_sevenbutton_clicked()
{
    expression+='7';
    ui->mainlineEdit->setText(expression);
}


void Widget::on_eightbutton_clicked()
{
    expression+='8';
    ui->mainlineEdit->setText(expression);
}


void Widget::on_ninebutton_clicked()
{
    expression+='9';
    ui->mainlineEdit->setText(expression);
}


void Widget::on_addbutton_clicked()
{
    expression+='+';
    ui->mainlineEdit->setText(expression);
}


void Widget::on_divbutton_clicked()
{
    expression+='/';
    ui->mainlineEdit->setText(expression);
}


void Widget::on_mulbutton_clicked()
{
    expression+='*';
    ui->mainlineEdit->setText(expression);
}


void Widget::on_subbutton_clicked()
{
    expression+='-';
    ui->mainlineEdit->setText(expression);
}
void Widget::on_rightbutton_clicked()
{
    expression+=')';
    ui->mainlineEdit->setText(expression);
}


void Widget::on_clearbutton_clicked()
{
    expression.clear();
    ui->mainlineEdit->clear();
}


void Widget::on_delbutton_clicked()
{
    expression.chop(1);
    ui->mainlineEdit->setText(expression);
}

void Widget::on_leftbutton_clicked()
{
    expression+='(';
    ui->mainlineEdit->setText(expression);
}


void Widget::on_zerobutton_clicked()
{
    expression+='0';
    ui->mainlineEdit->setText(expression);
}


void Widget::on_equalbutton_clicked()
{
    QStack<int> s_num, s_opt;

    char opt[128] = {0};
    int i = 0, tmp = 0, num1, num2;

    //把QString转换成char *
    //1.b站博主做法
    //QByteArray ba;
    //ba.append(expression);    把QString转换成QByteArray
    //strcpy(opt, ba.data());   data可以把QByteArray转换成const char *

    //2.chatgpt推荐方法
    QByteArray ba = expression.toUtf8();      //把 Qt 的 QString 类型转换成 QByteArray 类型，并按照 UTF-8 编码保存。
    strncpy(opt, ba.data(), sizeof(opt)-1);   //把 QByteArray 里的字符串复制到 char 数组 opt 中，并且限制复制长度，防止数组越界。
    opt[sizeof(opt)-1] = '\0';                //手动给字符数组 opt 的最后一个位置添加字符串结束标志，保证它是一个合法的 C 字符串。


    while (opt[i] != '\0' || s_opt.empty() != true)
    {
        //数字
        if (opt[i] >= '0' && opt[i] <= '9')
        {
            tmp = tmp * 10 + opt[i] - '0';
            i++;

            //数字结束
            if (opt[i] < '0' || opt[i] > '9')
            {
                s_num.push(tmp);       //将数字压入栈
                tmp = 0;
            }
        }

        //操作符
        else
        {
            //操作符栈为空或者优先级更高或者栈中有左括号
            if (s_opt.empty() == true ||
                Priority(opt[i]) > Priority(s_opt.top()) ||
                (s_opt.top() == '(' && opt[i] != ')'))
            {
                s_opt.push(opt[i]);
                i++;
                continue;         //跳过后面计算代码
            }

            //括号匹配
            if (s_opt.top() == '(' && opt[i] == ')')
            {
                s_opt.pop();
                i++;
                continue;
            }

            //计算
            if (Priority(opt[i]) <= Priority(s_opt.top()) ||
                (opt[i] == '\0' && s_opt.empty() != true))
            {
                char ch = s_opt.top();
                s_opt.pop();


                switch(ch)
                {
                    case '+':
                        num1 = s_num.top();
                        s_num.pop();
                        num2 = s_num.top();
                        s_num.pop();
                        s_num.push(num1 + num2);
                        break;

                    case '-':
                        num2 = s_num.top();
                        s_num.pop();
                        num1 = s_num.top();
                        s_num.pop();
                        s_num.push(num1 - num2);
                        break;

                    case '*':
                        num1 = s_num.top();
                        s_num.pop();
                        num2 = s_num.top();
                        s_num.pop();
                        s_num.push(num1 * num2);
                        break;

                    case '/':
                        num1 = s_num.top();
                        s_num.pop();
                        num2 = s_num.top();
                        s_num.pop();
                        s_num.push(num2 / num1);
                        break;

                }
            }
        }
    }

    ui->mainlineEdit->setText(QString::number(s_num.top()));
    expression.clear();
}

int Widget::Priority(char ch)
{
    switch(ch)
    {
    case '(':
        return 3;
    case '*':
    case '/':
        return 2;
    case '+':
    case '-':
        return 1;
    default:
        return 0;
    }
}




