#ifndef __PROGTEST__
#include <cassert>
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
#include <compare>
#include <functional>
#include <optional>

class CTimeStamp
{
  public:
          CTimeStamp    ( int  year,  int   month, int  day,int   hour, int  minute, double  sec ) : 
          Cyear(year), Cmonth(month), Cday(day), Chour(hour), Cminute(minute) , Csec(sec) {}

    int   compare       ( const CTimeStamp & x ) const
    {
      if (Cyear != x.Cyear) return Cyear - x.Cyear;
      if (Cmonth != x.Cmonth) return Cmonth - x.Cmonth;
      if (Cday != x.Cday) return Cday - x.Cday;
      if (Chour != x.Chour) return Chour - x.Chour;
      if (Cminute != x.Cminute) return Cminute - x.Cminute;
      if (double(Csec - x.Csec) < 0) return -1;
      if (std::abs(double(Csec - x.Csec)) < 1e-9) return 0;
      else return 1;
    }
    friend std::ostream & operator <<   ( std::ostream & os, const CTimeStamp & x )
    {
      os << x.Cyear << "-" << std::setw(2) << std::setfill('0') << x.Cmonth << "-"  << std::setw(2) << std::setfill('0') << x.Cday << " " 
      << x.Chour << ":"  << std::setw(2) << std::setfill('0') << x.Cminute << ":" 
      << std::fixed << std::setprecision(3) << x.Csec;
      return os;
    }
                                    
  private:
      int Cyear;
      int Cmonth;
      int Cday;
      int Chour;
      int Cminute;
      double Csec;
};

class CMail
{
  public:
    CMail ( const CTimeStamp & timeStamp, const std::string & from, const std::string & to, 
            const std::optional<std::string> & subject ) : Ctime(timeStamp), Cfrom(from), Cto(to), Csubject(subject){}
    int  compareByTime ( const CTimeStamp & x ) const
    {
      return Ctime.compare(x);
    }
    int                   compareByTime ( const CMail      & x ) const;
    const std::string   & from          () const {return Cfrom;}
    const std::string   & to            () const {return Cto;}
    const std::optional<std::string>  & subject       () const {return Csubject;}
    const CTimeStamp    & timeStamp     () const {return Ctime;}
    friend std::ostream & operator <<   ( std::ostream     & os, const CMail      & x )
  {
    if (x.Csubject.has_value())
    {
      os << x.Ctime << " " << x.Cfrom  << " -> " << x.Cto << ", subject: " << x.Csubject.value();
    }
    else os << x.Ctime << " " << x.Cfrom  << " -> " << x.Cto;
  
    return os;
  }
  private:
  CTimeStamp Ctime;
  std::string Cfrom;
  std::string Cto;
  std::optional<std::string> Csubject;
};
// your code will be compiled in a separate namespace


//----------------------------------------------------------------------------------------
namespace MysteriousNamespace 
{
#endif /* __PROGTEST__ */
std::string intToMonth(int month) 
{
  switch(month) 
  {
      case 1: return "Jan";
      case 2: return "Feb";
      case 3: return "Mar";
      case 4: return "Apr";
      case 5: return "May";
      case 6: return "Jun";
      case 7: return "Jul";
      case 8: return "Aug";
      case 9: return "Sep";
      case 10: return "Oct";
      case 11: return "Nov";
      case 12: return "Dec";
      default: return "Invalid";
  }
}


struct Comparator {
  bool operator()(const std::pair<CMail, size_t>& a, const std::pair<CMail, size_t>& b) const 
  {
      int value = a.first.timeStamp().compare(b.first.timeStamp());
      if (value < 0) return true;
      else if (value > 0) return false;
      return a.second < b.second;
  }
};



class CMailLog
{
  public:
    int                   parseLog      ( std::istream     & in )
    {
      std::string line ,month , bin, mailID;
      char c;
      int hour, minute, year, day;
      double second;
      std::map<std::string, std::pair<std::string, std::string >> map;
      int counter = 0;
      while (in)
      {
        std::getline(in, line);
        std::istringstream linestream(line);
        linestream >> month >> day  >> year >> hour >> c >> minute >> c >> second >> bin  >> mailID >>std::ws ;
        
        std::string remainder;
        std::getline(linestream, remainder);
        std::istringstream rstream(remainder);
        if (remainder.compare(0 , 5, "from=") == 0)
        {
          for (int i =0; i < 5; i++ )
          {
            rstream.get(c);
          }
          std::string from;
          std::getline(rstream, from);
          map[mailID] = {from, ""};
        }
        else if (remainder.compare(0 , 8, "subject=") == 0)
        {
          for (int i =0; i < 8; i++ )
          {
            rstream.get(c);
          }
          std::string subject;
          std::getline(rstream, subject);
          map[mailID].second = subject;
        }
        else if (remainder.compare(0 , 3, "to=") == 0)
        {
          counter++;
          for (int i =0; i < 3; i++ )
          {
            rstream.get(c);
          }
          std::string to;
          std::getline(rstream, to);
          CTimeStamp timeStamp (year,  monthToInt(month), day, hour, minute, second);
          if (map[mailID].second == "") 
          {
            CMail mail (timeStamp, map[mailID].first, to ,std::nullopt );
            mails.insert({mail , mails.size()});
          }
          else 
          {
          CMail mail (timeStamp, map[mailID].first, to ,  map[mailID].second);
          mails.insert({mail , mails.size()});
          }
        }
      }
      return counter;
    }

    std::list<CMail>      listMail      ( const CTimeStamp & from, const CTimeStamp & to ) const
    {
      std::list<CMail> list;
      const CMail dummy1 (from , "" , "" , "");
      const CMail dummy2 (to , "" , "" , "");
      auto start = mails.lower_bound(std::make_pair(dummy1, 0));
      auto end = mails.upper_bound( std::make_pair ( dummy2, mails.size()+1));
      for(auto it = start; it != end ; it ++)
      {
        list.push_back(it->first);
      }
      return list;
    }

    std::set<std::string> activeUsers   ( const CTimeStamp & from,const CTimeStamp & to ) const
    {
      std::set<std::string> set;
      const CMail dummy1 (from , "" , "" , "");
      const CMail dummy2 (to , "" , "" , "");
      auto start = mails.lower_bound(std::make_pair(dummy1, 0));
      auto end = mails.upper_bound( std::make_pair ( dummy2, mails.size()+1));
      for(auto it = start; it != end ; it ++)
      {
        set.insert(it->first.from());
        set.insert(it->first.to());
      }
      return set;
    }
  private:
    
    std::set<std::pair<CMail, size_t>, Comparator > mails;
    int monthToInt(const std::string& month) const 
    {
      if (month == "Jan") return 1;
      if (month == "Feb") return 2;
      if (month == "Mar") return 3;
      if (month == "Apr") return 4;
      if (month == "May") return 5;
      if (month == "Jun") return 6;
      if (month == "Jul") return 7;
      if (month == "Aug") return 8;
      if (month == "Sep") return 9;
      if (month == "Oct") return 10;
      if (month == "Nov") return 11;
      if (month == "Dec") return 12;
      return -1;
    }

};
#ifndef __PROGTEST__
}
//----------------------------------------------------------------------------------------

// namespace
std::string             printMail       ( const std::list<CMail> & all )
{
  std::ostringstream oss;
  for ( const auto & mail : all )
    oss << mail << "\n";
  return oss . str ();
}
int                     main ()
{
  MysteriousNamespace::CMailLog m;
  std::list<CMail> mailList;
  std::set<std::string> users;
  std::istringstream iss;

  iss . clear ();
  iss . str (
    "Mar 29 2025 12:35:32.233 relay.fit.cvut.cz ADFger72343D: from=user1@fit.cvut.cz\n"
    "Mar 29 2025 12:37:16.234 relay.fit.cvut.cz JlMSRW4232Df: from=person3@fit.cvut.cz\n"
    "Mar 29 2025 12:55:13.023 relay.fit.cvut.cz JlMSRW4232Df: subject=New progtest homework!\n"
    "Mar 29 2025 13:38:45.043 relay.fit.cvut.cz Kbced342sdgA: from=office13@fit.cvut.cz\n"
    "Mar 29 2025 13:36:13.023 relay.fit.cvut.cz JlMSRW4232Df: to=user76@fit.cvut.cz\n"
    "Mar 29 2025 13:55:31.456 relay.fit.cvut.cz KhdfEjkl247D: from=PR-department@fit.cvut.cz\n"
    "Mar 29 2025 14:18:12.654 relay.fit.cvut.cz Kbced342sdgA: to=boss13@fit.cvut.cz\n"
    "Mar 29 2025 14:48:32.563 relay.fit.cvut.cz KhdfEjkl247D: subject=Business partner\n"
    "Mar 29 2025 14:58:32.000 relay.fit.cvut.cz KhdfEjkl247D: to=HR-department@fit.cvut.cz\n"
    "Mar 29 2025 14:25:23.233 relay.fit.cvut.cz ADFger72343D: mail undeliverable\n"
    "Mar 29 2025 15:02:34.231 relay.fit.cvut.cz KhdfEjkl247D: to=CIO@fit.cvut.cz\n"
    "Mar 29 2025 15:02:34.230 relay.fit.cvut.cz KhdfEjkl247D: to=CEO@fit.cvut.cz\n"
    "Mar 29 2025 15:02:34.230 relay.fit.cvut.cz KhdfEjkl247D: to=dean@fit.cvut.cz\n"
    "Mar 29 2025 15:02:34.230 relay.fit.cvut.cz KhdfEjkl247D: to=vice-dean@fit.cvut.cz\n"
    "Mar 29 2025 15:02:34.230 relay.fit.cvut.cz KhdfEjkl247D: to=archive@fit.cvut.cz\n" );
  assert ( m . parseLog ( iss ) == 8 );
  mailList = m . listMail ( CTimeStamp ( 2025, 3, 28, 0, 0, 0 ),
                            CTimeStamp ( 2025, 3, 29, 23, 59, 59 ) );
  assert ( printMail ( mailList ) == R"###(2025-03-29 13:36:13.023 person3@fit.cvut.cz -> user76@fit.cvut.cz, subject: New progtest homework!
2025-03-29 14:18:12.654 office13@fit.cvut.cz -> boss13@fit.cvut.cz
2025-03-29 14:58:32.000 PR-department@fit.cvut.cz -> HR-department@fit.cvut.cz, subject: Business partner
2025-03-29 15:02:34.230 PR-department@fit.cvut.cz -> CEO@fit.cvut.cz, subject: Business partner
2025-03-29 15:02:34.230 PR-department@fit.cvut.cz -> dean@fit.cvut.cz, subject: Business partner
2025-03-29 15:02:34.230 PR-department@fit.cvut.cz -> vice-dean@fit.cvut.cz, subject: Business partner
2025-03-29 15:02:34.230 PR-department@fit.cvut.cz -> archive@fit.cvut.cz, subject: Business partner
2025-03-29 15:02:34.231 PR-department@fit.cvut.cz -> CIO@fit.cvut.cz, subject: Business partner
)###" );
mailList = m . listMail ( CTimeStamp ( 2025, 3, 28, 0, 0, 0 ),
                            CTimeStamp ( 2025, 3, 29, 14, 58, 32 ) );
  assert ( printMail ( mailList ) == R"###(2025-03-29 13:36:13.023 person3@fit.cvut.cz -> user76@fit.cvut.cz, subject: New progtest homework!
2025-03-29 14:18:12.654 office13@fit.cvut.cz -> boss13@fit.cvut.cz
2025-03-29 14:58:32.000 PR-department@fit.cvut.cz -> HR-department@fit.cvut.cz, subject: Business partner
)###" );
 mailList = m . listMail ( CTimeStamp ( 2025, 3, 30, 0, 0, 0 ),
                            CTimeStamp ( 2025, 3, 30, 23, 59, 59 ) );
  assert ( printMail ( mailList ) == "" );
  users = m . activeUsers ( CTimeStamp ( 2025, 3, 28, 0, 0, 0 ),
                            CTimeStamp ( 2025, 3, 29, 23, 59, 59 ) );
  assert ( users == std::set<std::string>( { "CEO@fit.cvut.cz", "CIO@fit.cvut.cz", "HR-department@fit.cvut.cz", "PR-department@fit.cvut.cz", "archive@fit.cvut.cz", "boss13@fit.cvut.cz", "dean@fit.cvut.cz", "office13@fit.cvut.cz", "person3@fit.cvut.cz", "user76@fit.cvut.cz", "vice-dean@fit.cvut.cz" } ) );
  users = m . activeUsers ( CTimeStamp ( 2025, 3, 28, 0, 0, 0 ),
                            CTimeStamp ( 2025, 3, 29, 13, 59, 59 ) );
  assert ( users == std::set<std::string>( { "person3@fit.cvut.cz", "user76@fit.cvut.cz" } ) );
  return EXIT_SUCCESS;
}
#endif /* __PROGTEST__ */
