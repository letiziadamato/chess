#include <SFML/Graphics.hpp>
#include <ctime>
#include <vector>
#include "Connector.hpp"
using namespace sf;

int size = 56;
Vector2f offset(28,28);

std::vector<Sprite> f; //figures
std::string position="";

int board[8][8] =
    {-1,-2,-3,-4,-5,-3,-2,-1,
     -6,-6,-6,-6,-6,-6,-6,-6,
      0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0, 0, 0, 0,
      6, 6, 6, 6, 6, 6, 6, 6,
      1, 2, 3, 4, 5, 3, 2, 1};

std::string toChessNote(Vector2f p)
{
  std::string s = "";
  s += char(p.x/size+97);
  s += char(7-p.y/size+49);
  return s;
}

Vector2f toCoord(char a,char b)
{
   int x = int(a) - 97;
   int y = 7-int(b)+49;
   return Vector2f(x*size,y*size);
}

void move(std::string str)
{
    Vector2f oldPos = toCoord(str[0],str[1]);
    Vector2f newPos = toCoord(str[2],str[3]);

    for(size_t i=0;i<f.size();i++)
     if (f[i].getPosition()==newPos) f[i].setPosition(Vector2f(-100,-100));

    for(size_t i=0;i<f.size();i++)
     if (f[i].getPosition()==oldPos) f[i].setPosition(newPos);

    //castling       //if the king didn't move
    if (str=="e1g1") if (position.find("e1")==std::string::npos) move("h1f1");
    if (str=="e8g8") if (position.find("e8")==std::string::npos) move("h8f8");
    if (str=="e1c1") if (position.find("e1")==std::string::npos) move("a1d1");
    if (str=="e8c8") if (position.find("e8")==std::string::npos) move("a8d8");
}

void loadPosition()
{
    int k=0;
    for(int i=0;i<8;i++)
    for(int j=0;j<8;j++)
     {
       int n = board[i][j];
       if (!n) continue;
       int x = abs(n)-1;
       int y = n>0?1:0;
       f[k].setTextureRect( IntRect({size*x,size*y},{size,size}) );
       f[k].setPosition(Vector2f(size*j,size*i));
       k++;
     }

    for(size_t i=0;i<position.length();i+=5)
      move(position.substr(i,4));
}


int main()
{
    RenderWindow window(VideoMode({504u, 504u}), "The Chess! (press SPACE)");

    ConnectToEngine("stockfish");

    Texture t1,t2;
    (void)t1.loadFromFile("images/figures.png");
    (void)t2.loadFromFile("images/board.png");

    for(int i=0;i<32;i++) f.emplace_back(t1);
    Sprite sBoard(t2);

    loadPosition();

    bool isMove=false;
    float dx=0, dy=0;
    Vector2f oldPos,newPos;
    std::string str;
    int n=0;

    while (window.isOpen())
    {
        Vector2i pos = Mouse::getPosition(window) - Vector2i(offset);

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<Event::Closed>())
                window.close();

            ////move back//////
            if (const auto* key = event->getIf<Event::KeyPressed>())
                if (key->code == Keyboard::Key::Backspace)
                { if (position.length()>6) position.erase(position.length()-6,5); loadPosition();}

            /////drag and drop///////
            if (const auto* mb = event->getIf<Event::MouseButtonPressed>())
                if (mb->button == Mouse::Button::Left)
                  for(size_t i=0;i<f.size();i++)
                  if (f[i].getGlobalBounds().contains(Vector2f(pos)))
                      {
                       isMove=true; n=(int)i;
                       dx=pos.x - f[i].getPosition().x;
                       dy=pos.y - f[i].getPosition().y;
                       oldPos  =  f[i].getPosition();
                      }

             if (const auto* mbr = event->getIf<Event::MouseButtonReleased>())
                if (mbr->button == Mouse::Button::Left)
                 {
                  isMove=false;
                  Vector2f p = f[n].getPosition() + Vector2f(size/2,size/2);
                  newPos = Vector2f( size*int(p.x/size), size*int(p.y/size) );
                  str = toChessNote(oldPos)+toChessNote(newPos);
                  move(str);
                  if (oldPos!=newPos) position+=str+" ";
                  f[n].setPosition(newPos);
                 }
        }

       //comp move
       if (Keyboard::isKeyPressed(Keyboard::Key::Space))
       {
         str =  getNextMove(position);

         oldPos = toCoord(str[0],str[1]);
         newPos = toCoord(str[2],str[3]);

         for(size_t i=0;i<f.size();i++) if (f[i].getPosition()==oldPos) n=(int)i;

         /////animation///////
         for(int k=0;k<50;k++)
          {
            Vector2f p = newPos - oldPos;
            f[n].move(Vector2f(p.x/50, p.y/50));
            window.draw(sBoard);
            for(size_t i=0;i<f.size();i++) f[i].move(offset);
            for(size_t i=0;i<f.size();i++) window.draw(f[i]); window.draw(f[n]);
            for(size_t i=0;i<f.size();i++) f[i].move(-offset);
            window.display();
          }

        move(str);  position+=str+" ";
        f[n].setPosition(newPos);
        }

        if (isMove) f[n].setPosition(Vector2f(pos.x-dx,pos.y-dy));

    ////// draw  ///////
    window.clear();
    window.draw(sBoard);
    for(size_t i=0;i<f.size();i++) f[i].move(offset);
    for(size_t i=0;i<f.size();i++) window.draw(f[i]); window.draw(f[n]);
    for(size_t i=0;i<f.size();i++) f[i].move(-offset);
    window.display();
    }

    CloseConnection();

    return 0;
}
