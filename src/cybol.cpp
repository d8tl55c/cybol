#include <iostream>
#include <string>
#include <array>

int main() {
    std::array<std::string, 29> 
    alphabet={"a","b","c","d","e","f","g",
              "h","i","j","k","l","m","n",
              "o","p","q","r","s","t","u",
              "v","w","x","y","z",         "'","?","!"};
    std::array<std::string, 29> 
    cipher={"'/","'\\_","-|","-_",",=","(","<'",
            "['-","L'","-)","-/","/_'","|..'","_'|",
            "|-*","[,",";-","*-|","[,-","|'","_|",
            "|-'","<-","*(","\"/,",">.",   "'","?","!"};
    
    std::cout << cipher[24] << cipher[8] << cipher[15] << cipher[15] << cipher[4] << cipher[4] << " !!\n";

    return 0;
}