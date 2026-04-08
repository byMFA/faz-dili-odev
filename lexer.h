#pragma once
#include <string>
#include <vector>

enum class TokenTur {
    ANAHTAR,
    TANIMLAYICI,
    SAYI,
    METIN,
    OPERATOR,
    NOKTALIVIGUL,
    PARANTEZ_AC,
    PARANTEZ_KAPA,
    BLOK_AC,
    BLOK_KAPA,
    SATIR_SONU,
    DOSYA_SONU
};

struct Token {
    TokenTur tur;
    std::string deger;
    int satir;
};

class Lexer {
public:
    Lexer(const std::string& kaynak);
    std::vector<Token> tokenize();

private:
    std::string kaynak;
    int pos;
    int satir;

    char simdiki();
    char ileri();
    void atla();
    Token metin_oku();
    Token sayi_oku();
    Token kelime_oku();
};