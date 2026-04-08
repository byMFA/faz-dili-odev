#pragma once
#include "lexer.h"
#include <string>
#include <vector>

class Transpiler {
public:
    Transpiler(const std::vector<Token>& tokenlar);
    std::string cevir();

private:
    std::vector<Token> tokenlar;
    int pos;

    Token& simdiki();
    Token& ilerle();
    bool kontrol(TokenTur tur, const std::string& deger = "");

    std::string program_cevir();
    std::string ifade_cevir();
    std::string degisken_cevir();
    std::string yaz_cevir();
    std::string oku_cevir();
    std::string eger_cevir();
    std::string iken_cevir();
    std::string tekrarla_cevir();
    std::string fonksiyon_cevir();
    std::string dondur_cevir();
    std::string blok_cevir();
    std::string ifade_cumlesi();
};