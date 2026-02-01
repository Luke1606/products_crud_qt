#include "producto.h"

Producto::Producto(QString nombre, int precio, int existencias)
{
    m_nombre = nombre;
    m_precio = precio;
    m_existencias = existencias;
}


void Producto::setNombre(QString newNombre)
{
    m_nombre = newNombre;
}


void Producto::setPrecio(int newPrecio)
{
    m_precio = newPrecio;
}


void Producto::setExistencias(int newExistencias){
    m_existencias = newExistencias;
}


const QString Producto::nombre()
{
    return m_nombre;
}


int Producto::precio()
{
    return m_precio;
}


int Producto::existencias()
{
    return m_existencias;
}
