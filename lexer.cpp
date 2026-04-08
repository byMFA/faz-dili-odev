#include "lexer.h"
#include <cctype>

static const std::vector<std::string> ANAHTAR_KELIMELER = {
    "tamsayi", "ondalik", "metin", "mantiksal",
    "yaz", "oku", "eger", "degilse",
    "iken", "tekrarla", "fonksiyon", "dondur",
    "dogru", "yanlis", "ve", "veya"
};

Lexer::Lexer(const std::string& k) : kaynak(k), pos(0), satir(1) {}

char Lexer::simdiki() {
    if (pos >= (int)kaynak.size()) return '\0';
    return kaynak[pos];
}

char Lexer::ileri() {
    if (pos + 1 >= (int)kaynak.size()) return '\0';
    return kaynak[pos + 1];
}

void Lexer::atla() {
    while (pos < (int)kaynak.size() && (simdiki() == ' ' || simdiki() == '\t' || simdiki() == '\r')) {
        pos++;
    }
}

Token Lexer::metin_oku() {
    pos++;
    std::string s;
    while (pos < (int)kaynak.size() && simdiki() != '"') {
        s += simdiki();
        pos++;
    }
    pos++;
    return {TokenTur::METIN, s, satir};
}

Token Lexer::sayi_oku() {
    std::string s;
    while (pos < (int)kaynak.size() && (isdigit(simdiki()) || simdiki() == '.')) {
        s += simdiki();
        pos++;
    }
    return {TokenTur::SAYI, s, satir};
}

Token Lexer::kelime_oku() {
    std::string s;
    while (pos < (int)kaynak.size() && (isalnum(simdiki()) || simdiki() == '_')) {
        s += simdiki();
        pos++;
    }
    for (auto& k : ANAHTAR_KELIMELER) {
        if (s == k) return {TokenTur::ANAHTAR, s, satir};
    }
    return {TokenTur::TANIMLAYICI, s, satir};
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokenlar;

    while (pos < (int)kaynak.size()) {
        atla();
        char c = simdiki();
        if (c == '\0') break;

        if (c == '\n') {
            tokenlar.push_back({TokenTur::SATIR_SONU, "\\n", satir});
            satir++;
            pos++;
        }
        else if (c == '"') tokenlar.push_back(metin_oku());
        else if (isdigit(c)) tokenlar.push_back(sayi_oku());
        else if (isalpha(c) || c == '_') tokenlar.push_back(kelime_oku());
        else if (c == ';') { tokenlar.push_back({TokenTur::NOKTALIVIGUL, ";", satir}); pos++; }
        else if (c == ',') { tokenlar.push_back({TokenTur::OPERATOR, ",", satir}); pos++; }
        else if (c == '(') { tokenlar.push_back({TokenTur::PARANTEZ_AC, "(", satir}); pos++; }
        else if (c == ')') { tokenlar.push_back({TokenTur::PARANTEZ_KAPA, ")", satir}); pos++; }
        else if (c == '{') { tokenlar.push_back({TokenTur::BLOK_AC, "{", satir}); pos++; }
        else if (c == '}') { tokenlar.push_back({TokenTur::BLOK_KAPA, "}", satir}); pos++; }
        else if (c == '=' || c == '!' || c == '<' || c == '>') {
            std::string op; op += c; pos++;
            if (pos < (int)kaynak.size() && simdiki() == '=') { op += '='; pos++; }
            tokenlar.push_back({TokenTur::OPERATOR, op, satir});
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            std::string op; op += c; pos++;
            tokenlar.push_back({TokenTur::OPERATOR, op, satir});
        }
        else if (c == '#') {
            while (pos < (int)kaynak.size() && simdiki() != '\n') pos++;
        }
        else pos++;
    }

    tokenlar.push_back({TokenTur::DOSYA_SONU, "", satir});
    return tokenlar;
}