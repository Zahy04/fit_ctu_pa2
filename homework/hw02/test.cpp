#ifndef __PROGTEST__
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <cctype>
#include <climits>
#include <cmath>
#include <cfloat>
#include <cassert>
#include <unistd.h>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <span>
#include <algorithm>
#include <memory>
#include <compare>
#include <complex>
#endif /* __PROGTEST__ */

// keep this dummy version if you do not implement a real manipulator
std::ios_base & ( * poly_var ( const std::string & name ) ) ( std::ios_base & x )
{
  return [] ( std::ios_base & ios ) -> std::ios_base & { return ios; };
}

using namespace std;

void add(vector<double>& x, const vector<double>& y) {
    x.resize(max(x.size(), y.size()), 0);

    for (size_t i = y.size(); i > 0; i--) {
        x[i - 1] += y[i - 1];
    }
}

void subtract(vector<double>& x, const vector<double>& y) {
    x.resize(max(x.size(), y.size()), 0);
    for (size_t i = y.size(); i > 0; i--) {
        x[i-1] -= y[i-1];
    }
}

vector<double> naive_multiply(const vector<double>& x, const vector<double>& y) {
    size_t n = x.size(), m = y.size();
    vector<double> res(n + m - 1, 0);
    for (size_t i = 0; i < n; i++)
        for (size_t j = 0; j < m; j++)
            res[i + j] += x[i] * y[j];
    return res;
}

vector<double> karatsuba(const vector<double>& x, const vector<double>& y) {
    
    size_t n = x.size(), m = y.size();
    if (min(n, m) < 69) return naive_multiply(x, y);
    size_t mid = min(n, m) / 2 ;
    
    //split in half
    vector<double> x_low(x.begin(), x.begin() + mid);
    vector<double> x_high(x.begin() + mid, x.end());
    vector<double> y_low(y.begin(), y.begin() + mid);
    vector<double> y_high(y.begin() + mid, y.end());

    // recursion call
    vector<double> z0 = karatsuba(x_low, y_low);
    vector<double> z2 = karatsuba(x_high, y_high);


    // karatsuba formula
    add(x_high, x_low);
    add(y_high, y_low);
    vector<double> z1 = karatsuba(x_high, y_high);

    subtract(z1, z0);
    subtract(z1, z2);

    vector<double> result(n + m - 1, 0);
    for (size_t i = 0; i < z0.size(); i++) result[i] += z0[i];
    for (size_t i = 0; i < z1.size(); i++) result[i + mid] += z1[i];
    for (size_t i = 0; i < z2.size(); i++) result[i + 2 * mid] += z2[i];

    return result;
}



class CPolynomial
{
  public:
    CPolynomial operator* (const CPolynomial & second) const
    {
      CPolynomial result;
      result.Polynom = karatsuba (this->Polynom, second.Polynom);
      return result;
    }

    CPolynomial operator*= (const CPolynomial & second) 
    {
      (*this) = (*this) * second;
      return (*this);
    }
    
    // operator *= (polynomial, double)
    CPolynomial operator* (double scalar) const
    {
      CPolynomial result = (*this);
      for (size_t i = size(); i > 0; i--)
      {
        result[i-1] *= scalar;
        
      }
      return result;
    }
    CPolynomial operator*= (double scalar)
    {
      *this = (*this) * scalar;
      return  *this;
    }


    
    bool operator== (const CPolynomial &second) const  
    {
      size_t f_size = degree();
      size_t s_size = second.degree();
      if (f_size != s_size) return false;
      for (size_t i = 0; i <= f_size; i++)
      {
          if (Polynom[i] != second.Polynom[i]) return false;
      }
      return true;
    }

    bool operator!= (const CPolynomial &second) const 
    {
      return !(Polynom == second.Polynom);
    }

    double & operator[] ( long unsigned position)
    {
        if (Polynom.size() <= position) Polynom.resize(position + 1, 0);
        return Polynom[position];
    }
    const double & operator[] ( long unsigned position) const
    {
        return Polynom[position];
    }
    const double operator() (double x) const
    {
      double result = 0;
      size_t poly_size = size();
      for (size_t i = 0; i < poly_size; i++)
      {
        if (Polynom[i] == 0) continue;
        result += Polynom[i] * pow(x, i);
      }
      return result;
    }
    friend std::ostream & operator<<  (std::ostream & os, const CPolynomial & Poly)
    {
      if (Poly.Polynom.empty()) {os << "0"; return os; }
      bool first = true;
      for (int i = Poly.degree() + 1; i > 0; i-- )
      {
        std::string x = "x";
        double coef = Poly.Polynom[i-1];
        if(coef == 0) 
        {
          if (first && i-1 == 0) os << "0";
          continue;
        }
        if (first)
        {
          first = false;
          if (i - 1 == 0) os << coef;
          else if (coef == 1) os << x << "^" << i - 1;
          else if (coef == -1) os << "- " << x << "^" << i - 1;
          else if (coef > 0) os << coef  << x << "^" << i - 1;
          else os << "- "<< -coef << "*" << x << "^" << i - 1;
        }
        else if (coef > 0)
        {
          if (i - 1 == 0) os << " + " << coef;
          else if (coef == 1) os << " + " << x <<  "^" << i - 1;
          else os << " + " << coef << "*" << x << "^" << i - 1;
        }
        else 
        {
          if (i - 1 == 0) os << " - " << -coef;
          else if (coef == 1) os << " - " << x << "^" << i - 1;
          else os << " - " << -coef << "*" << x << "^" << i - 1;

        }
      }

      return os;
    }
    bool operator! () const
    {
      size_t poly_size= size();
      for (size_t i = 0; i < poly_size; i++ )
      {
        if (Polynom[i] != 0) return false;
      }
      return true;
    }
    // cast to bool
    explicit operator bool() const 
    { 
      size_t poly_size= size();
      for (size_t i = 0; i < poly_size; i++ )
      {
        if (Polynom[i] != 0) return true;
      }
      return false;
    }
    // degree (), returns unsigned value
    size_t degree() const
    {
      for (size_t i = size(); i > 0; i--)
      {
        if (Polynom[i-1] != 0) return i-1;
      }
      return 0;
    }
  private:
    std::vector<double> Polynom;
    size_t size () const
    {
      return Polynom.size();
    }
    
};

#ifndef __PROGTEST__

bool dumpMatch ( const CPolynomial & x,
  const std::vector<double> & ref )
{
  return true;
}
bool smallDiff ( double a,
                 double b )
{
  return a == b;
}

int main ()
{
  CPolynomial a, b, c;
  std::ostringstream out, tmp;

  a[0] = -10;
  a[1] = 3.5;
  a[3] = 1;
  assert ( smallDiff ( a ( 2 ), 5 ) );
  out . str ("");
  out << a;
  assert ( out . str () == "x^3 + 3.5*x^1 - 10" );
  c = a * -2;
  assert ( c . degree () == 3
           && dumpMatch ( c, std::vector<double>{ 20.0, -7.0, -0.0, -2.0 } ) );

  out . str ("");
  out << c;
  assert ( out . str () == "- 2*x^3 - 7*x^1 + 20" );
  out . str ("");
  out << b;
  assert ( out . str () == "0" );
  b[5] = -1;
  b[2] = 3;
  out . str ("");
  out << b;
  assert ( out . str () == "- x^5 + 3*x^2" );
  c = a * b;
  {
  CPolynomial a, b, c;
    for (int i = 0 ; i < 100000; i++)
    {
        a[i] = i;
        b[i] = i/2 + 1;
    }
    c = a*b;
    }
  std::cout << c << std::endl;
  assert ( c . degree () == 8
           && dumpMatch ( c, std::vector<double>{ -0.0, -0.0, -30.0, 10.5, -0.0, 13.0, -3.5, 0.0, -1.0 } ) );

  out . str ("");
  out << c;
  assert ( out . str () == "- x^8 - 3.5*x^6 + 13*x^5 + 10.5*x^3 - 30*x^2" );
  a *= 5;
  assert ( a . degree () == 3
           && dumpMatch ( a, std::vector<double>{ -50.0, 17.5, 0.0, 5.0 } ) );
  
  a *= b;
  assert ( a . degree () == 8
           && dumpMatch ( a, std::vector<double>{ 0.0, 0.0, -150.0, 52.5, -0.0, 65.0, -17.5, -0.0, -5.0 } ) );

  assert ( a != b );

  b[5] = 0;
  assert ( static_cast<bool> ( b ) );
  assert ( ! ! b );
  b[2] = 0;
  assert ( !(a == b) );
  a *= 0;
  assert ( a . degree () == 0
           && dumpMatch ( a, std::vector<double>{ 0.0 } ) );

  assert ( a == b );
  assert ( ! static_cast<bool> ( b ) );
  assert ( ! b );

  // bonus - manipulators

  /*out . str ("");
  out << poly_var ( "y" ) << c;
  assert ( out . str () == "- y^8 - 3.5*y^6 + 13*y^5 + 10.5*y^3 - 30*y^2" );
  out . str ("");
  tmp << poly_var ( "abc" );
  out . copyfmt ( tmp );
  out << c;
  assert ( out . str () == "- abc^8 - 3.5*abc^6 + 13*abc^5 + 10.5*abc^3 - 30*abc^2" );*/
  return EXIT_SUCCESS;
}
#endif /* __PROGTEST__ */
