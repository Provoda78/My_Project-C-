#include <cctype>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

struct Token
{
  char kind;
  int value;
  string name;

  Token (char ch) : kind{ch}, value{0} {}

  Token (char ch, int val) : kind{ch}, value{val} {}

  Token (char ch, string id) : kind{ch}, name{id} {}
};

class Token_stream
{
  bool full{false};
  Token buffer{'\0'};

public:
  Token_stream () {}

  Token get ();
  void putback (Token t);
  void ignore (char);
};

void Token_stream::putback (Token t)
{
  if (full)
    throw runtime_error("putback() into a full buffer");

  buffer = t;
  full = true;
}

void Token_stream::ignore (char c)
{
  if (full && buffer.kind == c)
  {
    full = false;
    return;
  }
  full = false;

  char ch = 0;
  while (cin >> ch)
    if (ch == c)
      return;
}

constexpr char quit = 'q';
constexpr char print = ';';
constexpr char number = '8';
constexpr char name = 'a';
constexpr char let = 'L';

const string prompt = "> ";
const string result = "= ";
const string declkey = "let";
const string quitkey = "quit";

int parse_binary (const string& s)
{
  int result = 0;
  for (size_t i = 2; i < s.length(); i++)
  {
    result <<= 1;
    if (s[i] == '1')
      result |= 1;
    else if (s[i] != '0')
      throw runtime_error("bad binary digit");
  }
  return result;
}

Token Token_stream::get ()
{
  if (full)
  {
    full = false;
    return buffer;
  }

  char ch;
  cin >> ch;

  switch (ch)
  {
  case ';':
  case 'q':
  case '(':
  case ')':
  case '&':
  case '|':
  case '!':
  case '^':
  case '~':
    return Token{ch};

  case '0':
    if (cin.peek() == 'b' || cin.peek() == 'B')
    {
      cin.get();
      string binary_str = "0b";
      while (cin.peek() == '0' || cin.peek() == '1')
      {
        binary_str += char(cin.get());
      }
      return Token{number, parse_binary(binary_str)};
    }
    [[fallthrough]];

  case '1':
  case '2':
  case '3':
  case '4':
  case '5':
  case '6':
  case '7':
  case '8':
  case '9':
  {
    cin.putback(ch);
    int val;
    cin >> val;
    return Token{number, val};
  }

  default:
    if (isalpha(ch))
    {
      string s;
      s += ch;
      while (cin.get(ch) && (isalpha(ch) || isdigit(ch)))
        s += ch;
      cin.putback(ch);

      if (s == declkey)
        return Token{let};
      if (s == quitkey)
        return Token{quit};
      return Token{name, s};
    }
    throw runtime_error("bad token");
  }
}

Token_stream ts;

int expression ();

int primary ()
{
  Token t = ts.get();
  switch (t.kind)
  {
  case '(':
  {
    int d = expression();
    t = ts.get();
    if (t.kind != ')')
      throw runtime_error("Expected ')'");
    return d;
  }
  case '8':  // number
    return t.value;
  case '!':
    return !primary();
  case '~':
    return ~primary();
  default:
    throw runtime_error("primary expected");
  }
}

int term ()
{
  int left = primary();
  Token t = ts.get();

  while (true)
  {
    switch (t.kind)
    {
    case '&':
      left &= primary();
      t = ts.get();
      break;
    default:
      ts.putback(t);
      return left;
    }
  }
}

int expression ()
{
  int left = term();
  Token t = ts.get();

  while (true)
  {
    switch (t.kind)
    {
    case '|':
      left |= term();
      t = ts.get();
      break;
    case '^':
      left ^= term();
      t = ts.get();
      break;
    default:
      ts.putback(t);
      return left;
    }
  }
}

int main ()
try
{
  while (cin)
  {
    cout << prompt;
    Token t = ts.get();

    if (t.kind == 'q')
      break;

    if (t.kind == ';')
    {
      cout << result << "0\n";
      continue;
    }

    ts.putback(t);
    int val = expression();

    t = ts.get();
    if (t.kind != ';')
      throw runtime_error("Expected ';'");

    cout << result << val << endl;
  }
}
catch (exception& e)
{
  cerr << "error: " << e.what() << '\n';
  return 1;
}
catch (...)
{
  cerr << "Oops: unknown exception!\n";
  return 2;
}