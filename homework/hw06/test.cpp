#ifndef __PROGTEST__
#include <cstring>
#include <cassert>
#include <cstdlib>
#include <cstdio>
#include <cstdint>
#include <cctype>
#include <cmath>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <list>
#include <algorithm>
#include <memory>
#include <functional>
#include <stdexcept>
#endif /* __PROGTEST__ */

class CCell
{
  public:
  virtual std::unique_ptr<CCell> clone() const = 0;
  virtual ~CCell() = default;
  virtual std::string printLine( size_t h , size_t w, size_t line) const = 0;
  virtual bool isEqual(const CCell & other) const = 0;
  size_t getHeight () const {return height;}
  size_t getWidth () const {return width;}
  bool operator==(const CCell & other){ return this->isEqual(other);}
  bool operator!= (const CCell & other) { return !(*this==other);}
  protected:
    size_t height = 0;
    size_t width = 0;
};

class CEmpty : public CCell
{
  public:
  CEmpty(): CCell() {}
  std::unique_ptr<CCell> clone () const override {  return std::make_unique<CEmpty>(*this); }
  std::string printLine (size_t h , size_t w, size_t l) const override { return std::string(w, ' '); }
  bool isEqual (const CCell & other) const override 
  {
      const CEmpty * o = dynamic_cast<const CEmpty*> (&other);
      return o != nullptr;
  }
};

class CText : public CCell
{
  public:
      enum  ALIGN 
      {
            ALIGN_LEFT,
            ALIGN_RIGHT,
      };
      CText(std::string txt, ALIGN align): align(align) 
      {
            text.emplace_back();
            size_t tmp = 0;
            width = 0;
            height = 1;
            for (char c : txt)
            {
                  if (c == '\n') 
                  {
                        text.emplace_back();
                        height ++;
                        tmp = 0;
                  }
                  else
                  {
                        tmp ++;
                        width = std::max(width, tmp);
                        text.back().push_back(c);
                  }
            }
      }
      std::unique_ptr<CCell> clone () const override { return std::make_unique<CText>(*this); }

      std::string printLine (size_t h , size_t w, size_t l) const override
      {
            if (l >= height) return std::string(w, ' ');
            size_t spaces = w - text[l].size();
            if (align == ALIGN_LEFT) return text[l] + std::string(spaces, ' ');
            else return std::string(spaces, ' ') + text[l];
      }

      void setText (std::string txt)
      {
            text.clear();
            text.emplace_back();
            size_t tmp = 0;
            width = 0;
            height = 1;
            for (char c : txt)
            {
                  if (c == '\n') 
                  {
                        text.emplace_back();
                        height ++;
                        tmp = 0;
                  }
                  else
                  {
                        tmp ++;
                        width = std::max(width, tmp);
                        text.back().push_back(c);
                  }
            }
      }
      bool isEqual(const CCell & other) const override 
      {
            const CText *o = dynamic_cast<const CText*>(&other);
            if (!o) return false;
            if (align != o->align || text.size() != o->text.size() || width != o->width || height != o->height) return false;
            for (size_t i = 0; i < text.size(); ++i)
                if (text[i].size() != o->text[i].size()) return false;
            for (size_t i = 0; i < text.size(); ++i)
                if (text[i] != o->text[i]) return false;
            return true;
      }
        
      private:
      std::vector<std::string> text;
      ALIGN align;
};

class CImage : public CCell
{
      public:
      CImage addRow (std::string row)
      {
        width = row.size();
        image.push_back(row);
        height ++;
        return *this;
      }
      std::unique_ptr<CCell> clone () const override { return std::make_unique<CImage>(*this); }
      std::string printLine(size_t h, size_t w, size_t l) const override 
      {
            size_t spaceU = (h > height ? (h - height) / 2 : 0);
            size_t spaceL = (w > width ? (w - width) / 2 : 0);
            size_t spaceR = (w > width ? w - width - spaceL : 0);
            if (l < spaceU || l >= spaceU + height) return std::string(w, ' ');
            const std::string &row = image[l - spaceU];
            return std::string(spaceL, ' ') + row + std::string(spaceR, ' ');
      }

      bool isEqual(const CCell & other) const override 
         {
            const CImage *o = dynamic_cast<const CImage*>(&other);
            if (!o) return false;
            if (height != o->height || width != o->width || image.size() != o->image.size()) return false;
            for (size_t i = 0; i < image.size(); ++i) 
            {
                if (image[i] != o->image[i]) return false;
            }
            return true;
        }
      private:
      std::vector<std::string> image;
};

class CTable 
{
      public:
      CTable (size_t h, size_t w) : Theight(h), Twidth(w) 
      {
            table.resize(h); 
            for (auto& row : table)  row.resize(w);
      }

      CTable(const CTable& other) : Theight(other.Theight), Twidth(other.Twidth)
      {
            table.resize(Theight);
            for (size_t r = 0; r < Theight; ++r) 
            {
                  table[r].resize(Twidth);
                  for (size_t c = 0; c < Twidth; ++c) 
                  {
                        if (other.table[r][c])
                        table[r][c] = other.table[r][c]->clone();
                  }
            }
      }

      CTable & operator=(const CTable & other)
      {
            if (this == &other) return *this;

            Theight = other.Theight;
            Twidth = other.Twidth;
            table.resize(Theight);
            for (size_t r = 0; r < Theight; ++r) 
            {
                  table[r].resize(Twidth);
                  for (size_t c = 0; c < Twidth; ++c) 
                  {
                        if (other.table[r][c]) table[r][c] = other.table[r][c]->clone();
                        else table[r][c].reset();
                  }
            }
            return *this;
      }

      bool operator==(const CTable& other) const 
      {
            if (this == &other) return true;
            if (Theight != other.Theight || Twidth != other.Twidth) return false;
            for (size_t r = 0; r < Theight; ++r) 
            {
                  for (size_t c = 0; c < Twidth; ++c) 
                  {
                        const auto &a = table[r][c];
                        const auto &b = other.table[r][c];
                        if (!a && !b) continue;
                        if (!a || !b) return false;
                        if (!a->isEqual(*b)) return false;
                  }
            }
            return true;
      }
      bool operator!=(const CTable & other) const { return !(*this == other);}
      void setCell (size_t h, size_t w, const CCell& cell ) { table[h][w] = std::move(cell.clone());}

      CCell& getCell (size_t h, size_t w)
      {
            if (!table[h][w]) table[h][w] = std::make_unique<CEmpty>();
            return *(table[h][w]);
      }

      const CCell& getCell(size_t h, size_t w) const
      {
            static CEmpty empty;
            if (table[h][w]) return *(table[h][w]);  
            return empty;
      }

      friend std::ostream& operator<< (std::ostream& os, const CTable& table) 
      {
            std::vector<size_t> maxWidth = table.computeWidth();
            std::vector<size_t> maxHeight = table.computeHeight();
            for (size_t row = 0; row < table.Theight; ++row)
            {
                  os << '+';
                  for (size_t col = 0; col < table.Twidth; ++col)
                  {
                        os << std::string(maxWidth[col], '-') << '+';
                  }
                  os << '\n';
                  for (size_t line = 0; line < maxHeight[row]; ++line)
                  {
                        os << '|';
                        for (size_t col = 0; col < table.Twidth; ++col)
                        {
                              if (table.table[row][col])
                              os << table.table[row][col]->printLine(maxHeight[row], maxWidth[col], line);
                              else { os << std::string(maxWidth[col], ' ');}
                              os << '|';
                  }
                  os << '\n';
              }
            }
            os << '+';
            for (size_t col = 0; col < table.Twidth; ++col)
            {
                  os << std::string(maxWidth[col], '-') << '+';
            }
            os  << '\n';
            return os;
      }


      private:
      std::vector<size_t> computeHeight () const
      {
            std::vector<size_t> maxHeight;
            maxHeight.resize(Theight);
            for (size_t r = 0; r < Theight; ++r) 
            {
                  maxHeight[r] = 0;
                  for (size_t c = 0; c < Twidth; ++c) 
                  {
                        if (table[r][c])
                        maxHeight[r] = std::max(maxHeight[r], table[r][c]->getHeight());
                  }
            }
            return maxHeight;
      }
      std::vector<size_t> computeWidth() const
      {
            std::vector<size_t> maxWidth;
            maxWidth.resize(Twidth);
            for (size_t c = 0; c < Twidth; ++c) 
            {
                  maxWidth[c] = 0;
                  for (size_t r = 0; r < Theight; ++r) 
                  {
                        if (table[r][c]) maxWidth[c] = std::max(maxWidth[c], table[r][c]->getWidth());
                  }
            }
            return maxWidth;
      }
      std::vector<std::vector<std::unique_ptr<CCell>>> table;
      size_t Theight;
      size_t Twidth;  
};

#ifndef __PROGTEST__
int main ()
{
  std::ostringstream oss;
  CEmpty();
  CText ( "Hello,\n"
      "Hello Kitty", CText::ALIGN_LEFT );
  CText ( "Lorem ipsum dolor sit amet", CText::ALIGN_LEFT );
  CImage image = CImage ()
        . addRow ( "###                   " )
        . addRow ( "#  #                  " )
        . addRow ( "#  # # ##   ###    ###" )
        . addRow ( "###  ##    #   #  #  #" )
        . addRow ( "#    #     #   #  #  #" )
        . addRow ( "#    #     #   #  #  #" )
        . addRow ( "#    #      ###    ###" )
        . addRow ( "                     #" )
        . addRow ( "                   ## " )
        . addRow ( "                      " )
        . addRow ( " #    ###   ###   #   " )
        . addRow ( "###  #   # #     ###  " )
        . addRow ( " #   #####  ###   #   " )
        . addRow ( " #   #         #  #   " )
        . addRow ( "  ##  ###   ###    ## " );
  CTable t0 ( 3, 2 );
  t0 . setCell ( 0, 0, CText ( "Hello,\n"
      "Hello Kitty", CText::ALIGN_LEFT ) );
  t0 . setCell ( 1, 0, CText ( "Lorem ipsum dolor sit amet", CText::ALIGN_LEFT ) );
  t0 . setCell ( 2, 0, CText ( "Bye,\n"
        "Hello Kitty", CText::ALIGN_RIGHT ) );
  t0 . setCell ( 1, 1, CImage ()
        . addRow ( "###                   " )
        . addRow ( "#  #                  " )
        . addRow ( "#  # # ##   ###    ###" )
        . addRow ( "###  ##    #   #  #  #" )
        . addRow ( "#    #     #   #  #  #" )
        . addRow ( "#    #     #   #  #  #" )
        . addRow ( "#    #      ###    ###" )
        . addRow ( "                     #" )
        . addRow ( "                   ## " )
        . addRow ( "                      " )
        . addRow ( " #    ###   ###   #   " )
        . addRow ( "###  #   # #     ###  " )
        . addRow ( " #   #####  ###   #   " )
        . addRow ( " #   #         #  #   " )
        . addRow ( "  ##  ###   ###    ## " ) );
  t0 . setCell ( 2, 1, CEmpty () );
  oss . str ("");
  oss . clear ();
  oss << t0;
  
  assert ( oss . str () ==
        "+--------------------------+----------------------+\n"
        "|Hello,                    |                      |\n"
        "|Hello Kitty               |                      |\n"
        "+--------------------------+----------------------+\n"
        "|Lorem ipsum dolor sit amet|###                   |\n"
        "|                          |#  #                  |\n"
        "|                          |#  # # ##   ###    ###|\n"
        "|                          |###  ##    #   #  #  #|\n"
        "|                          |#    #     #   #  #  #|\n"
        "|                          |#    #     #   #  #  #|\n"
        "|                          |#    #      ###    ###|\n"
        "|                          |                     #|\n"
        "|                          |                   ## |\n"
        "|                          |                      |\n"
        "|                          | #    ###   ###   #   |\n"
        "|                          |###  #   # #     ###  |\n"
        "|                          | #   #####  ###   #   |\n"
        "|                          | #   #         #  #   |\n"
        "|                          |  ##  ###   ###    ## |\n"
        "+--------------------------+----------------------+\n"
        "|                      Bye,|                      |\n"
        "|               Hello Kitty|                      |\n"
        "+--------------------------+----------------------+\n" );
      
  t0 . setCell ( 0, 1, t0 . getCell ( 1, 1 ) );
  t0 . setCell ( 2, 1, CImage ()
        . addRow ( "*****   *      *  *      ******* ******  *" )
        . addRow ( "*    *  *      *  *      *            *  *" )
        . addRow ( "*    *  *      *  *      *           *   *" )
        . addRow ( "*    *  *      *  *      *****      *    *" )
        . addRow ( "****    *      *  *      *         *     *" )
        . addRow ( "*  *    *      *  *      *        *       " )
        . addRow ( "*   *   *      *  *      *       *       *" )
        . addRow ( "*    *    *****   ****** ******* ******  *" ) );
  dynamic_cast<CText &> ( t0 . getCell ( 1, 0 ) ) . setText ( "Lorem ipsum dolor sit amet,\n"
        "consectetur adipiscing\n"
        "elit. Curabitur scelerisque\n"
        "lorem vitae lectus cursus,\n"
        "vitae porta ante placerat. Class aptent taciti\n"
        "sociosqu ad litora\n"
        "torquent per\n"
        "conubia nostra,\n"
        "per inceptos himenaeos.\n"
        "\n"
        "Donec tincidunt augue\n"
        "sit amet metus\n"
        "pretium volutpat.\n"
        "Donec faucibus,\n"
        "ante sit amet\n"
        "luctus posuere,\n"
        "mauris tellus" );
  oss . str ("");
  oss . clear ();
  oss << t0;
  assert ( oss . str () ==
        "+----------------------------------------------+------------------------------------------+\n"
        "|Hello,                                        |          ###                             |\n"
        "|Hello Kitty                                   |          #  #                            |\n"
        "|                                              |          #  # # ##   ###    ###          |\n"
        "|                                              |          ###  ##    #   #  #  #          |\n"
        "|                                              |          #    #     #   #  #  #          |\n"
        "|                                              |          #    #     #   #  #  #          |\n"
        "|                                              |          #    #      ###    ###          |\n"
        "|                                              |                               #          |\n"
        "|                                              |                             ##           |\n"
        "|                                              |                                          |\n"
        "|                                              |           #    ###   ###   #             |\n"
        "|                                              |          ###  #   # #     ###            |\n"
        "|                                              |           #   #####  ###   #             |\n"
        "|                                              |           #   #         #  #             |\n"
        "|                                              |            ##  ###   ###    ##           |\n"
        "+----------------------------------------------+------------------------------------------+\n"
        "|Lorem ipsum dolor sit amet,                   |                                          |\n"
        "|consectetur adipiscing                        |          ###                             |\n"
        "|elit. Curabitur scelerisque                   |          #  #                            |\n"
        "|lorem vitae lectus cursus,                    |          #  # # ##   ###    ###          |\n"
        "|vitae porta ante placerat. Class aptent taciti|          ###  ##    #   #  #  #          |\n"
        "|sociosqu ad litora                            |          #    #     #   #  #  #          |\n"
        "|torquent per                                  |          #    #     #   #  #  #          |\n"
        "|conubia nostra,                               |          #    #      ###    ###          |\n"
        "|per inceptos himenaeos.                       |                               #          |\n"
        "|                                              |                             ##           |\n"
        "|Donec tincidunt augue                         |                                          |\n"
        "|sit amet metus                                |           #    ###   ###   #             |\n"
        "|pretium volutpat.                             |          ###  #   # #     ###            |\n"
        "|Donec faucibus,                               |           #   #####  ###   #             |\n"
        "|ante sit amet                                 |           #   #         #  #             |\n"
        "|luctus posuere,                               |            ##  ###   ###    ##           |\n"
        "|mauris tellus                                 |                                          |\n"
        "+----------------------------------------------+------------------------------------------+\n"
        "|                                          Bye,|*****   *      *  *      ******* ******  *|\n"
        "|                                   Hello Kitty|*    *  *      *  *      *            *  *|\n"
        "|                                              |*    *  *      *  *      *           *   *|\n"
        "|                                              |*    *  *      *  *      *****      *    *|\n"
        "|                                              |****    *      *  *      *         *     *|\n"
        "|                                              |*  *    *      *  *      *        *       |\n"
        "|                                              |*   *   *      *  *      *       *       *|\n"
        "|                                              |*    *    *****   ****** ******* ******  *|\n"
        "+----------------------------------------------+------------------------------------------+\n" );
  CTable t1 ( t0 );
  t1 . setCell ( 1, 0, CEmpty () );
  t1 . setCell ( 1, 1, CEmpty () );
  oss . str ("");
  oss . clear ();
  oss << t0;
  assert ( oss . str () ==
        "+----------------------------------------------+------------------------------------------+\n"
        "|Hello,                                        |          ###                             |\n"
        "|Hello Kitty                                   |          #  #                            |\n"
        "|                                              |          #  # # ##   ###    ###          |\n"
        "|                                              |          ###  ##    #   #  #  #          |\n"
        "|                                              |          #    #     #   #  #  #          |\n"
        "|                                              |          #    #     #   #  #  #          |\n"
        "|                                              |          #    #      ###    ###          |\n"
        "|                                              |                               #          |\n"
        "|                                              |                             ##           |\n"
        "|                                              |                                          |\n"
        "|                                              |           #    ###   ###   #             |\n"
        "|                                              |          ###  #   # #     ###            |\n"
        "|                                              |           #   #####  ###   #             |\n"
        "|                                              |           #   #         #  #             |\n"
        "|                                              |            ##  ###   ###    ##           |\n"
        "+----------------------------------------------+------------------------------------------+\n"
        "|Lorem ipsum dolor sit amet,                   |                                          |\n"
        "|consectetur adipiscing                        |          ###                             |\n"
        "|elit. Curabitur scelerisque                   |          #  #                            |\n"
        "|lorem vitae lectus cursus,                    |          #  # # ##   ###    ###          |\n"
        "|vitae porta ante placerat. Class aptent taciti|          ###  ##    #   #  #  #          |\n"
        "|sociosqu ad litora                            |          #    #     #   #  #  #          |\n"
        "|torquent per                                  |          #    #     #   #  #  #          |\n"
        "|conubia nostra,                               |          #    #      ###    ###          |\n"
        "|per inceptos himenaeos.                       |                               #          |\n"
        "|                                              |                             ##           |\n"
        "|Donec tincidunt augue                         |                                          |\n"
        "|sit amet metus                                |           #    ###   ###   #             |\n"
        "|pretium volutpat.                             |          ###  #   # #     ###            |\n"
        "|Donec faucibus,                               |           #   #####  ###   #             |\n"
        "|ante sit amet                                 |           #   #         #  #             |\n"
        "|luctus posuere,                               |            ##  ###   ###    ##           |\n"
        "|mauris tellus                                 |                                          |\n"
        "+----------------------------------------------+------------------------------------------+\n"
        "|                                          Bye,|*****   *      *  *      ******* ******  *|\n"
        "|                                   Hello Kitty|*    *  *      *  *      *            *  *|\n"
        "|                                              |*    *  *      *  *      *           *   *|\n"
        "|                                              |*    *  *      *  *      *****      *    *|\n"
        "|                                              |****    *      *  *      *         *     *|\n"
        "|                                              |*  *    *      *  *      *        *       |\n"
        "|                                              |*   *   *      *  *      *       *       *|\n"
        "|                                              |*    *    *****   ****** ******* ******  *|\n"
        "+----------------------------------------------+------------------------------------------+\n" );
  oss . str ("");
  oss . clear ();
  oss << t1;
  assert ( oss . str () ==
        "+-----------+------------------------------------------+\n"
        "|Hello,     |          ###                             |\n"
        "|Hello Kitty|          #  #                            |\n"
        "|           |          #  # # ##   ###    ###          |\n"
        "|           |          ###  ##    #   #  #  #          |\n"
        "|           |          #    #     #   #  #  #          |\n"
        "|           |          #    #     #   #  #  #          |\n"
        "|           |          #    #      ###    ###          |\n"
        "|           |                               #          |\n"
        "|           |                             ##           |\n"
        "|           |                                          |\n"
        "|           |           #    ###   ###   #             |\n"
        "|           |          ###  #   # #     ###            |\n"
        "|           |           #   #####  ###   #             |\n"
        "|           |           #   #         #  #             |\n"
        "|           |            ##  ###   ###    ##           |\n"
        "+-----------+------------------------------------------+\n"
        "+-----------+------------------------------------------+\n"
        "|       Bye,|*****   *      *  *      ******* ******  *|\n"
        "|Hello Kitty|*    *  *      *  *      *            *  *|\n"
        "|           |*    *  *      *  *      *           *   *|\n"
        "|           |*    *  *      *  *      *****      *    *|\n"
        "|           |****    *      *  *      *         *     *|\n"
        "|           |*  *    *      *  *      *        *       |\n"
        "|           |*   *   *      *  *      *       *       *|\n"
        "|           |*    *    *****   ****** ******* ******  *|\n"
        "+-----------+------------------------------------------+\n" );
  t1 = t0;
  t1 . setCell ( 0, 0, CEmpty () );
  t1 . setCell ( 1, 1, CImage ()
        . addRow ( "  ********                    " )
        . addRow ( " **********                   " )
        . addRow ( "**        **                  " )
        . addRow ( "**             **        **   " )
        . addRow ( "**             **        **   " )
        . addRow ( "***         ********  ********" )
        . addRow ( "****        ********  ********" )
        . addRow ( "****           **        **   " )
        . addRow ( "****           **        **   " )
        . addRow ( "****      **                  " )
        . addRow ( " **********                   " )
        . addRow ( "  ********                    " ) );
  oss . str ("");
  oss . clear ();
  oss << t0;
  assert ( oss . str () ==
        "+----------------------------------------------+------------------------------------------+\n"
        "|Hello,                                        |          ###                             |\n"
        "|Hello Kitty                                   |          #  #                            |\n"
        "|                                              |          #  # # ##   ###    ###          |\n"
        "|                                              |          ###  ##    #   #  #  #          |\n"
        "|                                              |          #    #     #   #  #  #          |\n"
        "|                                              |          #    #     #   #  #  #          |\n"
        "|                                              |          #    #      ###    ###          |\n"
        "|                                              |                               #          |\n"
        "|                                              |                             ##           |\n"
        "|                                              |                                          |\n"
        "|                                              |           #    ###   ###   #             |\n"
        "|                                              |          ###  #   # #     ###            |\n"
        "|                                              |           #   #####  ###   #             |\n"
        "|                                              |           #   #         #  #             |\n"
        "|                                              |            ##  ###   ###    ##           |\n"
        "+----------------------------------------------+------------------------------------------+\n"
        "|Lorem ipsum dolor sit amet,                   |                                          |\n"
        "|consectetur adipiscing                        |          ###                             |\n"
        "|elit. Curabitur scelerisque                   |          #  #                            |\n"
        "|lorem vitae lectus cursus,                    |          #  # # ##   ###    ###          |\n"
        "|vitae porta ante placerat. Class aptent taciti|          ###  ##    #   #  #  #          |\n"
        "|sociosqu ad litora                            |          #    #     #   #  #  #          |\n"
        "|torquent per                                  |          #    #     #   #  #  #          |\n"
        "|conubia nostra,                               |          #    #      ###    ###          |\n"
        "|per inceptos himenaeos.                       |                               #          |\n"
        "|                                              |                             ##           |\n"
        "|Donec tincidunt augue                         |                                          |\n"
        "|sit amet metus                                |           #    ###   ###   #             |\n"
        "|pretium volutpat.                             |          ###  #   # #     ###            |\n"
        "|Donec faucibus,                               |           #   #####  ###   #             |\n"
        "|ante sit amet                                 |           #   #         #  #             |\n"
        "|luctus posuere,                               |            ##  ###   ###    ##           |\n"
        "|mauris tellus                                 |                                          |\n"
        "+----------------------------------------------+------------------------------------------+\n"
        "|                                          Bye,|*****   *      *  *      ******* ******  *|\n"
        "|                                   Hello Kitty|*    *  *      *  *      *            *  *|\n"
        "|                                              |*    *  *      *  *      *           *   *|\n"
        "|                                              |*    *  *      *  *      *****      *    *|\n"
        "|                                              |****    *      *  *      *         *     *|\n"
        "|                                              |*  *    *      *  *      *        *       |\n"
        "|                                              |*   *   *      *  *      *       *       *|\n"
        "|                                              |*    *    *****   ****** ******* ******  *|\n"
        "+----------------------------------------------+------------------------------------------+\n" );
  oss . str ("");
  oss . clear ();
  oss << t1;
  assert ( oss . str () ==
        "+----------------------------------------------+------------------------------------------+\n"
        "|                                              |          ###                             |\n"
        "|                                              |          #  #                            |\n"
        "|                                              |          #  # # ##   ###    ###          |\n"
        "|                                              |          ###  ##    #   #  #  #          |\n"
        "|                                              |          #    #     #   #  #  #          |\n"
        "|                                              |          #    #     #   #  #  #          |\n"
        "|                                              |          #    #      ###    ###          |\n"
        "|                                              |                               #          |\n"
        "|                                              |                             ##           |\n"
        "|                                              |                                          |\n"
        "|                                              |           #    ###   ###   #             |\n"
        "|                                              |          ###  #   # #     ###            |\n"
        "|                                              |           #   #####  ###   #             |\n"
        "|                                              |           #   #         #  #             |\n"
        "|                                              |            ##  ###   ###    ##           |\n"
        "+----------------------------------------------+------------------------------------------+\n"
        "|Lorem ipsum dolor sit amet,                   |                                          |\n"
        "|consectetur adipiscing                        |                                          |\n"
        "|elit. Curabitur scelerisque                   |        ********                          |\n"
        "|lorem vitae lectus cursus,                    |       **********                         |\n"
        "|vitae porta ante placerat. Class aptent taciti|      **        **                        |\n"
        "|sociosqu ad litora                            |      **             **        **         |\n"
        "|torquent per                                  |      **             **        **         |\n"
        "|conubia nostra,                               |      ***         ********  ********      |\n"
        "|per inceptos himenaeos.                       |      ****        ********  ********      |\n"
        "|                                              |      ****           **        **         |\n"
        "|Donec tincidunt augue                         |      ****           **        **         |\n"
        "|sit amet metus                                |      ****      **                        |\n"
        "|pretium volutpat.                             |       **********                         |\n"
        "|Donec faucibus,                               |        ********                          |\n"
        "|ante sit amet                                 |                                          |\n"
        "|luctus posuere,                               |                                          |\n"
        "|mauris tellus                                 |                                          |\n"
        "+----------------------------------------------+------------------------------------------+\n"
        "|                                          Bye,|*****   *      *  *      ******* ******  *|\n"
        "|                                   Hello Kitty|*    *  *      *  *      *            *  *|\n"
        "|                                              |*    *  *      *  *      *           *   *|\n"
        "|                                              |*    *  *      *  *      *****      *    *|\n"
        "|                                              |****    *      *  *      *         *     *|\n"
        "|                                              |*  *    *      *  *      *        *       |\n"
        "|                                              |*   *   *      *  *      *       *       *|\n"
        "|                                              |*    *    *****   ****** ******* ******  *|\n"
        "+----------------------------------------------+------------------------------------------+\n" );
  assert ( t0 != t1 );
  assert ( !( t0 == t1 ) );
  assert ( t0 . getCell ( 1, 1 ) == t0 . getCell ( 0, 1 ) );
  assert ( ! ( t0 . getCell ( 1, 1 ) != t0 . getCell ( 0, 1 ) ) );
  assert ( t0 . getCell ( 0, 0 ) != t0 . getCell ( 0, 1 ) );
  assert ( ! ( t0 . getCell ( 0, 0 ) == t0 . getCell ( 0, 1 ) ) );

  return EXIT_SUCCESS;
}
#endif /* __PROGTEST__ */
