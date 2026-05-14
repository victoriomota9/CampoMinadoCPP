#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <SFML/Graphics.hpp>

using namespace std;
#define TAMANHO 20
#define MINAS 72
#define PIXEL 32

int tabuleiroBackEnd[TAMANHO][TAMANHO];
char tabuleiroFrontEnd[TAMANHO][TAMANHO];

void inicializarJogo();                                                                                  // cria a matriz e coloca as bombas em lugares aleatorios
bool revelar(int i, int j);                                                                              // se clicou em um lugar de boa, retorna true, se clicou em bomba retorna falso, se clicou em vazia faz a chamada recursiva para vasculhar
bool checarVitoria();                                                                                    // verifica se o numero quadrados nao marcados são iguais ao numero de bombas
void imprimirTabuleiro();                                                                                // imprime tabuleiro se quiser jogar com texto
void telaFimDeJogo(sf::RenderWindow &window, sf::Font &fonte, std::string mensagem, sf::Color corTexto); // tela de fim de jogo, se perde ou ganha
void bandeirar(int i, int j);                                                                            // marca uma posicao que tu acha que tem bomba

int main()
{

    /*
    bool jogando = true;
    while (jogando)
    {
        imprimirTabuleiro();
        int linha, coluna;
        cout << "Escolha a linha e a coluna para revelar (ex: 6 7)" << endl;
        cin >> linha >> coluna;

        jogando = revelar(linha, coluna);
        if (!jogando)
        {
            imprimirTabuleiro();
            cout << "BOOOM!!! Voce pisou em uma MINA! GAMEOVER" << endl;
            break;
        }
        if (checarVitoria())
        {
            imprimirTabuleiro();
            cout << "PARABENS VOCE GANHOU" << endl;
            break;
        }
    }
    */

    inicializarJogo();
    bool jogando = true;
    sf::RenderWindow window(sf::VideoMode(PIXEL * TAMANHO, PIXEL * TAMANHO), "Campo Minado");
    sf::Font fonte;
    if (!fonte.loadFromFile("fonte.ttf"))
    {
        std::cout << "Erro ao carregar a fonte!" << std::endl;
        return -1; // Para o jogo se a fonte não for encontrada
    }

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            if (event.type == sf::Event::MouseButtonPressed)
            {
                int col = event.mouseButton.x / PIXEL;
                int lin = event.mouseButton.y / PIXEL;
                if (event.mouseButton.button == sf::Mouse::Left)
                {
                    jogando = revelar(lin, col);
                }
                if (event.mouseButton.button == sf::Mouse::Right)
                {
                    bandeirar(lin, col);
                }
            }
        }
        window.clear(sf::Color::White);
        for (int i = 0; i < TAMANHO; i++)
        {
            for (int j = 0; j < TAMANHO; j++)
            {
                sf::RectangleShape celula(sf::Vector2f(PIXEL - 2, PIXEL - 2));
                celula.setPosition(j * PIXEL, i * PIXEL);

                if (tabuleiroFrontEnd[i][j] == '#')
                {
                    celula.setFillColor(sf::Color(150, 150, 150));
                }
                if (tabuleiroFrontEnd[i][j] == ' ')
                {
                    celula.setFillColor(sf::Color(230, 230, 230));
                }

                window.draw(celula);

                if (tabuleiroFrontEnd[i][j] == '*')
                {
                    celula.setFillColor(sf::Color(255, 0, 0));
                    window.draw(celula);
                    sf::CircleShape bomba(10, 30);
                    bomba.setFillColor(sf::Color::Black);
                    bomba.setPosition(j * PIXEL + 5, i * PIXEL + 5);
                    window.draw(bomba);
                }

                if (tabuleiroFrontEnd[i][j] == '%')
                {
                    celula.setFillColor(sf::Color(150, 150, 150));
                    window.draw(celula);
                    sf::CircleShape bandeira(7, 30);
                    bandeira.setFillColor(sf::Color::Red);
                    bandeira.setPosition(j * PIXEL + 8, i * PIXEL + 8);
                    window.draw(bandeira);
                }
                if (tabuleiroFrontEnd[i][j] != '#' && tabuleiroFrontEnd[i][j] != ' ' && tabuleiroFrontEnd[i][j] != '*' && tabuleiroFrontEnd[i][j] != '%')
                {
                    celula.setFillColor(sf::Color(230, 230, 230));
                    window.draw(celula);
                    sf::Text texto;
                    texto.setFont(fonte);
                    std::string letra = std::string(1, tabuleiroFrontEnd[i][j]);
                    texto.setString(letra);
                    texto.setCharacterSize(20);
                    if (letra == "1")
                    {
                        texto.setFillColor(sf::Color::Blue);
                    }
                    else if (letra == "2")
                    {
                        texto.setFillColor(sf::Color::Green);
                    }
                    else if (letra == "3")
                    {
                        texto.setFillColor(sf::Color::Red);
                    }
                    else if (letra == "4")
                    {
                        texto.setFillColor(sf::Color::Yellow);
                    }
                    else
                    {
                        texto.setFillColor(sf::Color(0, 0, 0));
                    }

                    texto.setPosition(j * PIXEL + 8, i * PIXEL + 2);

                    window.draw(texto);
                }
            }
        }
        window.display();
        if (!jogando)
        {
            telaFimDeJogo(window, fonte, "BOOOM!!! VOCE PERDEU!", sf::Color::Black);
            inicializarJogo();
            jogando = 1;
        }
        if (checarVitoria())
        {
            telaFimDeJogo(window, fonte, "PARABENS!!! VOCE VENCEU!", sf::Color::Black);
            inicializarJogo();
        }
    }
    return 0;
}

// Implementação dos Métodos

void inicializarJogo()
{
    for (int i = 0; i < TAMANHO; i++)
    {
        for (int j = 0; j < TAMANHO; j++)
        {
            tabuleiroBackEnd[i][j] = 0;
            tabuleiroFrontEnd[i][j] = '#';
        }
    }

    int minasPreenchidas = 0;
    srand(time(0));
    while (minasPreenchidas < MINAS)
    {
        int l = rand() % TAMANHO;
        int c = rand() % TAMANHO;
        tabuleiroBackEnd[l][c] = -1;
        minasPreenchidas++;
    }
    for (int i = 0; i < TAMANHO; i++)
    {
        for (int j = 0; j < TAMANHO; j++)
        {
            if (tabuleiroBackEnd[i][j] == -1)
            {
                continue;
            }
            int contagem = 0;
            for (int dl = -1; dl <= 1; dl++)
            {
                for (int dc = -1; dc <= 1; dc++)
                {
                    int vizinhoL = i + dl;
                    int vizinhoC = j + dc;
                    if (vizinhoL >= 0 && vizinhoL < TAMANHO && vizinhoC >= 0 && vizinhoC < TAMANHO && tabuleiroBackEnd[vizinhoL][vizinhoC] == -1)
                    {
                        contagem++;
                    }
                }
            }
            tabuleiroBackEnd[i][j] = contagem;
        }
    }
}
bool revelar(int i, int j)
{
    if (i < 0 || i >= TAMANHO || j < 0 || j >= TAMANHO || tabuleiroFrontEnd[i][j] != '#')
    {
        return true;
    }
    if (tabuleiroBackEnd[i][j] == -1)
    {
        for (int k = 0; k < TAMANHO; k++)
        {
            for (int m = 0; m < TAMANHO; m++)
            {
                if (tabuleiroBackEnd[k][m] == -1)
                {
                    tabuleiroFrontEnd[k][m] = '*';
                }
            }
        }
        return false;
    }
    if (tabuleiroBackEnd[i][j] > 0)
    {
        tabuleiroFrontEnd[i][j] = '0' + tabuleiroBackEnd[i][j];
        return true;
    }
    tabuleiroFrontEnd[i][j] = ' ';
    for (int dl = -1; dl <= 1; dl++)
    {
        for (int dc = -1; dc <= 1; dc++)
        {
            if (dl != 0 || dc != 0)
            {
                revelar(i + dl, j + dc);
            }
        }
    }
    return true;
}
void imprimirTabuleiro()
{
    for (int i = 0; i < TAMANHO; i++)
    {
        if (i < 10)
        {
            cout << "0";
            cout << i << "|";
        }
        else
        {
            cout << i << "|";
        }

        for (int j = 0; j < TAMANHO; j++)
        {
            std::cout << tabuleiroFrontEnd[i][j] << "  ";
        }
        std::cout << "\n";
        std::cout << "\n";
    }
    std::cout << endl;
}

bool checarVitoria()
{
    int minas = 0;
    for (int i = 0; i < TAMANHO; i++)
    {
        for (int j = 0; j < TAMANHO; j++)
        {
            if (tabuleiroFrontEnd[i][j] == '#' || tabuleiroFrontEnd[i][j] == '%')
            {
                minas++;
            }
        }
    }
    return minas == MINAS;
}
void bandeirar(int i, int j)
{
    if (i >= 0 && i < TAMANHO && j >= 0 && j < TAMANHO && (tabuleiroFrontEnd[i][j] == '#' || tabuleiroFrontEnd[i][j] == '%'))
    {
        if (tabuleiroFrontEnd[i][j] == '#')
        {
            tabuleiroFrontEnd[i][j] = '%';
        }
        else
        {
            tabuleiroFrontEnd[i][j] = '#';
        }
    }
}
void telaFimDeJogo(sf::RenderWindow &window, sf::Font &fonte, std::string mensagem, sf::Color corTexto)
{
    // 1. Cria um retângulo preto semi-transparente para escurecer o fundo
    sf::RectangleShape overlay(sf::Vector2f(PIXEL * TAMANHO, PIXEL * TAMANHO));
    overlay.setFillColor(sf::Color(0, 0, 0, 150)); // O 150 é a transparência (Alpha)

    // 2. Cria o texto principal (Ganhou ou Perdeu)
    sf::Text texto;
    texto.setFont(fonte);
    texto.setString(mensagem);
    texto.setCharacterSize(40);
    texto.setFillColor(corTexto);
    texto.setStyle(sf::Text::Bold);

    // Centraliza o texto na tela
    sf::FloatRect textRect = texto.getLocalBounds();
    texto.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
    texto.setPosition(PIXEL * TAMANHO / 2.0f, PIXEL * TAMANHO / 2.0f - 20);

    // 3. Cria um subtítulo para ensinar o jogador a recomeçar
    sf::Text subtitulo;
    subtitulo.setFont(fonte);
    subtitulo.setString("Pressione qualquer tecla ou clique para recomecar");
    subtitulo.setCharacterSize(15);
    subtitulo.setFillColor(sf::Color::White);

    sf::FloatRect subRect = subtitulo.getLocalBounds();
    subtitulo.setOrigin(subRect.left + subRect.width / 2.0f, subRect.top + subRect.height / 2.0f);
    subtitulo.setPosition(PIXEL * TAMANHO / 2.0f, PIXEL * TAMANHO / 2.0f + 30);

    // 4. Desenha tudo POR CIMA do tabuleiro atual
    window.draw(overlay);
    window.draw(texto);
    window.draw(subtitulo);
    window.display();

    // 5. Mini "Game Loop" que pausa o jogo até o usuário clicar em algo
    bool esperando = true;
    while (window.isOpen() && esperando)
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            // Se apertar um botão do mouse ou do teclado, sai do loop
            if (event.type == sf::Event::MouseButtonPressed || event.type == sf::Event::KeyPressed)
            {
                esperando = false;
            }
        }
    }
}
