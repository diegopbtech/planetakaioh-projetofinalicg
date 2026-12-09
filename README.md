# Projeto final - O planeta do senhor Kaioh - Representação 3D
UFPB - Centro de Informática<br>
Disciplina de Introdução à Computação Gráfica - Professor Davi Santos<p>
Equipe: <br>
- Diego Araújo dos Santos - Matricula: 20220024992<br>
- Iandro Cosmo da Silva - Matricula: 20220024295<br>
- João Victor Silva Santos Falcão - Matricula: 20220130387<p>

## O que o código faz

O programa mostra em 3D o planetinha do Senhor Kaioh (Dragon Ball), feito com OpenGL 2.1 e GLUT em C++.
O planeta é uma esfera verde com grama, uma estrada branca em volta, duas casas em forma de domo e várias árvores. Ele fica meio inclinado e flutuando em cima de um mar de nuvens amarelas, com o céu rosa.

Enquanto o programa roda:
- Um carrinho fica dando voltas na estrada e as rodas dele giram
- O sol fica girando em volta do planeta, então o lado iluminado vai mudando
- As nuvens ficam subindo e descendo como ondas

Teclas de funcionamento do programa:
- Arrastar o mouse com o botão esquerdo: Gira a câmera em volta do planeta
- Seta para cima / Seta para baixo: Aproxima e afasta a câmera
- c: Liga e desliga o passeio da câmera por uma curva de Bezier
- t: Liga e desliga a textura de grama
- z: Liga e desliga o z-buffer

## Imagem do programa

<img width="1035" height="809" alt="Planeta do Senhor Kaioh" src="https://github.com/user-attachments/assets/c6853cec-7a61-4f30-9ecd-0f6bc08b753f" />

## Instruções de como compilar e executar

Precisamos do compilador g++ e do freeglut.

No Windows a gente usou o MSYS2. No terminal MSYS2 MINGW64 instala o freeglut com:

    pacman -S mingw-w64-x86_64-freeglut

Depois é só abrir o terminal na pasta e compilar manualmente com:

    g++ planeta_kaio.cpp -o planeta_kaio.exe -lfreeglut -lglu32 -lopengl32
    
Feito isso, o executável "planeta_kaio.exe" estará pronto na pasta da origem do código. Porém, possa ser que não execute, caso isso aconteça, deve copiar o libfreeglut.dll da pasta "C:\msys64\mingw64\bin" para dentro da pasta do projeto. Após isso, o executável do programa pode ser executado.

No Linux (precisa do freeglut3-dev):

    g++ planeta_kaio.cpp -o planeta_kaio -lGL -lGLU -lglut
    ./planeta_kaio

## Principais problemas encontrados

- No começo a gente fez os domos das casas com superfície de Bezier (glMap2f), mas o topo ficava com a iluminação errada, porque ali os pontos de controle ficam todos no mesmo lugar e as normais saem estranhas. Trocamos por uma esfera meio enterrada no planeta (Desativando o z-buffer dá pra perceber isso).
- A estrada colada na esfera ficava piscando (z-fighting). Resolvemos deixando a estrada um pouco acima da superfície.
- A borda do mar de nuvens aparecia no meio da tela. Aumentamos bastante o tamanho da malha e o far do gluPerspective para a borda ficar mais alta.
- Para colocar as casas, as árvores e o carro em pé em cima da esfera demoramos para acertar as rotações. No fim ficou uma função (naSuperficie) que gira pela longitude e pela latitude e depois sobe até a superfície.

## O que pode ser melhorado

- De longe, o mar de nuvens acaba formando umas faixas serrilhadas e meio artificiais no horizonte. Poderíamos estudar algo para melhorar isso.
- Os objetos na cena ainda não projetam sombra no chão, o que tira um pouco da noção de profundidade.
- Os domos de Bézier ficaram com algumas deformações nas pontas por conta da distribuição dos pontos de controle.
- Por enquanto o carro apenas dá voltas em velocidade constante, sem interação pelo teclado.
- As paredes estão só com cor sólida, sem as listras características da casa original do desenho.

## Elementos de cada atividade prática

Aula 01 (Introdução ao OpenGL): A estrada é desenhada com GL_QUAD_STRIP e a porta e as janelas das casas com GL_POLYGON. O programa usa double buffer (glutSwapBuffers) e o mouse para mexer na cena.

Aula 02 (Visualização 3D): A câmera usa gluLookAt e gluPerspective. Também tem hierarquia de transformações com glPushMatrix e glPopMatrix: o planeta inclinado leva junto as casas, as árvores e o carro, e o carro leva junto as rodas (parecido com o braço do robô).

Aula 03 (Visibilidade): O z-buffer esconde o que está atrás do planeta. Com a tecla 'z' dá para desligar e ver as árvores do outro lado aparecendo por cima. A estrada fica um pouco acima da esfera para não dar z-fighting.

Aula 04 (Iluminação e sombreamento): O sol é uma luz posicional (GL_LIGHT0) que gira em volta do planeta. A luz tem componente ambiente rosada para o lado escuro ficar com a cor do céu.

Aula 05 (Texturas): O planeta e a copa das árvores têm uma textura de grama gerada no código, com 'mipmap' para não ficar serrilhado de longe. A tecla 't' liga e desliga.

Aula 06 (Curvas paramétricas): A câmera pode fazer um passeio em volta do planeta seguindo 4 curvas de Bezier cúbicas emendadas (o último ponto de uma é o primeiro da próxima).

## O que cada integrante fez

Optamos por desenvolver o projeto de forma incremental e sequencial: começamos pela estrutura base da cena e iluminação, passamos para a modelagem dos objetos e animações no planeta, e finalizamos com texturas e recursos avançados de câmera. Assim, cada integrante trabalhou sobre uma versão já funcional do código, evitando conflitos.

- João Victor Falcão: Criou a janela base, o planeta, a iluminação e a animação do sol, além de implementar os controles manuais da câmera.
- Diego Araújo: Modelou e posicionou os elementos do cenário (estrada, casas e árvores) e implementou a animação do carro percorrendo a pista.
- Iandro Cosmo: Aplicou a textura da grama no planeta, criou o mar de nuvens em movimento e desenvolveu o passeio automático da câmera utilizando curvas de Bézier.

Também fizemos juntos o README e a apresentação.
