#include <windows.h>
#include <iostream> //Libreria para entrada y salida de datos
#include <fstream> //Libreria para manejar archivos
#include <string> //Libreria para utilizar tipos de datos string
#include "Librerias/Dibujar bitmaps/gdipload.h"
#include "Librerias/Musica/libzplay.h"

#define Tick 100
#define Timer 100

using namespace libZPlay;//Se declara que se usara la libreria de libZPlay para reproductor de musica
using namespace std; //Utiliza el espacio de nombres de la libreria STD de c++

struct Musica
{
	string Dir;
	string Nombre;
};
Musica Cancion[3];

struct FrameArray{
	int x,y;
	int ancho,alto;
};//Similar a la estructura rect de winapi

struct Input
{
	enum Keys
	{
		Backspace = 0x08, Tab,
		Clear = 0x0C, Enter,
		Shift = 0x10, Control, Alt,
		Escape = 0x1B,
		Space = 0x20, PageUp, PageDown, End, Home, Left, Up, Right, Down,
		Zero = 0x30, One, Two, Three, Four, Five, Six, Seven, Eight, Nine,
		A = 0x41, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
		NumPad0 = 0x60, NumPad1, NumPad2, NumPad3, NumPad4, NumPad5, NumPad6, NumPad7, NumPad8, NumPad9,
		F1 = 0x70, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12
	};
}input;
bool KEYS[256];

/*enum Animaciones
{
	Idle,
	Running_Right,
	Running_Left,
	Jump,
	Dash,
};*/

enum Animaciones
{
	Idle,
	Death,
	flyLeft,
};

enum Stages
{
	Inicio,
	FirstStage,
	GameOver
};
enum Frames {
	Frame0,
	Frame1,
	Frame2,
	Frame3,
	Frame4,
	Frame5,
	Frame6,
	Frame7,
	Frame8,
	Frame9,
	Frame10,
	Frame11,
	Frame12,
	Frame13,
	Frame14,
	Frame15,
	Frame16,
	Frame17,
	Frame18,
	Frame19,
	Frame20
};
struct DatosPersonaje{
	//Ruta donde esta nuestra imagen
	WCHAR BmpW[MAX_PATH] = L"Recursos/GalagaSprites.bmp";
	miBitmap HojaSprite;

	//Posicion relativa de nuestro Sprite en la ventana
	int XCurrentCoordDraw;
	int YCurrentCoordDraw;

	//Dimensiones en pixeles que se requieren para dibujarlo en la ventana
	int HeightDraw;
	int WeightDraw;

	int Animaciones = 2;

	int idAnimacionIdle = 0;
	int FramesAnimacionIdle = 1;

	int idAnimacionGameOver = 1;
	int FramesAnimacionGameOver = 5;
	
	FrameArray** FrameSpriteArray;
}miPersonaje;

struct DatosEnemigos {
	//Ruta donde esta nuestra imagen
	WCHAR BmpW[MAX_PATH] = L"Recursos/GalagaSprites.bmp";
	miBitmap HojaSprite;

	//Posicion relativa de nuestro Sprite en la ventana
	int XCurrentCoordDraw;
	int YCurrentCoordDraw;

	//Dimensiones en pixeles que se requieren para dibujarlo en la ventana
	int HeightDraw;
	int WeightDraw;

	int Animaciones = 3;

	int idAnimacionIdle = 0;
	int FramesAnimacionIdle = 2;

	int idAnimacionGameOver = 1;
	int FramesAnimacionGameOver = 6;

	int idAnimacionIzquierda = 2;
	int FramesAnimacionIzquierda = 6;

	bool activo = true;

	int direccion;
	int velocidad;

	int dy;
	int velocidadY;

	FrameArray** FrameSpriteArray;
} miniEnemigo[5], miniEnemigo2[5];

struct DatosBala {
	//Ruta donde esta nuestra imagen
	WCHAR BmpW[MAX_PATH] = L"Recursos/GalagaSprites.bmp";
	miBitmap HojaSprite;


	//Determina si fue lanzada
	bool lanzada = false;
	//Posicion relativa de nuestro Sprite en la ventana
	int XCurrentCoordDraw;
	int YCurrentCoordDraw;

	//Dimensiones en pixeles que se requieren para dibujarlo en la ventana
	int HeightDraw;
	int WeightDraw;

	int Animaciones = 2;

	int idAnimacionIdle = 0;
	int FramesAnimacionIdle = 2;

	FrameArray** FrameSpriteArray;
}bala[3];

struct DatosStage{
	int Escenarios = 4;
	miBitmap ImagenEscenario1;
	WCHAR Bmp1[MAX_PATH] = L"Recursos/Fondo/Galaga.bmp";
	miBitmap ImagenEscenarios[15];
	WCHAR BmpEscenarios[15][MAX_PATH] = {
		L"Recursos/Fondo/Fondo - Frame 01.bmp",
		L"Recursos/Fondo/Fondo - Frame 02.bmp",
		L"Recursos/Fondo/Fondo - Frame 03.bmp",
		L"Recursos/Fondo/Fondo - Frame 04.bmp",
		L"Recursos/Fondo/Fondo - Frame 05.bmp",
		L"Recursos/Fondo/Fondo - Frame 06.bmp",
		L"Recursos/Fondo/Fondo - Frame 07.bmp",
		L"Recursos/Fondo/Fondo - Frame 08.bmp",
		L"Recursos/Fondo/Fondo - Frame 09.bmp",
		L"Recursos/Fondo/Fondo - Frame 10.bmp",
		L"Recursos/Fondo/Fondo - Frame 11.bmp",
		L"Recursos/Fondo/Fondo - Frame 12.bmp",
		L"Recursos/Fondo/Fondo - Frame 13.bmp",
		L"Recursos/Fondo/Fondo - Frame 14.bmp",
		L"Recursos/Fondo/Fondo - Frame 15.bmp"
	};
	miBitmap imagenWinner;
	WCHAR BmpWin[MAX_PATH] = L"Recursos/Fondo/YouWin.bmp";
}miStage;

//Variables Globales
const int ANCHO_VENTANA = 800;
const int ALTO_VENTANA = 600;
const int BPP = 4;
const unsigned int TRANSPARENCY = 0xFF00FF00; 
ZPlay* player = CreateZPlay();//Generamos un objeto puntero para nuestro reproductor
TStreamStatus status;
bool pausa = false;
int* ptrBufferPixelsWindow;
int AnimacionActual;
int AnimacionActualBala[10];
int AnimacionActualEnemigo[5];
int AnimacionActualMiniEnemigo[5];
int AnimacionActualMiniEnemigo2[5];
int FrameActual = 0;
int FrameActualEscenario = 0;
int FrameActualBala[10];
int FrameEnemigo[5];
int FrameMiniEnemigo[5];
int FrameMiniEnemigo2[5];
int balas = 0;
int DelayFrameAnimation=0;
bool pantallaInicial = true;

bool mostrarPantallaWinner = false;
bool mostrarPantallaDerrota = false;

int puntuacion = 0;

const float sinlimite = 0;
const float fps1 = 1000 / 1;
const float fps24 = 1000 / 24;
const float fps30 = 1000 / 30;
const float fps45 = 1000 / 45;
const float fps60 = 1000 / 60;
const float fps120 = 1000 / 120;
float fps = fps30;
float timer = 0.0f;


//Definicion de funciones
LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
void LimpiarFondo(int *ptrBuffer, unsigned int color, int area);
void TranScaleblt(int* punteroDestino, int* punteroOrigen, int inicioXDestino, int inicioYDestino, int inicioXOrigen, int inicioYOrigen, int ancho, int alto, int anchodefondo, int anchodeorigen, int escalaX, int escalaY);
void MainRender(HWND hWnd);
void Init();
void KeysEvents();
void ReproductorPausa();
void ReproductorReproduce();
void ReproductorInicializaYReproduce();
void ReproductorCambiarCancionYReproduce(int);
void CargaFramesSprite();
void lanzarBala();
//void DetectaColisionEnemigos();
void DetectaColisionMiniEnemigos();
void DetectaColisionMiniEnemigos2();
void InicializarMiniEnemigos();
void ActualizaMiniEnemigos();
void InicializarMiniEnemigos2();
void ActualizaMiniEnemigos2();
void contadorMiniEnemigos();
void contadorMiniEnemigos(HWND);

int WINAPI wWinMain(HINSTANCE hInstance,HINSTANCE hPrevInstance,PWSTR pCmdLine,int nCmdShow)
{
	WNDCLASSEX wc;									// Windows Class Structure
	HWND hWnd;
	MSG msg;

	TCHAR szAppName[] = TEXT("Galaga");		
	TCHAR szAppTitle[] = TEXT("Galaga v3 By Tedss [Ismael Cruz Vazquez]");

	hInstance = GetModuleHandle(NULL);				// Grab An Instance For Our Window

	wc.cbSize			= sizeof(WNDCLASSEX);
	wc.style			= CS_HREDRAW | CS_VREDRAW | CS_OWNDC;	// Redraw On Size, And Own DC For Window.
	wc.lpfnWndProc		= (WNDPROC) WndProc;					// WndProc Handles Messages
	wc.cbClsExtra		= 0;									// No Extra Window Data
	wc.cbWndExtra		= 0;									// No Extra Window Data
	wc.hInstance		= hInstance;							// Set The Instance	
	wc.hIcon			= LoadIcon(NULL, IDI_WINLOGO);			// Load The Default Icon
	wc.hCursor			= LoadCursor(NULL, IDC_ARROW);			// Load The Arrow Pointer
	wc.hbrBackground	= (HBRUSH) (COLOR_WINDOW + 1);			// No Background Required For GL
	wc.lpszMenuName		= NULL;									// We Don't Want A Menu	
	wc.lpszClassName	= szAppName;							// Set The Class Name
	wc.hIconSm			= LoadIcon(NULL, IDI_APPLICATION);
	
	if (!RegisterClassEx(&wc))									// Attempt To Register The Window Class
	{
		MessageBox(NULL,
			L"Fallo al registrar clase (Failed To Register The Window Class).",
			L"ERROR",
			MB_OK|MB_ICONEXCLAMATION);
		return 0;
	}

	hWnd = CreateWindowEx(	
		WS_EX_CLIENTEDGE | WS_EX_APPWINDOW | WS_EX_WINDOWEDGE,	// Extended Style For The Window
		szAppName,							// Class Name
		szAppTitle,							// Window Title
		WS_OVERLAPPEDWINDOW |				// Defined Window Style
		WS_CLIPSIBLINGS |					// Required Window Style
		WS_CLIPCHILDREN,					// Required Window Style
		0, 0,								// Window Position
		ANCHO_VENTANA,						// Calculate Window Width
		ALTO_VENTANA,						// Calculate Window Height
		NULL,								// No Parent Window
		NULL,								// No Menu
		hInstance,							// Instance
		NULL);								// Pass this class To WM_CREATE								

	if(hWnd == NULL) {
		MessageBox(NULL, 
			L"Error al crear ventana (Window Creation Error).", 
			L"ERROR", 
			MB_OK|MB_ICONEXCLAMATION);
		return 0;
	}
		
	SetForegroundWindow(hWnd);						// Slightly Higher Priority
	Init();
	ShowWindow(hWnd, nCmdShow);
	SetFocus(hWnd);

	SetTimer(hWnd, Timer, Tick, NULL);
	ZeroMemory(&msg, sizeof(MSG));

	while(GetMessage(&msg, NULL, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	
	return(int)msg.wParam;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{

	switch(uMsg)									// Check For Windows Messages
	{
		case WM_CREATE:
		break;
		case WM_KEYDOWN:
		{
			KEYS[wParam] = true;
			if (mostrarPantallaWinner && wParam == VK_RETURN) {

				// Reiniciar TODO
				mostrarPantallaWinner = false;
				mostrarPantallaDerrota = false;
				pantallaInicial = true;

				//ReproductorCambiarCancionYReproduce(5); // Música de menú
				Init();
				return 0;
			}
		}
			break;
		case WM_KEYUP:
		{
			KEYS[wParam] = false;
			switch (wParam) {
				case VK_F1://F1
				{
					ReproductorPausa();
				}
				return 0;
				case VK_F2://F2
				{
					ReproductorCambiarCancionYReproduce(0);
				}
				return 0;
				case VK_F3://F3
				{
					ReproductorCambiarCancionYReproduce(1);
				}
				return 0;
				case VK_F4://F4
				{
					ReproductorCambiarCancionYReproduce(2);
				}
				return 0;
			}
		}
			break;
		case WM_TIMER:
			if(wParam == Tick)
			{
				MainRender(hWnd);
				player->GetStatus(&status);
				if (!pausa && status.fPlay == 0){
					ReproductorReproduce();
				}
			}
			break;
		case WM_PAINT:
			{
				HDC hdc; 
				PAINTSTRUCT ps;
				hdc = BeginPaint(hWnd, &ps);
				HBITMAP h_CMC = CreateBitmap(ANCHO_VENTANA, ALTO_VENTANA, 1, 32, ptrBufferPixelsWindow);
				HDC hdcMem = CreateCompatibleDC(hdc);
				HBITMAP hbmOld = (HBITMAP) SelectObject(hdcMem, h_CMC);//Creacion de marco para proyecto

				BitBlt(hdc, 0, 0, ANCHO_VENTANA, ALTO_VENTANA, hdcMem, 0, 0, SRCCOPY);

				if (!pantallaInicial) {
					if (mostrarPantallaWinner) {
						// ?? Pantalla de victoria o derrota (centro, grande)
						//MostrarTexto(hdc, 300, 40, 48, buffer,
						//	RGB(0, 0, 0),     // ?? color del texto
						//	RGB(255, 254, 85),        // ?? color del fondo (fondo gris oscuro)
						//	true);                  // mostrar fondo
					}
					else {
						// ?? En juego (esquina arriba derecha)
						//MostrarTexto(hdc, 835, 10, 14, buffer,
						//	RGB(0, 0, 0),     // ?? texto blanco
						//	RGB(255, 255, 255),        // ?? fondo azul oscuro
						//	true);                  // mostrar fondo
					}
				}

				DeleteObject(h_CMC);
				//SelectObject(hdcMem, hbmOld);
				DeleteDC(hdcMem);
				//DeleteObject(hbmOld);
			}
			break;		
		/*case WM_KEYDOWN:							
			{
				KEYS[ wParam ] = true;
			}
			break;*/
		case WM_CLOSE: 
			{
				DestroyWindow(hWnd);
			}
			break;
		case WM_DESTROY: //Send A Quit Message
			{
				KillTimer(hWnd, Tick);
				PostQuitMessage(0);
			}
			break;
		default:
			return DefWindowProc(hWnd, uMsg, wParam, lParam);
	}

	return 0;
}
/* Inicializacion de variables y reserva de memoria.
	*/
void Init()
{
	ReproductorInicializaYReproduce();
	if (!pantallaInicial)
	{
		//Empezamos a reproducir musica
		ReproductorCambiarCancionYReproduce(1);
	}
	else
	{
		ReproductorCambiarCancionYReproduce(0);
	}

	CargaFramesSprite();

	//Cargamos imagen bitmap de nuestro escenario
	miStage.ImagenEscenario1 = gdipLoad(miStage.Bmp1);
	//miStage.ImagenEscenario2 = gdipLoad(miStage.Bmp2);
	for (int i = 0; i < 15; i++)
	{
		miStage.ImagenEscenarios[i] = gdipLoad(miStage.BmpEscenarios[i]);
	}

	//Definimos un puntero del total de pixeles que tiene nuestra ventana
	ptrBufferPixelsWindow = new int[ANCHO_VENTANA * ALTO_VENTANA];

	// Definimos la animacion inicial
	AnimacionActual = Idle;
	AnimacionActualEnemigo[0] = Idle;
	AnimacionActualEnemigo[1] = Idle;
	AnimacionActualEnemigo[2] = Idle;
	AnimacionActualEnemigo[3] = Idle;
	AnimacionActualEnemigo[4] = Idle;
	AnimacionActualMiniEnemigo[0] = Idle;
	AnimacionActualMiniEnemigo[1] = Idle;
	AnimacionActualMiniEnemigo[2] = Idle;
	AnimacionActualMiniEnemigo[3] = Idle;
	AnimacionActualMiniEnemigo[4] = Idle;
	AnimacionActualMiniEnemigo2[0] = Idle;
	AnimacionActualMiniEnemigo2[1] = Idle;
	AnimacionActualMiniEnemigo2[2] = Idle;
	AnimacionActualMiniEnemigo2[3] = Idle;
	AnimacionActualMiniEnemigo2[4] = Idle;
	AnimacionActualBala[0] = Idle;
	AnimacionActualBala[1] = Idle;
	AnimacionActualBala[2] = Idle;
	AnimacionActualBala[3] = Idle;
	AnimacionActualBala[4] = Idle;
}

void CargaFramesSprite() {
	//Cargamos primero las hojas de sprite
	miPersonaje.HojaSprite = gdipLoad(miPersonaje.BmpW);
	for (int i = 0; i < 5; i++) {
		//enemigo[i].HojaSprite = gdipLoad(enemigo[i].BmpW);
		miniEnemigo[i].HojaSprite = gdipLoad(miniEnemigo[i].BmpW);
		miniEnemigo2[i].HojaSprite = gdipLoad(miniEnemigo2[i].BmpW);
		//Definiendo las coordenadas iniciales en pantalla donde iniciaremos
		if (i == 0) {
			//enemigo[i].XCurrentCoordDraw = 175;
			//enemigo[i].YCurrentCoordDraw = 20;

			miniEnemigo[i].XCurrentCoordDraw = 175;
			miniEnemigo[i].YCurrentCoordDraw = 60;

			miniEnemigo2[i].XCurrentCoordDraw = 175;
			miniEnemigo2[i].YCurrentCoordDraw = 120;

		}
		else {
			//enemigo[i].XCurrentCoordDraw = enemigo[i - 1].XCurrentCoordDraw + 80;
			//enemigo[i].YCurrentCoordDraw = enemigo[i - 1].YCurrentCoordDraw;

			miniEnemigo[i].XCurrentCoordDraw = miniEnemigo[i - 1].XCurrentCoordDraw + 80;
			miniEnemigo[i].YCurrentCoordDraw = miniEnemigo[i].YCurrentCoordDraw + 40;

			miniEnemigo2[i].XCurrentCoordDraw = miniEnemigo[i - 1].XCurrentCoordDraw + 80;
			miniEnemigo2[i].YCurrentCoordDraw = miniEnemigo2[i].YCurrentCoordDraw + 70;
		}

		//Definiendo los tamaños de nuestro sprite para renderizarlo en la ventana
		//enemigo[i].HeightDraw = 3;
		//enemigo[i].WeightDraw = 41;

		miniEnemigo[i].HeightDraw = 3;
		miniEnemigo[i].WeightDraw = 41;

		miniEnemigo2[i].HeightDraw = 3;
		miniEnemigo2[i].WeightDraw = 41;

		//Definiendo las dimenciones en base al # de Animaciones
		//enemigo[i].FrameSpriteArray = new FrameArray * [enemigo[i].Animaciones];
		miniEnemigo[i].FrameSpriteArray = new FrameArray * [miniEnemigo[i].Animaciones];
		miniEnemigo2[i].FrameSpriteArray = new FrameArray * [miniEnemigo2[i].Animaciones];

		//Definiendo la cantidad de Frames en base a cada Animacion
		//enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIdle] = new FrameArray[enemigo[i].FramesAnimacionIdle];
		//enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver] = new FrameArray[enemigo[i].FramesAnimacionGameOver];
		//enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda] = new FrameArray[enemigo[i].FramesAnimacionIzquierda];

		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIdle] = new FrameArray[miniEnemigo[i].FramesAnimacionIdle];
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver] = new FrameArray[miniEnemigo[i].FramesAnimacionGameOver];
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda] = new FrameArray[miniEnemigo[i].FramesAnimacionIzquierda];

		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIdle] = new FrameArray[miniEnemigo2[i].FramesAnimacionIdle];
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver] = new FrameArray[miniEnemigo2[i].FramesAnimacionGameOver];
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda] = new FrameArray[miniEnemigo2[i].FramesAnimacionIzquierda];


		//Cargando Frames a nuestro arreglo del sprite
		// -------- Animacion 1 Idle -------- //
		/*enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIdle][Frame0].x = 127; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIdle][Frame0].y = 37;
		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIdle][Frame0].ancho = 16; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIdle][Frame0].alto = 16;

		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIdle][Frame1].x = 109; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIdle][Frame1].y = 37;
		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIdle][Frame1].ancho = 16; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIdle][Frame1].alto = 16;*/

		// -------- Animacion 2 Game Over -------- //
		/*enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame0].x = 289; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame0].y = 1;
		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame0].ancho = 32; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame0].alto = 32;

		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame1].x = 323; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame1].y = 1;
		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame1].ancho = 32; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame1].alto = 32;

		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame2].x = 357; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame2].y = 1;
		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame2].ancho = 32; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame2].alto = 32;

		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame3].x = 391; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame3].y = 1;
		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame3].ancho = 32; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame3].alto = 32;

		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame4].x = 425; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame4].y = 1;
		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame4].ancho = 32; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame4].alto = 32;

		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame5].x = 310; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame5].y = 140;
		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame5].ancho = 3; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionGameOver][Frame5].alto = 8;*/

		// -------- Animacion 3 Izquierda -------- //
		/*enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame0].x = 289; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame0].y = 1;
		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame0].ancho = 37; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame0].alto = 37;

		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame1].x = 373; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame1].y = 1;
		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame1].ancho = 37; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame1].alto = 37;

		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame2].x = 357; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame2].y = 1;
		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame2].ancho = 37; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame2].alto = 37;

		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame3].x = 391; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame3].y = 1;
		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame3].ancho = 37; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame3].alto = 37;

		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame4].x = 425; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame4].y = 1;
		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame4].ancho = 37; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame4].alto = 37;

		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame5].x = 425; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame5].y = 1;
		enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame5].ancho = 37; enemigo[i].FrameSpriteArray[enemigo[i].idAnimacionIzquierda][Frame5].alto = 37;*/

		//Cargando Frames a nuestro arreglo del sprite
		// -------- Animacion 1 Idle -------- //
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIdle][Frame0].x = 127; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIdle][Frame0].y = 73;
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIdle][Frame0].ancho = 16; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIdle][Frame0].alto = 16;

		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIdle][Frame1].x = 109; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIdle][Frame1].y = 73;
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIdle][Frame1].ancho = 16; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIdle][Frame1].alto = 16;

		// -------- Animacion 2 Game Over -------- //
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame0].x = 289; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame0].y = 1;
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame0].ancho = 32; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame0].alto = 32;

		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame1].x = 323; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame1].y = 1;
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame1].ancho = 32; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame1].alto = 32;

		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame2].x = 357; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame2].y = 1;
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame2].ancho = 32; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame2].alto = 32;

		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame3].x = 391; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame3].y = 1;
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame3].ancho = 32; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame3].alto = 32;

		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame4].x = 425; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame4].y = 1;
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame4].ancho = 32; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame4].alto = 32;

		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame5].x = 310; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame5].y = 140;
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame5].ancho = 3; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionGameOver][Frame5].alto = 8;

		// -------- Animacion 3 Izquierda -------- //
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame0].x = 289; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame0].y = 1;
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame0].ancho = 73; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame0].alto = 73;

		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame1].x = 733; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame1].y = 1;
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame1].ancho = 73; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame1].alto = 73;

		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame2].x = 357; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame2].y = 1;
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame2].ancho = 73; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame2].alto = 73;

		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame3].x = 391; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame3].y = 1;
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame3].ancho = 73; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame3].alto = 73;

		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame4].x = 425; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame4].y = 1;
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame4].ancho = 73; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame4].alto = 73;

		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame5].x = 425; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame5].y = 1;
		miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame5].ancho = 73; miniEnemigo[i].FrameSpriteArray[miniEnemigo[i].idAnimacionIzquierda][Frame5].alto = 73;

		//Cargando Frames a nuestro arreglo del sprite
// -------- Animacion 1 Idle -------- //
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIdle][Frame0].x = 127; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIdle][Frame0].y = 91;
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIdle][Frame0].ancho = 16; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIdle][Frame0].alto = 16;

		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIdle][Frame1].x = 109; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIdle][Frame1].y = 91;
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIdle][Frame1].ancho = 16; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIdle][Frame1].alto = 16;

		// -------- Animacion 2 Game Over -------- //
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame0].x = 289; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame0].y = 1;
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame0].ancho = 32; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame0].alto = 32;

		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame1].x = 323; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame1].y = 1;
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame1].ancho = 32; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame1].alto = 32;

		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame2].x = 357; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame2].y = 1;
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame2].ancho = 32; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame2].alto = 32;

		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame3].x = 391; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame3].y = 1;
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame3].ancho = 32; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame3].alto = 32;

		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame4].x = 425; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame4].y = 1;
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame4].ancho = 32; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame4].alto = 32;

		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame5].x = 310; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame5].y = 140;
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame5].ancho = 3; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionGameOver][Frame5].alto = 8;

		// -------- Animacion 3 Izquierda -------- //
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame0].x = 289; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame0].y = 91;
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame0].ancho = 32; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame0].alto = 32;

		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame1].x = 323; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame1].y = 91;
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame1].ancho = 32; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame1].alto = 32;

		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame2].x = 357; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame2].y = 91;
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame2].ancho = 32; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame2].alto = 32;

		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame3].x = 91; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame3].y = 91;
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame3].ancho = 32; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame3].alto = 32;

		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame4].x = 425; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame4].y = 91;
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame4].ancho = 32; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame4].alto = 32;

		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame5].x = 425; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame5].y = 91;
		miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame5].ancho = 32; miniEnemigo2[i].FrameSpriteArray[miniEnemigo2[i].idAnimacionIzquierda][Frame5].alto = 32;
	}
	for (int i = 0; i < 3; i++)
	{
		bala[i].HojaSprite = gdipLoad(bala[i].BmpW);
		bala[i].XCurrentCoordDraw = miPersonaje.XCurrentCoordDraw + 24;
		bala[i].YCurrentCoordDraw = miPersonaje.YCurrentCoordDraw - 35;
		bala[i].HeightDraw = 3;
		bala[i].WeightDraw = 41;
		bala[i].FrameSpriteArray = new FrameArray * [bala[i].Animaciones];
		bala[i].FrameSpriteArray[bala[i].idAnimacionIdle] = new FrameArray[bala[i].FramesAnimacionIdle];

	// -------- Animacion bala[i] -------- //
	bala[i].FrameSpriteArray[bala[i].idAnimacionIdle][Frame0].x = 310; bala[i].FrameSpriteArray[bala[i].idAnimacionIdle][Frame0].y = 140;
	bala[i].FrameSpriteArray[bala[i].idAnimacionIdle][Frame0].ancho = 3; bala[i].FrameSpriteArray[bala[i].idAnimacionIdle][Frame0].alto = 8;

	bala[i].FrameSpriteArray[bala[i].idAnimacionIdle][Frame1].x = 313; bala[i].FrameSpriteArray[bala[i].idAnimacionIdle][Frame1].y = 140;
	bala[i].FrameSpriteArray[bala[i].idAnimacionIdle][Frame1].ancho = 3; bala[i].FrameSpriteArray[bala[i].idAnimacionIdle][Frame1].alto = 8;
	}


	//Definiendo las coordenadas iniciales en pantalla donde iniciaremos
	miPersonaje.XCurrentCoordDraw = 355;
	miPersonaje.YCurrentCoordDraw = 450;

	//Definiendo los tamaños de nuestro sprite para renderizarlo en la ventana
	miPersonaje.HeightDraw = 3;
	miPersonaje.WeightDraw = 41;

	//Definiendo las dimenciones en base al # de Animaciones
	miPersonaje.FrameSpriteArray = new FrameArray * [miPersonaje.Animaciones];

	//Definiendo la cantidad de Frames en base a cada Animacion
	miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionIdle] = new FrameArray[miPersonaje.FramesAnimacionIdle];
	miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver] = new FrameArray[miPersonaje.FramesAnimacionGameOver];



	//Cargando Frames a nuestro arreglo del sprite
	// -------- Animacion 1 Idle -------- //
	miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionIdle][Frame0].x = 109; miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionIdle][Frame0].y = 1;
	miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionIdle][Frame0].ancho = 16; miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionIdle][Frame0].alto = 16;

	// -------- Animacion 2 Game Over -------- //
	miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame0].x = 145; miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame0].y = 1;
	miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame0].ancho = 32; miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame0].alto = 32;

	miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame1].x = 179; miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame1].y = 1;
	miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame1].ancho = 32; miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame1].alto = 32;

	miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame2].x = 213; miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame2].y = 1;
	miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame2].ancho = 32; miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame2].alto = 32;

	miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame3].x = 247; miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame3].y = 1;
	miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame3].ancho = 32; miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame3].alto = 32;

	miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame4].x = 310; miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame4].y = 140;
	miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame4].ancho = 3; miPersonaje.FrameSpriteArray[miPersonaje.idAnimacionGameOver][Frame4].alto = 8;
}


/* Funcion principal. Encargada de hacer el redibujado en pantalla cada intervalo (o "Tick") del timer que se haya creado.
	@param hWnd. Manejador de la ventana.
	*/
void DibujaPixeles()
{
	if (pantallaInicial)
	{
		//Dibujamos el fondo
		TranScaleblt(ptrBufferPixelsWindow, (miStage.ImagenEscenario1.pixeles),
			0, 0,//Iniciamos a dibujar en la ventana en 0,0
			0, 0,//Indicamos cuales son las coordenadas para dibujar desde nuestra imagen; iniciamos en 0,0 desde nuestro escenario
			ANCHO_VENTANA, ALTO_VENTANA,//Definimos cuantos pixeles dibujaremos de nuestra imagen a la pantalla
			800, miStage.ImagenEscenario1.ancho,
			1, 1);//Si ponemos un numero mayor a 1 estaremos repitiendo 2 veces la linea de pixeles en X o en Y

	}
	else
	{
		/*if (mostrarPantallaDerrota) {
			TranScaleblt(ptrBufferPixelsWindow, (miStage.ImagenEscenario4.pixeles),
				0, 0,
				0, 0,
				ANCHO_VENTANA, ALTO_VENTANA,
				ANCHO_VENTANA, miStage.ImagenEscenario4.ancho,
				1, 1);

			TranScaleblt(ptrBufferPixelsWindow, miPersonaje.HojaSprite.pixeles,
				miPersonaje.XCurrentCoordDraw, miPersonaje.YCurrentCoordDraw,
				miPersonaje.FrameSpriteArray[GameOver][FrameActual].x,
				miPersonaje.FrameSpriteArray[GameOver][FrameActual].y,
				miPersonaje.FrameSpriteArray[GameOver][FrameActual].ancho,
				miPersonaje.FrameSpriteArray[GameOver][FrameActual].alto,
				ANCHO_VENTANA, miPersonaje.HojaSprite.ancho, 2, 2);

			return; // ? Evita que se siga dibujando el juego
		}*/
		TranScaleblt(ptrBufferPixelsWindow, (miStage.ImagenEscenarios[FrameActualEscenario].pixeles),
			0, 0,//Iniciamos a dibujar en la ventana en 0,0
			0, 0,//Indicamos cuales son las coordenadas para dibujar desde nuestra imagen; iniciamos en 0,0 desde nuestro escenario
			ANCHO_VENTANA, ALTO_VENTANA,//Definimos cuantos pixeles dibujaremos de nuestra imagen a la pantalla
			800, miStage.ImagenEscenarios[FrameActualEscenario].ancho,
			1, 1);//Si ponemos un numero mayor a 1 estaremos repitiendo 2 veces la linea de pixeles en X o en Y*/
		//Dibujamos a nuestro personaje
		TranScaleblt(ptrBufferPixelsWindow, (miPersonaje.HojaSprite.pixeles),
			miPersonaje.XCurrentCoordDraw, miPersonaje.YCurrentCoordDraw,
			miPersonaje.FrameSpriteArray[AnimacionActual][FrameActual].x, miPersonaje.FrameSpriteArray[AnimacionActual][FrameActual].y,
			miPersonaje.FrameSpriteArray[AnimacionActual][FrameActual].ancho, miPersonaje.FrameSpriteArray[AnimacionActual][FrameActual].alto,
			800, miPersonaje.HojaSprite.ancho, 4, 4);

		//Dibujamos la bala
		for (int i = 0; i < 3; i++)
		TranScaleblt(ptrBufferPixelsWindow, (bala[i].HojaSprite.pixeles),
			bala[i].XCurrentCoordDraw, bala[i].YCurrentCoordDraw,
			bala[i].FrameSpriteArray[AnimacionActualBala[i]][FrameActualBala[i]].x, bala[i].FrameSpriteArray[AnimacionActualBala[i]][FrameActualBala[i]].y,
			bala[i].FrameSpriteArray[AnimacionActualBala[i]][FrameActualBala[i]].ancho, bala[i].FrameSpriteArray[AnimacionActualBala[i]][FrameActualBala[i]].alto,
			800, bala[i].HojaSprite.ancho, 4, 4);

		for (int i = 0; i < 5; i++) {
			//TranScaleblt(ptrBufferPixelsWindow, (enemigo[i].HojaSprite.pixeles),
			//	enemigo[i].XCurrentCoordDraw, enemigo[i].YCurrentCoordDraw,
			//	enemigo[i].FrameSpriteArray[AnimacionActualEnemigo[i]][FrameEnemigo[i]].x, enemigo[i].FrameSpriteArray[AnimacionActualEnemigo[i]][FrameEnemigo[i]].y,
			//	enemigo[i].FrameSpriteArray[AnimacionActualEnemigo[i]][FrameEnemigo[i]].ancho, enemigo[i].FrameSpriteArray[AnimacionActualEnemigo[i]][FrameEnemigo[i]].alto,
			//	800, enemigo[i].HojaSprite.ancho, 4, 4);

			TranScaleblt(ptrBufferPixelsWindow, (miniEnemigo[i].HojaSprite.pixeles),
				miniEnemigo[i].XCurrentCoordDraw, miniEnemigo[i].YCurrentCoordDraw,
				miniEnemigo[i].FrameSpriteArray[AnimacionActualMiniEnemigo[i]][FrameMiniEnemigo[i]].x, miniEnemigo[i].FrameSpriteArray[AnimacionActualMiniEnemigo[i]][FrameMiniEnemigo[i]].y,
				miniEnemigo[i].FrameSpriteArray[AnimacionActualMiniEnemigo[i]][FrameMiniEnemigo[i]].ancho, miniEnemigo[i].FrameSpriteArray[AnimacionActualMiniEnemigo[i]][FrameMiniEnemigo[i]].alto,
				800, miniEnemigo[i].HojaSprite.ancho, 4, 4);

			TranScaleblt(ptrBufferPixelsWindow, (miniEnemigo2[i].HojaSprite.pixeles),
				miniEnemigo2[i].XCurrentCoordDraw, miniEnemigo2[i].YCurrentCoordDraw,
				miniEnemigo2[i].FrameSpriteArray[AnimacionActualMiniEnemigo2[i]][FrameMiniEnemigo2[i]].x, miniEnemigo2[i].FrameSpriteArray[AnimacionActualMiniEnemigo2[i]][FrameMiniEnemigo2[i]].y,
				miniEnemigo2[i].FrameSpriteArray[AnimacionActualMiniEnemigo2[i]][FrameMiniEnemigo2[i]].ancho, miniEnemigo2[i].FrameSpriteArray[AnimacionActualMiniEnemigo2[i]][FrameMiniEnemigo2[i]].alto,
				800, miniEnemigo2[i].HojaSprite.ancho, 4, 4);
		}
	}

}
void ActualizaAnimacion(HWND hWnd) {
	//Actualizar Personaje
	switch (AnimacionActual) {

	case Idle:
		if (Tick % Tick == 0 && FrameActual == 0)//125
		{
			DelayFrameAnimation++;
		}
		else if (Tick % Tick == 0 && FrameActual == 0)
		{
			DelayFrameAnimation += 3;
		}
		if (DelayFrameAnimation % 18 == 0)
		{
			FrameActual++;
			if (FrameActual > 0) FrameActual = 0;
		}
		break;

	case Death:
		FrameActual++;
		if (FrameActual > 4) FrameActual = 4;
		break;
	}

	//Actualizar Enemigo
	for (int i = 0; i < 5; i++) {
		switch (AnimacionActualEnemigo[i])
		{
		case Idle:
			if (Tick % Tick == 0 && FrameEnemigo[i] == 0)//125
			{
				DelayFrameAnimation++;
			}
			else if (Tick % Tick == 0 && FrameEnemigo[i] == 0)
			{
				DelayFrameAnimation += 3;
			}
			if (DelayFrameAnimation % 18 == 0)
			{
				FrameEnemigo[i]++;
				if (FrameEnemigo[i] > 1) FrameEnemigo[i] = 0;
			}
			break;

		case Death:
			if (FrameEnemigo[i] < 5) {
				DelayFrameAnimation++;
				if (DelayFrameAnimation % 8 == 0) {
					FrameEnemigo[i]++;
					if (FrameEnemigo[i] > 6) {
						FrameEnemigo[i] = 6; // Quedarse fijo en el frame 5
					}
				}
			}
			break;
		}

		switch (AnimacionActualMiniEnemigo[i])
		{
		case Idle:
			if (Tick % Tick == 0 && FrameMiniEnemigo[i] == 0)//125
			{
				DelayFrameAnimation++;
			}
			else if (Tick % Tick == 0 && FrameMiniEnemigo[i] == 0)
			{
				DelayFrameAnimation += 3;
			}
			if (DelayFrameAnimation % 18 == 0)
			{
				FrameMiniEnemigo[i]++;
				if (FrameMiniEnemigo[i] > 1) FrameMiniEnemigo[i] = 0;
			}
			break;

		case Death:
			if (FrameMiniEnemigo[i] < 5) {
				DelayFrameAnimation++;
				if (DelayFrameAnimation % 8 == 0) {
					FrameMiniEnemigo[i]++;
					if (FrameMiniEnemigo[i] > 6) {
						FrameMiniEnemigo[i] = 6; // Quedarse fijo en el frame 5
					}
				}
			}
			break;
		}

		switch (AnimacionActualMiniEnemigo2[i])
		{
		case Idle:
			if (Tick % Tick == 0 && FrameMiniEnemigo2[i] == 0)//125
			{
				DelayFrameAnimation++;
			}
			else if (Tick % Tick == 0 && FrameMiniEnemigo2[i] == 0)
			{
				DelayFrameAnimation += 3;
			}
			if (DelayFrameAnimation % 18 == 0)
			{
				FrameMiniEnemigo2[i]++;
				if (FrameMiniEnemigo2[i] > 1) FrameMiniEnemigo2[i] = 0;
			}
			break;

		case Death:
			if (FrameMiniEnemigo2[i] < 5) {
				DelayFrameAnimation++;
				if (DelayFrameAnimation % 8 == 0) {
					FrameMiniEnemigo2[i]++;
					if (FrameMiniEnemigo2[i] > 6) {
						FrameMiniEnemigo2[i] = 6; // Quedarse fijo en el frame 5
					}
				}
			}
			break;
		}
	}

	//Actualizar Bala
	for (int i = 0; i < 3; i++) {
		if (bala[i].YCurrentCoordDraw > 0 && bala[i].lanzada) {
			bala[i].YCurrentCoordDraw -= 20;
			if (bala[i].YCurrentCoordDraw < 0) {
				bala[i].lanzada = false;
				bala[i].XCurrentCoordDraw = miPersonaje.XCurrentCoordDraw + 24;
				bala[i].YCurrentCoordDraw = miPersonaje.YCurrentCoordDraw - 35;
				FrameActualBala[i] = 0;
			}
			else {
				//FrameActualBala[i]++;
				//if (FrameActualBala[i] > bala[i].FramesAnimacionIdle - 1) FrameActualBala[i] = 1;
				FrameActualBala[i]++;
				if (FrameActualBala[i] > 1) FrameActualBala[i] = 1;
			}
		}
		else if (bala[i].lanzada) {
			bala[i].lanzada = false;
			bala[i].XCurrentCoordDraw = miPersonaje.XCurrentCoordDraw + 24;
			bala[i].YCurrentCoordDraw = miPersonaje.YCurrentCoordDraw - 35;
			FrameActualBala[i] = 0;
		}
	}

	//Actualizar Escenario
	if (mostrarPantallaWinner) {
		//Cargar imagen de ganar
		TranScaleblt(ptrBufferPixelsWindow, (miStage.imagenWinner.pixeles),
			0, 0,//Iniciamos a dibujar en la ventana en 0,0
			0, 0,//Indicamos cuales son las coordenadas para dibujar desde nuestra imagen; iniciamos en 0,0 desde nuestro escenario
			ANCHO_VENTANA, ALTO_VENTANA,//Definimos cuantos pixeles dibujaremos de nuestra imagen a la pantalla
			800, miStage.imagenWinner.ancho,
			1, 1);//Si ponemos un numero mayor a 1 estaremos repitiendo 2 veces la linea de pixeles en X o en Y
		return;
	}
	else {
		FrameActualEscenario++;
		if (FrameActualEscenario > 14) FrameActualEscenario = 0;
	}


	InvalidateRect(hWnd, NULL, FALSE);
	UpdateWindow(hWnd);
}

void MainRender(HWND hWnd) 
{
	InicializarMiniEnemigos();
	ActualizaMiniEnemigos();
	InicializarMiniEnemigos2();
	ActualizaMiniEnemigos2();
	//DetectaColisionEnemigos();
	DetectaColisionMiniEnemigos();
	DetectaColisionMiniEnemigos2();
	LimpiarFondo(ptrBufferPixelsWindow, 0x00000000, (ANCHO_VENTANA * ALTO_VENTANA));
	KeysEvents();
	DibujaPixeles();
	ActualizaAnimacion(hWnd);
	contadorMiniEnemigos(hWnd);
}

void Frame(float deltatime) {

}
void KeysEvents()
{
	if (KEYS[input.Enter] && pantallaInicial == true)
	{
		pantallaInicial = false;
		Init();
	}
	if (KEYS[input.Escape] && pantallaInicial == true)
	{
		PostQuitMessage(0);
	}
	if (KEYS[input.Backspace])
	{
		pantallaInicial = true;
		ReproductorPausa();
		Init();
	}
	if (!pantallaInicial)
	{
		if (KEYS[input.W] || KEYS[input.Up])
		{

		}
		if (KEYS[input.D] || KEYS[input.Right])
		{
			if (miPersonaje.XCurrentCoordDraw < ANCHO_VENTANA - 100) miPersonaje.XCurrentCoordDraw += 20;
		}
		//else
		//{
		//	AnimacionActual = Idle;
		//	FrameActual = 0;
		//}
		if (KEYS[input.S] || KEYS[input.Down])
		{

		}
		if (KEYS[input.A] || KEYS[input.Left])
		{
			if (miPersonaje.XCurrentCoordDraw > 15) miPersonaje.XCurrentCoordDraw -= 20;
		}
		if (KEYS[input.Space]) {
			lanzarBala();
		}
	}
}
#pragma region LENS_CODE
/* Pinta el fondo de la ventana de acuerdo al color especificado.
	@param *ptrBuffer.	Puntero al area de memoria reservada para el proceso de dibujado.
	@param color.		Color expresado en formato hexadecimal.
	@param area.		Area de la ventana.
	*/
void LimpiarFondo(int *ptrBuffer, unsigned int colorFondo, int area) 
{
	__asm {
			mov edi, ptrBuffer
			mov ecx, area
			mov eax, colorFondo

			draw: 	
				mov [edi], eax
				add edi, BPP
			loop draw

			rep stosd
	}
}

/* Funcion que pinta una figura rectangular en pantalla.
	@param *ptrBuffer.	Puntero al area de memoria reservada para el dibujado.
	@param color.		Color de la figura expresado en formato hexadecimal.
	@param anchoWnd.	Ancho total de la ventana.
	@param altoWnd.		Alto total de la ventana.
	@param dmnFigura.	Especifica las dimensiones de la figura en relacion con la ventana.
	@param posFigura.	Posiciona la figura en la ventana.
	*/

void TranScaleblt(int* punteroDestino, int* punteroOrigen, int inicioXDestino, int inicioYDestino, int inicioXOrigen, int inicioYOrigen, int ancho, int alto, int anchodefondo, int anchodeorigen, int escalaX, int escalaY){
	//blt = block transfer, transferencia de bloque de imagen
	int bytesporlineafondo = anchodefondo * 4;
	int bytesporlineaorigen = anchodeorigen * 4;
	int bytesporlineaimagen = ancho * 4;

	__asm{

			mov edi, punteroDestino //movemos la direccion del bitmap a edi, para poder escribir en el
			//Conseguimos el pixel inicial donde empezaremos a dibujar
			mov eax, inicioYDestino
			mul bytesporlineafondo //inicioY * bytesporlineafondo, asi iniciamos en la linea donde queremos 
			mov ebx, eax //ebx contendra el resultado anterior
			mov eax, 4
			mul inicioXDestino //inicioX*4, para asi encontrar la columna donde queremos empezar a dibujar
			add eax, ebx //posicion de columna + posicion de linea
			add edi, eax //Sumamos el desplazamiento anterior al inicio de nuestra imagen para empezar a trabajar en la posicion deseada
			mov esi, punteroOrigen //movemos la direccion de la imagen a dibujar a esi, para poder escribir de ella
			//Conseguimos el pixel inicial DEL CUAL empezaremos a dibujar
			mov eax, inicioYOrigen
			mul bytesporlineaorigen //inicioY * bytesporlineaorigen, asi iniciamos en la linea donde queremos 
			mov ebx, eax //ebx contendra el resultado anterior
			mov eax, 4
			mul inicioXOrigen //inicioX*4, para asi encontrar la columnda de donde queremos empezar a leer
			add eax, ebx //posicion de columna + posicion de linea
			add esi, eax //Sumamos el desplazamiento anterior al inicio de nuestra imagen para empezar a trabajar en la posicion deseada
			mov eax, [esi]
			mov ecx, alto //movemos a ecx la cantidad de lineas que dibujaremos
			lazollenarY :
				push ecx
				mov ecx, escalaY
				escaladoY :
					push ecx //guardamos el valor anterior de ecx, porque lo reemplazaremos en un nuevo ciclo
					mov ecx, ancho //la cantidad de columnas que dibujaremos
					lazollenarX :
						//mueve un pixel de la direccion apuntada por esi a la apuntada por edi, e incrementa esi y edi por 4
						push ecx
						mov ecx, escalaX
						escaladoX :
							cmp eax, [esi]
							je nodibujar
							mov edx, [esi]
							mov[edi], edx
								nodibujar :
								add edi, 4
						loop escaladoX
						add esi, 4
						pop ecx
					loop lazollenarX
					add edi, bytesporlineafondo //le sumamos la cantidad de bytes de la linea del fondo para pasar a la siguiente linea
					push eax
					mov eax, bytesporlineaimagen
					mul escalaX
					sub edi, eax //y retrocedemos una cantidad igual al a su ancho para dibujar desde la posicion X inicial y que no quede escalonado
					pop eax
					sub esi, bytesporlineaimagen
					pop ecx
				loop escaladoY
			//Lo mismo para esi
			add esi, bytesporlineaorigen
			pop ecx //recuperamos el valor del contador del ciclo exterior
			loop lazollenarY
	}
}	
#pragma endregion

void ReproductorInicializaYReproduce() {
	Cancion[0].Nombre = "Inicio";
	Cancion[0].Dir = "Recursos/Galaga Theme.mp3";
	Cancion[1].Nombre = "Victoria";
	Cancion[1].Dir = "Recursos/Rebel Heart.mp3";
	Cancion[2].Nombre = "Derrota";
	Cancion[2].Dir = "Recursos/Mario.mp3";
	ifstream inputFile(Cancion[0].Dir.c_str());

	if (!inputFile.good()) 
		printf("No file found");
	else 
		player->OpenFile(Cancion[0].Dir.c_str(), sfAutodetect);
	player->SetMasterVolume(50, 50);// Sonido tipo estereo Left and Right - Volumen de 0 - 100
	player->Play();
}

void ReproductorCambiarCancionYReproduce(int NumeroCancionAeproducir) {
	player->Stop();
	ifstream inputFile(Cancion[NumeroCancionAeproducir].Dir.c_str());

	if (!inputFile.good())
		printf("No file found");
	else
		player->OpenFile(Cancion[NumeroCancionAeproducir].Dir.c_str(), sfAutodetect);
	player->Play();
}

void ReproductorPausa() {
	player->Pause();
	pausa = true;
}

void ReproductorReproduce() {
	if(pausa)
		player->Resume();
	else 
		player->Play();
	pausa = false;
}

void lanzarBala() {
	for (int i = 0; i < 3; i++) {
		if (!bala[i].lanzada) {
			bala[i].lanzada = true;
			FrameActualBala[i] = 0;
			bala[i].XCurrentCoordDraw = miPersonaje.XCurrentCoordDraw + 24;
			bala[i].YCurrentCoordDraw = miPersonaje.YCurrentCoordDraw - 35;
			break;
		}
	}

}

/*void DetectaColisionEnemigos() {
	// Caja de colisión fija para el personaje
	const int anchoColision = 30;
	const int altoColision = 60;
	int px[10];
	int py[10];

	for (int i = 0; i < 10; i++) {
		px[i] = bala[i].XCurrentCoordDraw;
		py[i] = bala[i].YCurrentCoordDraw;
	}

	for (int i = 0; i < 5; ++i) {
		if (!enemigo[i].activo) continue;

		// Posición y tamaño original del enemigo
		int ex = enemigo[i].XCurrentCoordDraw;
		int ey = enemigo[i].YCurrentCoordDraw;
		int ew = enemigo[i].WeightDraw;
		int eh = enemigo[i].HeightDraw;

		// Reducción de hitbox (opcional)
		int margenX = 12;
		int margenY = 20;

		int hitboxX = ex + margenX;
		int hitboxY = ey + margenY;
		int hitboxW = ew - 2 * margenX;
		int hitboxH = eh - 2 * margenY;

		// Detección de colisión con hitbox reducida
		for (int y = 0; y < 10; y++) {
			if (bala[y].lanzada) {
				if (px[y] + anchoColision > hitboxX && px[y] < hitboxX + hitboxW &&
					py[y] + altoColision > hitboxY && py[y] < hitboxY + hitboxH) {
					enemigo[i].activo = false;
					AnimacionActualEnemigo[i] = Death;
					bala[y].lanzada = false; // Desactivar la bala al impactar
					FrameActualBala[y] = 0; // Reiniciar el frame de la bala
					bala[y].XCurrentCoordDraw = miPersonaje.XCurrentCoordDraw + 24;
					bala[y].YCurrentCoordDraw = miPersonaje.YCurrentCoordDraw - 35;
				}
			}
		}
	}
}*/

void DetectaColisionMiniEnemigos() {
	// Caja de colisión fija para el personaje
	const int anchoColision = 30;
	const int altoColision = 60;
	int px[10];
	int py[10];

	for (int i = 0; i < 3; i++) {
		px[i] = bala[i].XCurrentCoordDraw;
		py[i] = bala[i].YCurrentCoordDraw;
	}

	for (int i = 0; i < 5; ++i) {
		if (!miniEnemigo[i].activo) continue;
		else {
			// Posición y tamaño original del enemigo
			int ex = miniEnemigo[i].XCurrentCoordDraw;
			int ey = miniEnemigo[i].YCurrentCoordDraw;
			int ew = miniEnemigo[i].WeightDraw;
			int eh = miniEnemigo[i].HeightDraw;

			// Reducción de hitbox (opcional)
			int margenX = 12;
			int margenY = 20;

			int hitboxX = ex + margenX;
			int hitboxY = ey + margenY;
			int hitboxW = ew - 2 * margenX;
			int hitboxH = eh - 2 * margenY;

			// Detección de colisión con hitbox reducida
			for (int y = 0; y < 3; y++) {
				if (bala[y].lanzada) {
					if (px[y] + anchoColision > hitboxX && px[y] < hitboxX + hitboxW &&
						py[y] + altoColision > hitboxY && py[y] < hitboxY + hitboxH) {
						AnimacionActualMiniEnemigo[i] = Death;
						miniEnemigo[i].activo = false;
						bala[y].lanzada = false; // Desactivar la bala al impactar
						FrameActualBala[y] = 0; // Reiniciar el frame de la bala
						bala[y].XCurrentCoordDraw = miPersonaje.XCurrentCoordDraw + 24;
						bala[y].YCurrentCoordDraw = miPersonaje.YCurrentCoordDraw - 35;
						if (!miniEnemigo[i].activo)
							puntuacion++; // Aumentar puntuación al eliminar al mini enemigo
					}
				}
			}
		}
		}

}

void DetectaColisionMiniEnemigos2() {
	// Caja de colisión fija para el personaje
	const int anchoColision = 30;
	const int altoColision = 60;
	int px[10];
	int py[10];

	for (int i = 0; i < 3; i++) {
		px[i] = bala[i].XCurrentCoordDraw;
		py[i] = bala[i].YCurrentCoordDraw;
	}

	for (int i = 0; i < 5; ++i) {
		if (!miniEnemigo2[i].activo) continue;
		else {
			// Posición y tamaño original del enemigo
			int ex = miniEnemigo2[i].XCurrentCoordDraw;
			int ey = miniEnemigo2[i].YCurrentCoordDraw;
			int ew = miniEnemigo2[i].WeightDraw;
			int eh = miniEnemigo2[i].HeightDraw;

			// Reducción de hitbox (opcional)
			int margenX = 12;
			int margenY = 20;

			int hitboxX = ex + margenX;
			int hitboxY = ey + margenY;
			int hitboxW = ew - 2 * margenX;
			int hitboxH = eh - 2 * margenY;

			// Detección de colisión con hitbox reducida
			for (int y = 0; y < 3; y++) {
				if (bala[y].lanzada) {
					if (px[y] + anchoColision > hitboxX && px[y] < hitboxX + hitboxW &&
						py[y] + altoColision > hitboxY && py[y] < hitboxY + hitboxH) {
						AnimacionActualMiniEnemigo2[i] = Death;
						miniEnemigo2[i].activo = false;
						bala[y].lanzada = false; // Desactivar la bala al impactar
						FrameActualBala[y] = 0; // Reiniciar el frame de la bala
						bala[y].XCurrentCoordDraw = miPersonaje.XCurrentCoordDraw + 24;
						bala[y].YCurrentCoordDraw = miPersonaje.YCurrentCoordDraw - 35;
						if (!miniEnemigo2[i].activo)
							puntuacion++; // Aumentar puntuación al eliminar al mini enemigo
						//mostrarPantallaWinner = true; // Mostrar pantalla de victoria al eliminar al mini enemigo
					}
				}
			}
		}
		}
}

void InicializarMiniEnemigos() {
	srand((unsigned int)time(NULL));
	//totalEnemigos = cantidad;

	for (int i = 0; i < 5; ++i) {
		miniEnemigo[i].direccion = (rand() % 3 == 0) ? 1 : -1;
		miniEnemigo[i].velocidad = 1 + rand() % 4;

		miniEnemigo[i].dy = (rand() % 3 == 0) ? 1 : -1;
		miniEnemigo[i].velocidadY = 1 + rand() % 4;

		miniEnemigo[i].activo = true;

	}
	miniEnemigo[2].dy = 7;
	miniEnemigo[2].velocidadY = 1 + rand() % 2;
}

void ActualizaMiniEnemigos() {
	for (int i = 0; i < 5; ++i) {
		if (!miniEnemigo[i].activo) continue;

		miniEnemigo[i].XCurrentCoordDraw += miniEnemigo[i].direccion * miniEnemigo[i].velocidad;

		// Rebotar horizontal
		if (miniEnemigo[i].XCurrentCoordDraw < 0 || miniEnemigo[i].XCurrentCoordDraw + miniEnemigo[i].WeightDraw > ANCHO_VENTANA - 100) {
			miniEnemigo[i].direccion *= -1;
		}

		miniEnemigo[i].YCurrentCoordDraw += miniEnemigo[i].dy * miniEnemigo[i].velocidadY;

		// Rebotar vertical
		if (miniEnemigo[i].YCurrentCoordDraw > 50 || miniEnemigo[i].YCurrentCoordDraw + miniEnemigo[i].HeightDraw > ALTO_VENTANA - 100) {
			miniEnemigo[i].dy *= -1;
			miniEnemigo[i].YCurrentCoordDraw += miniEnemigo[i].dy * miniEnemigo[i].velocidadY;
		}
	}
}

void InicializarMiniEnemigos2() {
	srand((unsigned int)time(NULL));
	//totalEnemigos = cantidad;

	for (int i = 0; i < 5; ++i) {
		miniEnemigo2[i].direccion = (rand() % 2 == 0) ? 1 : -1;
		miniEnemigo2[i].velocidad = 2 + rand() % 3;

		miniEnemigo2[i].dy = (rand() % 2 == 0) ? 1 : -1;
		miniEnemigo2[i].velocidadY = 1 + rand() % 3;

		miniEnemigo2[i].activo = true;
	}
}

void ActualizaMiniEnemigos2() {
	for (int i = 0; i < 5; ++i) {
		if (!miniEnemigo2[i].activo) continue;

		miniEnemigo2[i].XCurrentCoordDraw += miniEnemigo2[i].direccion * miniEnemigo2[i].velocidad;

		// Rebotar horizontal
		if (miniEnemigo2[i].XCurrentCoordDraw < 0 || miniEnemigo2[i].XCurrentCoordDraw + miniEnemigo2[i].WeightDraw > ANCHO_VENTANA) {
			miniEnemigo2[i].direccion *= -1;
		}

		miniEnemigo2[i].YCurrentCoordDraw += miniEnemigo2[i].dy * miniEnemigo2[i].velocidadY;

		// Rebotar vertical
		if (miniEnemigo2[i].YCurrentCoordDraw < 50 || miniEnemigo2[i].YCurrentCoordDraw + miniEnemigo2[i].HeightDraw > ALTO_VENTANA) {
			miniEnemigo2[i].dy *= -1;
			miniEnemigo2[i].YCurrentCoordDraw += miniEnemigo2[i].dy * miniEnemigo2[i].velocidadY;
		}
	}
}

void contadorMiniEnemigos(HWND hWnd) {
	if (puntuacion > 10) {
		//mostrarPantallaWinner = true;
	}
}