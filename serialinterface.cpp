#include "serialinterface.h"

QSerialPort* SerialInterface::getSerial() const { // access to QSerialPort
    return m_serial;
}