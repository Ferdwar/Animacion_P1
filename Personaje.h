#pragma once
using namespace System;
using namespace System::Drawing;
enum Direccion { Arriba, Abajo, Izquierda, Derecha, Ninguno };
class Perrito
{
private:
	int x, y, velx, vely;
	int W, H;
	int indiceW;//columnas del sprite
	int indiceH;//filas del sprite
	Direccion direccion;
public:
	Perrito(int w, int h) :x(0), y(0), velx(0), vely(15),
		W(w), H(h), indiceW(0), indiceH(0), direccion(Ninguno) {
		/*x = 0;
		y = 0; velx = 0; vely = 15;
		W = w; H = h; indiceW = 0, indiceH = 0; direccion = Ninguno;*/
	}

	~Perrito() {}
	void dibujar(Graphics^ gr, Bitmap^ bmp) {
		//porcion de la imagen a mostrar
		Rectangle porcion(indiceW * W, indiceH * H, W, H);
		//donde quiero que se muestre y con que tamaño
		Rectangle zoom = Rectangle(x, y, W * 2, H * 2);
		gr->DrawImage(bmp, zoom, porcion, GraphicsUnit::Pixel);

	}
	void mover(Direccion teclapulsada, Graphics^ gr) {
		switch (teclapulsada)
		{
		case Arriba:	velx = 0, vely = -5;	indiceH = 3;	break;
		case Abajo:		velx = 0, vely = 5;		indiceH = 0;	break;
		case Izquierda:	velx = -5, vely = 0;	indiceH = 1;	break;
		case Derecha:	velx = 5, vely = 0;		indiceH = 2;	break;
		case Ninguno:	velx = 0, vely = 0;		break;
		}
		//indiceW = (indiceW + 1) % 3;//0-2
		indiceW++;
		if (indiceW > 2)indiceW = 0;
		//movimiento

		//limites
		if (x + velx<0 || x + velx + W>gr->VisibleClipBounds.Width - W)velx *= -1;
		if (y + vely<0 || y + vely + H>gr->VisibleClipBounds.Height - H)vely *= -1;
		x += velx;
		y += vely;
	}
	Direccion getDireccion() { return direccion; }
	int getX() { return x; }
	int getY() { return y; }
};
