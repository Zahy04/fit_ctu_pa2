#ifndef __PROGTEST__
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cassert>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <memory>
#include <compare>
#include <functional>
#include <stdexcept>
#include <algorithm>
#endif /* __PROGTEST__ */

struct person
    {
      std::string name;
      std::string addres;
      std::string account;
      long income = 0;
      long expense = 0;
      person (std::string p_name, 
              std::string p_addres, 
              std::string p_account) : 
              name (p_name), 
              addres (p_addres), 
              account (p_account) {}
    };


class CIterator
{
  public:
    CIterator(const std::vector<person> * db, size_t s) : database(db), index(0), size(s) {}
    bool                atEnd   () const
    {
      return index >= size;
    }
    void                next    ()
    {
      if(index < size) index ++;
    }
    const std::string & name    () const
    {
      return database->at(index).name;
    }
    const std::string & addr    () const
    {
      return database->at(index).addres;
    }
    const std::string & account () const
    {
      return database->at(index).account;
    }
  private:
  const std::vector<person> * database;
  size_t index;
  size_t size;

};





bool comparePeople(const person & first, const person & second)
{     
  if (first.name < second.name) return true;
  else if (first.name == second.name && first.addres < second.addres) return true;
  return false;
}

bool compareAccount(const person & first, const person & second)
{     
  return first.account < second.account;
}
    

class CTaxRegister
{
  public:
    bool      birth      ( const std::string    & name,
                           const std::string    & addr,
                           const std::string    & account )
    {
      person baby(name, addr, account);
      auto it1 = std::lower_bound(database.begin(), database.end(), baby, comparePeople );
      if (it1 != database.end()  && it1->name == name && it1->addres == addr) return false;
      auto it2 = std::lower_bound(accounts.begin(), accounts.end(), baby, compareAccount );
      if (it2 != accounts.end() && it2->account == account) return false;
      database.insert(it1, baby);
      accounts.insert(it2, baby);
      return true;
    }
    bool      death      ( const std::string    & name,
                           const std::string    & addr )
    {
      person man(name, addr, "");
      auto it = std::lower_bound(database.begin(), database.end(), man, comparePeople );
      if(it == database.end() || it->name != name || it->addres != addr ) return false;
      person wanted = *it;
      auto it2 = std::lower_bound(accounts.begin(), accounts.end(), wanted, compareAccount );
      accounts.erase(it2);
      database.erase(it);
      return true;
    }
    bool      income     ( const std::string    & account,
                           int                    amount )
    {
      person man("", "", account);
      auto it = std::lower_bound(accounts.begin(), accounts.end(), man, compareAccount );
      if (it == accounts.end() || it->account != account ) return false;
      it->income += amount;
      person wanted = *it;
      auto it2 = std::lower_bound(database.begin(), database.end(), wanted, comparePeople );
      it2->income = wanted.income;
      return true;
    }
    bool      income     ( const std::string    & name,
                           const std::string    & addr,
                           int                    amount )
    {
      person man(name, addr, "");
      auto it = std::lower_bound(database.begin(), database.end(), man, comparePeople );
      if(it == database.end() || it->name != name || it->addres != addr ) return false;
      it->income += amount;
      person wanted = *it;
      auto it2 = std::lower_bound(accounts.begin(), accounts.end(), wanted, compareAccount );
      it2->income = wanted.income;
      return true;
    }
    bool      expense    ( const std::string    & account,
                           int                    amount )
    {
      person man("", "", account);
      auto it = std::lower_bound(accounts.begin(), accounts.end(), man, compareAccount );
      if (it == accounts.end() || it->account != account ) return false;
      it->expense += amount;
      person wanted = *it;
      auto it2 = std::lower_bound(database.begin(), database.end(), wanted, comparePeople );
      it2->expense = wanted.expense;
      return true;
    }
    bool      expense    ( const std::string    & name,
                           const std::string    & addr,
                           int                    amount )
    {
      person man(name, addr, "");
      auto it = std::lower_bound(database.begin(), database.end(), man, comparePeople );
      if(it == accounts.end() || it->name != name || it->addres != addr ) return false;
      it->expense += amount;
      person wanted = *it;
      auto it2 = std::lower_bound(accounts.begin(), accounts.end(), wanted, compareAccount );
      it2->expense = wanted.expense;
      return true;
    }
    bool      audit      ( const std::string    & name,
                           const std::string    & addr,
                           std::string          & account,
                           int                  & sumIncome,
                           int                  & sumExpense ) const
    {
      person man (name, addr, "");
      auto it = std::lower_bound(database.begin(), database.end(), man, comparePeople );
      if(it == accounts.end() || it->name != name || it->addres != addr ) return false;
      account = it->account;
      sumIncome = it->income;
      sumExpense = it->expense;
      return true;
    }
    CIterator listByName () const 
    {
      return CIterator (&database, database.size());
    }
  private:
    
    std::vector<person> database;
    std::vector<person> accounts;
};

#ifndef __PROGTEST__
int main ()
{
  std::string acct;
  int    sumIncome, sumExpense;
  CTaxRegister b0;
  /*assert ( b0 . birth ( "John Smith", "Oak Road 23", "123/456/789" ) );
  assert ( b0 . birth ( "Jane Hacker", "Main Street 17", "Xuj5#94" ) );
  assert ( b0 . birth ( "Peter Hacker", "Main Street 17", "634oddT" ) );
  assert ( b0 . birth ( "John Smith", "Main Street 17", "Z343rwZ" ) );
  assert ( b0 . income ( "Xuj5#94", 1000 ) );
  assert ( b0 . income ( "634oddT", 2000 ) );
  assert ( b0 . income ( "123/456/789", 3000 ) );
  assert ( b0 . income ( "634oddT", 4000 ) );
  assert ( b0 . income ( "Peter Hacker", "Main Street 17", 2000 ) );
  assert ( b0 . expense ( "Jane Hacker", "Main Street 17", 2000 ) );
  assert ( b0 . expense ( "John Smith", "Main Street 17", 500 ) );
  assert ( b0 . expense ( "Jane Hacker", "Main Street 17", 1000 ) );
  assert ( b0 . expense ( "Xuj5#94", 1300 ) );
  assert ( b0 . audit ( "John Smith", "Oak Road 23", acct, sumIncome, sumExpense ) );
  assert ( acct == "123/456/789" );
  assert ( sumIncome == 3000 );
  assert ( sumExpense == 0 );
  assert ( b0 . audit ( "Jane Hacker", "Main Street 17", acct, sumIncome, sumExpense ) );
  assert ( acct == "Xuj5#94" );
  assert ( sumIncome == 1000 );
  assert ( sumExpense == 4300 );
  assert ( b0 . audit ( "Peter Hacker", "Main Street 17", acct, sumIncome, sumExpense ) );
  assert ( acct == "634oddT" );
  assert ( sumIncome == 8000 );
  assert ( sumExpense == 0 );
  assert ( b0 . audit ( "John Smith", "Main Street 17", acct, sumIncome, sumExpense ) );
  assert ( acct == "Z343rwZ" );
  assert ( sumIncome == 0 );
  assert ( sumExpense == 500 );
  CIterator it = b0 . listByName ();
  assert ( ! it . atEnd ()
           && it . name () == "Jane Hacker"
           && it . addr () == "Main Street 17"
           && it . account () == "Xuj5#94" );
  it . next ();
  assert ( ! it . atEnd ()
           && it . name () == "John Smith"
           && it . addr () == "Main Street 17"
           && it . account () == "Z343rwZ" );
  it . next ();
  assert ( ! it . atEnd ()
           && it . name () == "John Smith"
           && it . addr () == "Oak Road 23"
           && it . account () == "123/456/789" );
  it . next ();
  assert ( ! it . atEnd ()
           && it . name () == "Peter Hacker"
           && it . addr () == "Main Street 17"
           && it . account () == "634oddT" );
  it . next ();
  assert ( it . atEnd () );

  assert ( b0 . death ( "John Smith", "Main Street 17" ) );

  */CTaxRegister b1;
  assert ( b1 . birth ( "John Smith", "Oak Road 23", "123/456/789" ) );
  assert ( b1 . birth ( "Jane Hacker", "Main Street 17", "Xuj5#94" ) );
  assert ( !b1 . income ( "634oddT", 4000 ) );
  assert ( !b1 . expense ( "John Smith", "Main Street 18", 500 ) );
  assert ( !b1 . audit ( "John Nowak", "Second Street 23", acct, sumIncome, sumExpense ) );
  assert ( !b1 . death ( "Peter Nowak", "5-th Avenue" ) );
  assert ( !b1 . birth ( "Jane Hacker", "Main Street 17", "4et689A" ) );
  assert ( !b1 . birth ( "Joe Hacker", "Elm Street 23", "Xuj5#94" ) );
  assert ( b1 . death ( "Jane Hacker", "Main Street 17" ) );
  assert ( b1 . birth ( "Joe Hacker", "Elm Street 23", "Xuj5#94" ) );
  assert ( b1 . audit ( "Joe Hacker", "Elm Street 23", acct, sumIncome, sumExpense ) );
  assert ( acct == "Xuj5#94" );
  assert ( sumIncome == 0 );
  assert ( sumExpense == 0 );
  assert ( !b1 . birth ( "Joe Hacker", "Elm Street 23", "AAj5#94" ) );
  return EXIT_SUCCESS;
}
#endif /* __PROGTEST__ */
