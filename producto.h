#ifndef PRODUCTO_H
#define PRODUCTO_H

#include <QObject>

class Producto: QObject
{
    Q_OBJECT
public:
    Producto(QString nombre, int precio, int existencias);

    const QString nombre();
    int precio();
    int existencias();

    void setNombre(QString newNombre);
    void setPrecio(int newPrecio);
    void setExistencias(int newExistencias);

private:
    QString m_nombre;
    int m_precio;
    int m_existencias;
};


#endif // PRODUCTO_H
