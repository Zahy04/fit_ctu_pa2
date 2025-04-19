#ifndef __PROGTEST__
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <cctype>
#include <climits>
#include <cstdint>
#include <cassert>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <optional>
#include <memory>
#include <stdexcept>
#include <set>
#include <map>
#include <queue>
#include <deque>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#endif /* __PROGTEST__ */

using OFFSETS = std::vector<std::pair<uint32_t, std::string>>;

class CLinker
{
  public:
    CLinker & addFile ( const std::string & fileName )
    {
      std::ifstream ifs(fileName, std::ios::binary);
      if (!ifs.is_open()) throw std::runtime_error("file not found");
      uint32_t exportCount, importCount, size;
      // parsing
      ifs.read(reinterpret_cast<char*>(&exportCount), 4);
      ifs.read(reinterpret_cast<char*>(&importCount), 4);
      ifs.read(reinterpret_cast<char*>(&size), 4);
      OFFSETS offsets = parseExport(ifs, exportCount);
      parseImport(ifs, importCount, offsets);
      parseCode(ifs , size, offsets);
      return *this;

    }

    void linkOutput ( const std::string & fileName,
                      const std::string & entryPoint )
    {
        // finds entrypoint
        function main = find(entryPoint);
        std::map<std::string, function> seen;
        // bfs to find every function that is needed
        bfs(main , seen);

        std::vector<uint8_t> output = makeCode(main, seen);        
        
        // creates output file
        std::ofstream out(fileName, std::ios::binary);
        if (!out) throw std::runtime_error("Could not open" + fileName);
        out.exceptions(std::ios::failbit | std::ios::badbit);
        try 
        {
          out.write(reinterpret_cast<const char *>(output.data()), output.size());
        }
        catch( const std::ios::failure &)
        {
          throw std::runtime_error("output could not be created");
        }
        
    }


    private:
    struct function;

    // finds a function in a functions vector
    function find(const std::string &name) const
    {
        auto it = functions.find(name);
        if (it == functions.end()) throw std::runtime_error("Undefined symbol " + name );
        return it->second;
    }
    // parse export from a file
    OFFSETS parseExport(std::ifstream& ifs, const uint32_t & exportCount) {
        OFFSETS offsets;
        for (size_t i = 0; i < exportCount; ++i) 
        {
            
            uint8_t name_size;
            ifs.read(reinterpret_cast<char*>(&name_size), 1);
            std::string tempName(name_size, '\0');
            ifs.read(&tempName[0], name_size);
            uint32_t offset;
            ifs.read(reinterpret_cast<char*>(&offset), 4);
            if (functions.contains(tempName)) throw std::runtime_error("Duplicate symbol: " + tempName);
            function f;
            f.name = tempName;
            functions[tempName] = f;
            offsets.push_back(std::make_pair(offset , tempName));
        }
        std::sort(offsets.begin(), offsets.end());
        return offsets;
    }
    // parse import from a file and connects functions
    void parseImport(std::ifstream& ifs, const uint32_t& importCount, OFFSETS offsets) {
        for (uint32_t i = 0; i < importCount; i++) 
        {
            uint8_t nameSize;
            ifs.read(reinterpret_cast<char*>(&nameSize), 1);
            std::string tempName(nameSize, '\0');
            ifs.read(&tempName[0], nameSize);
            uint32_t useCount;
            ifs.read(reinterpret_cast<char*>(&useCount), 4);
            //each useCount is assigned to the function
            for (uint32_t j = 0; j < useCount; ++j) 
            {
                uint32_t pos;
                ifs.read(reinterpret_cast<char*>(&pos), 4);
                for (size_t k = 0; k < offsets.size(); ++k)
                {
                    uint32_t start = offsets[k].first; 
                    // function ends where the next offset begin
                    uint32_t end = (k + 1 < offsets.size()) ? offsets[k + 1].first : UINT32_MAX;

                    if (pos >= start && pos < end) 
                    {
                        std::string &fName = offsets[k].second;
                        // relative offset
                        functions[fName].needed.emplace_back(pos - start, tempName);
                        break;
                    } 

                }
            }
        }
    }

    // parse code to functions
    void parseCode(std::ifstream& ifs, const uint32_t & size, OFFSETS offsets) 
    {
        std::vector<uint8_t> buffer(size);
        ifs.read(reinterpret_cast<char*>(buffer.data()), size);
        if (ifs.fail()) throw std::runtime_error("Cannot read input file");
        for (size_t i = 0; i < offsets.size(); ++i) 
        {
            uint32_t start = offsets[i].first;
            // assign code of a function from start to the end
            uint32_t end = (i + 1 < offsets.size()) ? offsets[i + 1].first : size;
            // assigns code to the function
            functions[offsets[i].second].code.assign(buffer.begin() + start, buffer.begin() + end);
        }
    }

    void bfs(const function & main, std::map<std::string, function> & seen)
    {
        std::queue<std::string> que;
        seen[main.name] = main;
        // adds every dependent functions of main to queue
        for (const auto & i : main.needed) 
        {
          que.push(i.second);
          seen[i.second] = find(i.second);
        }

        while (!que.empty())
        {
            std::string current_name = que.front();  que.pop();
            function current = find(current_name);
            // adds function that current function depends on
            for (const auto &[pos, targetName] : current.needed) 
            {
              if (!seen.contains(targetName)) 
              {
                que.push(targetName);
                seen[targetName] = find(targetName);
              }
            }
        }
    }


    std::vector<uint8_t> makeCode (const function & main, std::map<std::string, function> seen)
    {
        std::vector<uint8_t> output;
        std::map<std::string, uint32_t> addresses; // name of a function , address where the function starts in the code
        // adds code of a main function to the output
        output.insert(output.begin(), main.code.begin(), main.code.end());
        // make a sorted vector of non-main function for better control
        std::vector<function> restF;
        for (const auto & [name, f] : seen) if (main.name != name) restF.push_back(f);

        std::sort(restF.begin(), restF.end(),  [] (const function & a, const function & b) { return a.name < b.name;});
        
        for (const auto &f : restF)
        {   
          // code of a next function begins where the last ended
          addresses[f.name] = output.size();
          output.insert(output.end(), f.code.begin(), f.code.end());
        }

        // adds address of the inner function to outter function 
        for (const auto & [name, f] : seen)
        {
            uint32_t fStart = addresses[f.name];
            // function that outter function need
            for (const auto & [pos, innerF] : f.needed)
            {
                // copies addres of inner function on the right absolute pos
                memcpy(&output[fStart + pos], &addresses[innerF] , 4);
            }
        }
        return output;
    }

    struct function
    {
        std::string name;
        std::vector<uint8_t> code;
        std::vector<std::pair<uint32_t, std::string>> needed;
    };

    std::unordered_map<std::string, function> functions;

};

#ifndef __PROGTEST__
int main ()
{
    
  CLinker () . addFile ( "0in0.o" ) . linkOutput ( "0out", "strlen" );

  CLinker () . addFile ( "1in0.o" ) . linkOutput ( "1out", "main" );

  CLinker () . addFile ( "2in0.o" ) . addFile ( "2in1.o" ) . linkOutput ( "2out", "main" );

  CLinker () . addFile ( "3in0.o" ) . addFile ( "3in1.o" ) . linkOutput ( "3out", "towersOfHanoi" );

  try
  {
    CLinker () . addFile ( "4in0.o" ) . addFile ( "4in1.o" ) . linkOutput ( "4out", "unusedFunc" );
    assert ( "missing an exception" == nullptr );
  }
  catch ( const std::runtime_error & e )
  {
     //e . what (): Undefined symbol qsort
  }
  catch ( ... )
  {
    assert ( "invalid exception" == nullptr );
  }

  try
  {
    CLinker () . addFile ( "5in0.o" ) . linkOutput ( "5out", "main" );
    assert ( "missing an exception" == nullptr );
  }
  catch ( const std::runtime_error & e )
  {
    // e . what (): Duplicate symbol: printf
  }
  catch ( ... )
  {
    assert ( "invalid exception" == nullptr );
  }

  try
  {
    CLinker () . addFile ( "6in0.o" ) . linkOutput ( "6out", "strlen" );
    assert ( "missing an exception" == nullptr );
  }
  catch ( const std::runtime_error & e )
  {
    // e . what (): Cannot read input file
  }
  catch ( ... )
  {
    assert ( "invalid exception" == nullptr );
  }

  try
  {
    CLinker () . addFile ( "7in0.o" ) . linkOutput ( "7out", "strlen2" );
    assert ( "missing an exception" == nullptr );
  }
  catch ( const std::runtime_error & e )
  {
    // e . what (): Undefined symbol strlen2
  }
  catch ( ... )
  {
    assert ( "invalid exception" == nullptr );
  }

  try
{
    CLinker().addFile("0in0.o").linkOutput("invalid_file/output", "strlen");
    assert("expected exception not thrown" == nullptr);
}
catch (const std::runtime_error &e)
{
   
}
  return EXIT_SUCCESS;
}
#endif /* __PROGTEST__ */
