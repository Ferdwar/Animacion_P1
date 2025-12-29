#pragma once
#include "Personaje.h"
namespace Animacion {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for MyForm
	/// </summary>
	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
			gr = this->CreateGraphics();
			buffer = BufferedGraphicsManager::Current->Allocate(gr, ClientRectangle);
			imagenPerrito = gcnew Bitmap("Imagenes\\hulk.png");//accemos a la ruta de la imagen
			perrito = new Perrito(imagenPerrito->Width / 4, imagenPerrito->Height / 4);
			teclapulsada = Ninguno;

		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
			if (perrito)delete perrito;//liberamos la memoria
		}
	private: System::Windows::Forms::Timer^ timer1;
	protected:
	private: System::ComponentModel::IContainer^ components;

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		Graphics^ gr;
		BufferedGraphics^ buffer;
		Bitmap^ imagenPerrito;
		Perrito* perrito;//objeto perrito
	private: System::Windows::Forms::Label^ label1;
		   Direccion teclapulsada;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->timer1 = (gcnew System::Windows::Forms::Timer(this->components));
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->SuspendLayout();
			// 
			// timer1
			// 
			this->timer1->Enabled = true;
			this->timer1->Tick += gcnew System::EventHandler(this, &MyForm::timer1_Tick);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(407, 85);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(68, 16);
			this->label1->TabIndex = 0;
			this->label1->Text = L"labelZona";
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(913, 574);
			this->Controls->Add(this->label1);
			this->Margin = System::Windows::Forms::Padding(4);
			this->Name = L"MyForm";
			this->Text = L"MyForm";
			this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &MyForm::MyForm_KeyDown);
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void timer1_Tick(System::Object^ sender, System::EventArgs^ e) {
		buffer->Graphics->Clear(Color::White);
		perrito->mover(teclapulsada, buffer->Graphics);
		perrito->dibujar(buffer->Graphics, imagenPerrito);

		int limiteZonaPeligrosa = 250; // hasta 250px es peligrosa, de 251 en adelante es segura

		if (perrito->getX() < limiteZonaPeligrosa) {
			label1->Text = "Zona peligrosa";
			label1->ForeColor = Color::Red;
		}
		else {
			label1->Text = "Zona segura";
			label1->ForeColor = Color::Green;
		}

		buffer->Render(gr);
	}
	private: System::Void MyForm_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) {
		switch (e->KeyCode)
		{
		case Keys::Up:teclapulsada = Arriba; break;
		case Keys::Down:teclapulsada = Abajo; break;
		case Keys::Left:teclapulsada = Izquierda; break;
		case Keys::Right:teclapulsada = Derecha; break;
		default:teclapulsada = Ninguno;
			break;
		}

		/*if (e->KeyCode == Keys::Up)teclapulsada = Arriba;
		else if (e->KeyCode == Keys::Down)teclapulsada = Abajo;
		else if (e->KeyCode == Keys::Left)teclapulsada = Izquierda;
		else if (e->KeyCode == Keys::Right)teclapulsada = Derecha;
		else teclapulsada = Ninguno;*/
	}
	};
}