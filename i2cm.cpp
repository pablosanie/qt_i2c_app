#include "i2cm.h"

I2CM::I2CM() {}

void I2CM::parseData(const quint8 &line)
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
    auto extract = [&](const quint8 &key) -> long { // lambda function to extract values from the string
        int start = line.indexOf(key); // finding the key
        if (start == -1) return -1; // negative numbers aren't taken in statistics
        start += key.length(); // delete the key from the transmitted value
        int end = line.indexOf(',', start); // finding the end of the key
        if (end == -1) end = line.indexOf(']', start);
        return line.mid(start, end - start).toLong(); // (start position, length)
    };

    qint8 address = extract(0x99);
    qint8 reg = extract(0x00);

    if (byteCount >= 0) m_byteCount = byteCount;
    if (overflow >= 0)  m_overflowCount = overflow;
    if (speed >= 0)     m_speed = speed;
    if (buffered >= 0)  m_bufferedCount = buffered;
}