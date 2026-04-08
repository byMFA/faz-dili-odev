#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include "lexer.h"
#include "transpiler.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Kullanim: faz <dosya.fz>" << std::endl;
        return 1;
    }

    std::string dosya_adi = argv[1];
    std::ifstream dosya(dosya_adi);
    if (!dosya.is_open()) {
        std::cerr << "Hata: " << dosya_adi << " dosyasi acilamadi!" << std::endl;
        return 1;
    }

    std::stringstream buffer;
    buffer << dosya.rdbuf();
    std::string kaynak = buffer.str();

    // Lexer
    Lexer lexer(kaynak);
    std::vector<Token> tokenlar = lexer.tokenize();

    // Transpiler
    Transpiler transpiler(tokenlar);
    std::string cpp_kodu = transpiler.cevir();

    // Gecici cpp dosyasina yaz
    std::ofstream cikti("_faz_gecici.cpp");
    cikti << cpp_kodu;
    cikti.close();

    // g++ ile derle ve calistir
    int derle = std::system("g++ _faz_gecici.cpp -o _faz_program 2>&1");
    if (derle != 0) {
        std::cerr << "Derleme hatasi!" << std::endl;
        return 1;
    }

    std::system("./_faz_program");
    return 0;
}