#ifndef __PROGTEST__
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <cstring>
#include <iostream>
#include <sstream>
#endif /* __PROGTEST__ */



struct address
{
  address() : Street(nullptr), City(nullptr) {Date[0] = '\0';}
  address (const char *date, const char *street, const char *city)
  {
    strcpy(Date,date);
    Street = new char [strlen(street) + 1];
    strcpy(Street, street);
    City = new char [strlen(city) + 1];
    strcpy(City, city);
  }

  address(const address &other)
  {
    strcpy(Date, other.Date);
    Street = new char[strlen(other.Street) + 1];
    strcpy(Street, other.Street);

    City = new char[strlen(other.City) + 1];
    strcpy(City, other.City);
  }

  address(address && other)
  {
    strcpy(Date, other.Date);
    
    Street = other.Street;
    other.Street = nullptr;
    City = other.City;
    other.City = nullptr;
  }

  address &operator=(const address &other)
  {
    if (this == &other) return *this;

    delete[] Street;
    delete[] City;

    strcpy(Date, other.Date);

    Street = new char[strlen(other.Street) + 1];
    strcpy(Street, other.Street);

    City = new char[strlen(other.City) + 1];
    strcpy(City, other.City);

    return *this;
  }

  address & operator = (address && other)
  {
    if (this == &other) return *this;
    delete[] Street;
    delete[] City;
    strcpy(Date, other.Date);
    Street = other.Street;
    other.Street = nullptr;
    City = other.City;
    other.City = nullptr;
    return *this;
  }

  ~address ()
  {
    if (Street) delete [] Street;
    if (City) delete [] City;
  }
  char Date[12];
  char * Street;
  char * City;
};


struct person 
{
  person () : Name(nullptr), Surname(nullptr), 
  addresses(nullptr), Psize(0), Pcapacity(0)
  {
    strcpy(ID, "");
  }
  person (const char *id, const char *name, 
          const char *surname, const char *city, 
          const char *street, const char * date)
  {
    strcpy(ID,id);
    Name = new char[strlen(name) + 1];
    strcpy(Name, name);
    Surname = new char[strlen(surname) + 1];
    strcpy(Surname, surname);
    Psize = 1;
    Pcapacity = 5;
    addresses = new address [Pcapacity];
    addresses[0] = address(date, street, city);
  }

  person (person && other)
  {
    strcpy(ID, other.ID);
    Name = other.Name;
    other.Name = nullptr;
    Surname = other.Surname;
    other.Surname = nullptr;
    Psize = other.Psize;
    Pcapacity = other.Pcapacity;
    addresses = other.addresses;
    other.addresses = nullptr;
  }

  person& operator= (person && other)
  {
    if (this == &other) return *this;
    delete [] Name;
    delete [] Surname;
    delete [] addresses;
    Psize = other.Psize;
    Pcapacity = other.Pcapacity;
    strcpy(ID, other.ID);
    Name = other.Name;
    other.Name = nullptr;
    Surname =  other.Surname;
    other.Surname = nullptr;
    addresses = other.addresses;
    other.addresses = nullptr;
    return *this;
  }



  person(const person &other)
  {
    strcpy(ID, other.ID);
    Name = new char[strlen(other.Name) + 1];
    strcpy(Name, other.Name);
    Surname = new char[strlen(other.Surname) + 1];
    strcpy(Surname, other.Surname);
    Psize = other.Psize;
    Pcapacity = other.Pcapacity;
    addresses = new address[Pcapacity];
    for (long i = 0; i < Psize; i++) addresses[i] = other.addresses[i];  
    }

  person& operator= (const person & other)
  {
    if (this == &other) return *this;
    delete [] Name;
    delete [] Surname;
    delete [] addresses;
    Psize = other.Psize;
    Pcapacity = other.Pcapacity;
    strcpy(ID, other.ID);
    Name = new char[strlen(other.Name) + 1];
    strcpy(Name, other.Name);
    Surname = new char[strlen(other.Surname) + 1];
    strcpy(Surname, other.Surname);
    addresses = new address [Pcapacity];
    for (long i = 0; i < Psize; i++) addresses[i] = other.addresses[i];
    return *this;
  }
  ~person ()
  {
    if (Name) delete [] Name;
    if (Surname) delete [] Surname;
    delete [] addresses;
  }
        
    char ID[12] ;
    char *Name;
    char *Surname;
    address * addresses;
    long Psize = 0;
    long Pcapacity = 5;
  
};


int lowerBound (person * array, const int & size, const char * target)
{
  if (size == 0) return 0;
  int mid;
  int low = 0;
  int high = size - 1;

  while (low < high)
  {
    mid = low + (high - low) / 2;
    if ( strcmp(target , array[mid].ID) <= 0 ) high = mid;
    else low = mid + 1;
  }

  if(low < size && strcmp(array[low].ID , target) < 0) low++;
  return low;
}

int lowerBound (const address * array, const int & size, const char * target)
{
  if (size == 0) return 0;
  int mid;
  int low = 0;
  int high = size - 1;

  while (low < high)
  {
    mid = low + (high - low) / 2;
    if ( strcmp(target , array[mid].Date) <= 0 ) high = mid;
    else low = mid + 1;
  }

  if(low < size && strcmp(array[low].Date , target) < 0) low++;
  return low;
}



class CRegister
{
  public:
    CRegister () : size(0), capacity (5)
    {
      sPtr = new int (1);
      array = new person [capacity];
    }

    CRegister (const CRegister & other) : sPtr(other.sPtr), 
    array(other.array), size(other.size), capacity (other.capacity)
    {
      (*sPtr)++;
    }
    
    CRegister& operator= (CRegister other)
    {
      if (this == &other) return *this;
      if (--(*sPtr) == 0)
      {
        delete []array;
        delete sPtr;
      }
      sPtr = other.sPtr;
      (*sPtr) ++;
      array = other.array;
      size = other.size;
      capacity = other.capacity;
      return *this;
    }

    ~CRegister ()
    {
      if (--(*sPtr) == 0) 
      {
        delete sPtr;
        delete [] array;
      }
    }
    bool add       ( const char     id[],
                     const char     name[],
                     const char     surname[],
                     const char     date[],
                     const char     street[],
                     const char     city[] )
    {
      int personIndex = lowerBound(array, size, id);
      if (personIndex < size && strcmp(array[personIndex].ID, id) == 0) return false;
      deepCopy();
      if (size == capacity)
      {
        capacity *=2;
        person * tmp = new person [capacity];
        for (int i = 0; i < size ; i++)
        {
          tmp[i] = std::move(array[i]);
        }
        delete[] array;
        array = tmp;
      }
      
      
      for (int i = size; i > personIndex; i--)
      {
        array[i] = std::move(array[i-1]);
      }
      array[personIndex] = person(id, name, surname, city, street, date);
      size ++;
      return true;
    }

    bool resettle  ( const char     id[],
                     const char     date[],
                     const char     street[],
                     const char     city[] )
    {
      int personIndex = lowerBound(array, size, id);
      if (personIndex >= size || strcmp(array[personIndex].ID, id) != 0) return false;
      deepCopy();
      person &wanted = array[personIndex];
      int AddressIndex = lowerBound(wanted.addresses, wanted.Psize, date);
      if (AddressIndex < wanted.Psize && strcmp(wanted.addresses[AddressIndex].Date , date) == 0) return false;
      
      if(wanted.Psize == wanted.Pcapacity)
      {
        wanted.Pcapacity *= 2;
        address * tmp = new address [wanted.Pcapacity];
        for (int i = 0 ; i < wanted.Psize; i++) tmp[i] = std::move(wanted.addresses[i]);
        delete [] wanted.addresses;
        wanted.addresses = tmp;
      }
      for (int i = wanted.Psize; i > AddressIndex; i--)
      {
        wanted.addresses[i] = std::move(wanted.addresses[i-1]);
      }
      wanted.addresses[AddressIndex] = address(date, street, city);
      wanted.Psize ++;
      return true;
    }

    bool print     ( std::ostream & os,
                     const char     id[] ) const
    {
      int personIndex = lowerBound(array, size, id);
      if (personIndex >= size || strcmp(array[personIndex].ID, id) != 0) return false;
      os << array[personIndex].ID << " " << array[personIndex].Name << " " << array[personIndex].Surname << std::endl;
      const person & wanted = array[personIndex];
      for (int i = 0; i < wanted.Psize ; i++)
      {
        os  << wanted.addresses[i].Date << " " << wanted.addresses[i].Street << " " << wanted.addresses[i].City << std::endl;
      }
      return true;
    }
  private:
    void deepCopy()
    {
      if((*sPtr) == 1 ) return;
      (*sPtr) --;
      sPtr = new int (1);
      person * tmp = new person[capacity];
      for (long i = 0; i < size; i++) tmp[i] = array[i];
      array = tmp;
      return;
    }
    int * sPtr;
    person * array;
    long size;
    long capacity;
};

#ifndef __PROGTEST__
int main ()
{
  char   lID[12], lDate[12], lName[50], lSurname[50], lStreet[50], lCity[50];
  std::ostringstream oss;
  CRegister  a;
  assert ( a . add ( "123456/7890", "John", "Smith", "2000-01-01", "Main street", "Seattle" ) == true );
  assert ( a . add ( "987654/3210", "Freddy", "Kruger", "2001-02-03", "Elm street", "Sacramento" ) == true );
  assert ( a . resettle ( "123456/7890", "2003-05-12", "Elm street", "Atlanta" ) == true );
  assert ( a . resettle ( "123456/7890", "2002-12-05", "Sunset boulevard", "Los Angeles" ) == true );
  oss . str ( "" );
  assert ( a . print ( oss, "123456/7890" ) == true );
  assert ( ! strcmp ( oss . str () . c_str (), R"###(123456/7890 John Smith
2000-01-01 Main street Seattle
2002-12-05 Sunset boulevard Los Angeles
2003-05-12 Elm street Atlanta
)###" ) );
  oss . str ( "" );
  assert ( a . print ( oss, "987654/3210" ) == true );
  assert ( ! strcmp ( oss . str () . c_str (), R"###(987654/3210 Freddy Kruger
2001-02-03 Elm street Sacramento
)###" ) );
  CRegister b ( a );
  assert ( b . resettle ( "987654/3210", "2008-04-12", "Elm street", "Cinccinati" ) == true );
  assert ( a . resettle ( "987654/3210", "2007-02-11", "Elm street", "Indianapolis" ) == true );
  oss . str ( "" );
  assert ( a . print ( oss, "987654/3210" ) == true );
  assert ( ! strcmp ( oss . str () . c_str (), R"###(987654/3210 Freddy Kruger
2001-02-03 Elm street Sacramento
2007-02-11 Elm street Indianapolis
)###" ) );
  oss . str ( "" );
  assert ( b . print ( oss, "987654/3210" ) == true );
  assert ( ! strcmp ( oss . str () . c_str (), R"###(987654/3210 Freddy Kruger
2001-02-03 Elm street Sacramento
2008-04-12 Elm street Cinccinati
)###" ) );
  a = b;
  assert ( a . resettle ( "987654/3210", "2011-05-05", "Elm street", "Salt Lake City" ) == true );
  oss . str ( "" );
  assert ( a . print ( oss, "987654/3210" ) == true );
  assert ( ! strcmp ( oss . str () . c_str (), R"###(987654/3210 Freddy Kruger
2001-02-03 Elm street Sacramento
2008-04-12 Elm street Cinccinati
2011-05-05 Elm street Salt Lake City
)###" ) );
  oss . str ( "" );
  assert ( b . print ( oss, "987654/3210" ) == true );
  assert ( ! strcmp ( oss . str () . c_str (), R"###(987654/3210 Freddy Kruger
2001-02-03 Elm street Sacramento
2008-04-12 Elm street Cinccinati
)###" ) );
  assert ( b . add ( "987654/3210", "Joe", "Lee", "2010-03-17", "Abbey road", "London" ) == false );
  assert ( a . resettle ( "987654/3210", "2001-02-03", "Second street", "Milwaukee" ) == false );
  oss . str ( "" );
  assert ( a . print ( oss, "666666/6666" ) == false );


 
  CRegister  c;
  strncpy ( lID, "123456/7890", sizeof ( lID ) );
  strncpy ( lName, "John", sizeof ( lName ) );
  strncpy ( lSurname, "Smith", sizeof ( lSurname ) );
  strncpy ( lDate, "2000-01-01", sizeof ( lDate) );
  strncpy ( lStreet, "Main street", sizeof ( lStreet ) );
  strncpy ( lCity, "Seattle", sizeof ( lCity ) );
  assert (  c . add ( lID, lName, lSurname, lDate, lStreet, lCity ) == true );
  strncpy ( lID, "987654/3210", sizeof ( lID ) );
  strncpy ( lName, "Freddy", sizeof ( lName ) );
  strncpy ( lSurname, "Kruger", sizeof ( lSurname ) );
  strncpy ( lDate, "2001-02-03", sizeof ( lDate) );
  strncpy ( lStreet, "Elm street", sizeof ( lStreet ) );
  strncpy ( lCity, "Sacramento", sizeof ( lCity ) );
  assert (  c . add ( lID, lName, lSurname, lDate, lStreet, lCity ) == true );
  strncpy ( lID, "123456/7890", sizeof ( lID ) );
  strncpy ( lDate, "2003-05-12", sizeof ( lDate) );
  strncpy ( lStreet, "Elm street", sizeof ( lStreet ) );
  strncpy ( lCity, "Atlanta", sizeof ( lCity ) );
  assert ( c . resettle ( lID, lDate, lStreet, lCity ) == true );
  strncpy ( lID, "123456/7890", sizeof ( lID ) );
  strncpy ( lDate, "2002-12-05", sizeof ( lDate) );
  strncpy ( lStreet, "Sunset boulevard", sizeof ( lStreet ) );
  strncpy ( lCity, "Los Angeles", sizeof ( lCity ) );
  assert ( c . resettle ( lID, lDate, lStreet, lCity ) == true );
  oss . str ( "" );
  assert ( c . print ( oss, "123456/7890" ) == true );
  assert ( ! strcmp ( oss . str () . c_str (), R"###(123456/7890 John Smith
2000-01-01 Main street Seattle
2002-12-05 Sunset boulevard Los Angeles
2003-05-12 Elm street Atlanta
)###" ) );

  return EXIT_SUCCESS;
}
#endif /* __PROGTEST__ */
