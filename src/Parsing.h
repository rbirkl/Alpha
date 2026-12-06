/*
 * Copyright (c) 2026 Reiner Birkl
 *
 * Licensed under the MIT License.
 * See LICENSE in the root of this repository for details.
 */

#include <vector>
#include <memory>

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

using namespace std; //provides the correct namespace such that cout,cin,... are possible

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //Show the operator to function replacement of which kernel (-1 for none)?
#define SHOWN_KERNEL -1

//#####################################################################################################################################################################################################

#define DELIMITER "∎"

//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################

  //abstract syntax tree node
struct Node 
{
    enum Type {Variable, Addition, Subtraction, Multiplication, ReplacedMultiplication, Division, ReplacedDivision} type;
    
    string text;
    unique_ptr<Node> left, right;
    bool parentheses{false};

    Node(const string &text) : type(Variable), text(text) {}
    Node(Type type, unique_ptr<Node> left, unique_ptr<Node> right): type(type), left(move(left)), right(move(right)) {}
};
  
  //expression parser
class Parser
{
  public:
    Parser(const string &text) : text(text) {}

      //parse the text provided to the parser
    unique_ptr<Node> parse() 
    {
      auto root{parseExpression()};

        if (reach()!="")
        {
          throw runtime_error(string("Unexpected expression on the right: ")+text[position]);
        }

        return root;
    }

  private:
    const string &text;
    size_t position{0U};

      //parse an expression
    unique_ptr<Node> parseExpression() 
    {
      auto node{parseTerm()};

      while (true) 
      {
          string operation{reach()};
          if ((operation=="+") || (operation=="-")) 
          {
              pass();
              auto rhs{parseTerm()};
              node = make_unique<Node>(operation=="+" ? Node::Addition : Node::Subtraction, move(node), move(rhs));
          } 
          else break;
      }

      return node;
    }

      //parse a term
    unique_ptr<Node> parseTerm() 
    {
      auto node{parseFactor()};

      while (true) 
      {
          string operation{reach()};

          if ((operation=="*") || (operation=="⋅") || (operation=="/") || (operation=="÷"))
          {
              pass();
              auto rhs{parseFactor()};

              Node::Type type;        
              if      (operation=="*") type=Node::Multiplication;
              else if (operation=="⋅") type=Node::ReplacedMultiplication;
              else if (operation=="/") type=Node::Division;
              else                     type=Node::ReplacedDivision;

              node = make_unique<Node>(type, move(node), move(rhs));
          } 
          else break;
      }

      return node;
  }

      //parse a factor
    unique_ptr<Node> parseFactor() 
    {
      if (reach()=="(")
      {
          pass();
          auto node{parseExpression()};
          node->parentheses=true;

          if (reach()==")") pass();
          else throw runtime_error("Missing ')'");

          return node;
      }

      if (reach()=="+")
      {
        pass();
      }

      if (reach()=="-")
      {
        pass();
        return make_unique<Node>(Node::Subtraction, move(make_unique<Node>("")), move(parseTerm()));
      }
      else if (isVariable())
      {
        string variable;

        while ((position<text.size()) && isVariable())
        {
          variable+=text[position++];
        }

        return make_unique<Node>(variable);
      }
      else throw runtime_error(string("Unexpected expression on the left: ")+text[position]);
    }

      //is the current position part of a variable, including spaces?
    bool isVariable()
    {
      string letters[]={"+", "-", "*", "⋅", "/", "÷", "(", ")"};
      for (string letter:letters)
      {
        if (utf8_char_at(text,position)==letter) //find function supports multi-byte letters like "⋅"
        {
          return false;
        }
      }
      return true;
    }

      //increase position until non-space letter is reached and return that letter or "" if no such letter exists
    string reach() 
    {
      skipSpaces();

      return position<text.size() ? utf8_char_at(text,position) : "";
    }

      //increase position beyond a non-space letter is reached and return that letter or "" if no such letter exists
    string pass() 
    {
      string result{reach()};
      position+=utf8_length(text[position]);
      return result;
    }

      //increase position until non-space is reached
    void skipSpaces() 
    {
      while (position<text.size() && isspace((unsigned char)text[position])) ++position;
    }

    /*get the utf8 letter (can span multiple bytes) of a text at a given position
        text    =the considered text
        position=the considered byte position*/
    string utf8_char_at(const string& text, const size_t position)
    {
      const size_t length{utf8_length(text[position])};
      char *result=(char*)malloc(length+1U);
      memcpy(result,text.data()+position,length);
      result[length]='\0';
      return result;
    }

    /*get length of an utf8 letter
        letter=the first byte letter of an utf8 letter*/
    size_t utf8_length(char letter)
    {
      if      ((letter & 0x80)==0   ) return 1;
      else if ((letter & 0xe0)==0xc0) return 2;
      else if ((letter & 0xf0)==0xe0) return 3;
      else                            return 4;
    }
};

  /*generate a string with functions from an abstract syntax tree
      node=the root node of the abstract syntax tree*/
string toFunction(const Node* node)
{
  string operation;

  switch(node->type)
  {
    case Node::Variable:
      return node->text;
    break;
    case Node::ReplacedMultiplication:
      return "multiply(" + toFunction(node->left.get()) + "," + toFunction(node->right.get()) + ")";
    break;
    case Node::ReplacedDivision:
      return "divide(" + toFunction(node->left.get()) + "," + toFunction(node->right.get()) + ")";
    break;
    default:
      switch(node->type)
      {
        case Node::Addition:
          operation="+";
        break;
        case Node::Subtraction:
          operation="-";
        break;
        case Node::Multiplication:
          operation="*";
        break;
        case Node::Division:
          operation="/";
        break;
      }
      string result=toFunction(node->left.get()) + operation + toFunction(node->right.get());
      if (node->parentheses) return "(" + result + ")";
      else                   return       result;
    break;
  }
}

  /*replace operators ⋅, ÷ by functions within DELIMITER...DELIMITER blocks
      text=the text where the replacement should take place*/
string operatorsToFunctions(const string &text) 
{
  const string delimiter{DELIMITER};

  string result;

  size_t position{0U};
  while (true) 
  {
      size_t position_1{text.find(delimiter,position)};
      if (position_1==string::npos) 
      {
          result+=text.substr(position);
          break;
      }

      result+=text.substr(position,position_1-position);

      const size_t position_2{text.find(delimiter,position_1+delimiter.size())};
      if (position_2==string::npos) 
      {
          throw runtime_error("Missing '"DELIMITER"'");
      }

      position_1+=delimiter.size();
      const string marked{text.substr(position_1,position_2-position_1)};

      unique_ptr<Node> abstract_syntax_tree{Parser(marked).parse()};
      result+=toFunction(abstract_syntax_tree.get());

      position=position_2+delimiter.size();
  }

  return result;
}

/*replace UTF8 substrings in a text
    text       =considered text
    source     =the UTF8 substring to be replaced
    destination=the UTF8 substring being the result of the replacement*/
string replaceUTF8(const string &text,const string &source,const string &destination) 
{
  string result;
  
  size_t position{0U};
  while (true) 
  {
      size_t position_1{text.find(source,position)};

      if (position_1==string::npos) 
      {
          result+=text.substr(position);
          break;
      }

      result+=text.substr(position,position_1-position)+destination;
      position=position_1+source.size();
    }

    return result;
}

/*replace DELIMITER, ⋅ and ÷ with "", * and /
    text=considered text*/
string removeMarkers(const string &text) 
{
  string result{replaceUTF8(text,"∎","")};

  result=replaceUTF8(result,"⋅","*");
  result=replaceUTF8(result,"÷","/");

  return result;
}
        