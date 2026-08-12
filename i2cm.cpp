#include "i2cm.h"
#include "chartsmanager.h"

I2CM::I2CM(ChartsManager *chartManager)
    : m_chartManager(chartManager)
{}

void I2CM::parseData(const QVector<quint8> &line)
{
    // Сделать цикл
    // Отмаскировать значение (логическое "и/&")
    // if Бит Alert
    // Выделяем поле данных xout [5-0]
    // Преобразовать полученное поле данных в знаковых тип
    /*
     *
     * Инвертирование, учитывать, что 6 бит, а старший бит отвечает за +-
     *
     * Применить функцию для восстановления g
     * Повторить результат для xyz */
    quint8 x, y, z;

    qint8 address = 0x99;
    qint8 reg = 0x00;
    bool changed = false;
    for(int i; i < line.size() - 1; i++){
        if(line[i]==address && line[i-1]==reg){
            x = line[i+1];
            y = line[i+2];
            z = line[i+3];
            changed = true;
            break;
        }
    } // 00100000 01000000
    if((x & 64) == 0 && changed == true){
        if((x & 32) == 0){
            abc
        }
    }

}