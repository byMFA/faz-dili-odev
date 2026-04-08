#include "transpiler.h"
#include <stdexcept>
#include <map>

static const std::map<std::string, std::string> TIP_MAP = {
    {"tamsayi", "int"},
    {"ondalik", "double"},
    {"metin", "std::string"},
    {"mantiksal", "bool"}
};

Transpiler::Transpiler(const std::vector<Token>& t) : tokenlar(t), pos(0) {}

Token& Transpiler::simdiki() {
    return tokenlar[pos];
}

Token& Transpiler::ilerle() {
    Token& t = tokenlar[pos];
    if (pos < (int)tokenlar.size() - 1) pos++;
    return t;
}

bool Transpiler::kontrol(TokenTur tur, const std::string& deger) {
    if (simdiki().tur != tur) return false;
    if (!deger.empty() && simdiki().deger != deger) return false;
    return true;
}

std::string Transpiler::ifade_cumlesi() {
    std::string s;
    while (!kontrol(TokenTur::NOKTALIVIGUL) &&
           !kontrol(TokenTur::SATIR_SONU) &&
           !kontrol(TokenTur::BLOK_AC) &&
           !kontrol(TokenTur::BLOK_KAPA) &&
           !kontrol(TokenTur::DOSYA_SONU)) {
        Token& t = ilerle();
        if (t.deger == "ve") s += " && ";
        else if (t.deger == "veya") s += " || ";
        else if (t.deger == "dogru") s += "true";
        else if (t.deger == "yanlis") s += "false";
        else if (t.tur == TokenTur::METIN) s += "\"" + t.deger + "\"";
        else s += t.deger;
    }
    return s;
}

std::string Transpiler::yaz_cevir() {
    ilerle(); // 'yaz' atla
    bool parantez = kontrol(TokenTur::PARANTEZ_AC);
    if (parantez) ilerle();

    std::string ifade;
    while (!kontrol(TokenTur::NOKTALIVIGUL) &&
           !kontrol(TokenTur::SATIR_SONU) &&
           !kontrol(TokenTur::DOSYA_SONU) &&
           !(parantez && kontrol(TokenTur::PARANTEZ_KAPA))) {
        Token& t = ilerle();
        if (t.tur == TokenTur::METIN) ifade += "std::string(\"" + t.deger + "\")";
        else ifade += t.deger;
    }
    if (parantez && kontrol(TokenTur::PARANTEZ_KAPA)) ilerle();
    return "std::cout << " + ifade + " << std::endl;\n";
}

std::string Transpiler::oku_cevir() {
    ilerle(); // 'oku' atla
    bool parantez = kontrol(TokenTur::PARANTEZ_AC);
    if (parantez) ilerle();
    std::string degisken = ilerle().deger;
    if (parantez && kontrol(TokenTur::PARANTEZ_KAPA)) ilerle();
    return "std::cin >> " + degisken + ";\n";
}

std::string Transpiler::degisken_cevir() {
    std::string tip = TIP_MAP.at(ilerle().deger);
    std::string ad = ilerle().deger;
    std::string sonuc = tip + " " + ad;
    if (kontrol(TokenTur::OPERATOR, "=")) {
        ilerle();
        std::string deger;
        while (!kontrol(TokenTur::NOKTALIVIGUL) &&
               !kontrol(TokenTur::SATIR_SONU) &&
               !kontrol(TokenTur::DOSYA_SONU)) {
            Token& t = ilerle();
            if (t.tur == TokenTur::METIN) deger += "\"" + t.deger + "\"";
            else if (t.deger == "dogru") deger += "true";
            else if (t.deger == "yanlis") deger += "false";
            else deger += t.deger;
        }
        sonuc += " = " + deger;
    }
    sonuc += ";\n";
    return sonuc;
}

std::string Transpiler::blok_cevir() {
    std::string s = "{\n";
    if (kontrol(TokenTur::BLOK_AC)) ilerle();
    while (!kontrol(TokenTur::BLOK_KAPA) && !kontrol(TokenTur::DOSYA_SONU)) {
        s += ifade_cevir();
    }
    if (kontrol(TokenTur::BLOK_KAPA)) ilerle();
    s += "}\n";
    return s;
}

std::string Transpiler::eger_cevir() {
    ilerle(); // 'eger' atla
    std::string kosul;
    bool parantez = kontrol(TokenTur::PARANTEZ_AC);
    if (parantez) ilerle();
    while (!(parantez && kontrol(TokenTur::PARANTEZ_KAPA)) &&
           !kontrol(TokenTur::BLOK_AC) &&
           !kontrol(TokenTur::SATIR_SONU) &&
           !kontrol(TokenTur::DOSYA_SONU)) {
        Token& t = ilerle();
        if (t.deger == "ve") kosul += " && ";
        else if (t.deger == "veya") kosul += " || ";
        else kosul += t.deger;
    }
    if (parantez && kontrol(TokenTur::PARANTEZ_KAPA)) ilerle();
    while (kontrol(TokenTur::SATIR_SONU)) ilerle();

    std::string sonuc = "if (" + kosul + ") ";
    sonuc += blok_cevir();

    while (kontrol(TokenTur::SATIR_SONU)) ilerle();
    if (kontrol(TokenTur::ANAHTAR, "degilse")) {
        ilerle();
        while (kontrol(TokenTur::SATIR_SONU)) ilerle();
        sonuc += "else ";
        sonuc += blok_cevir();
    }
    return sonuc;
}

std::string Transpiler::iken_cevir() {
    ilerle(); // 'iken' atla
    std::string kosul;
    bool parantez = kontrol(TokenTur::PARANTEZ_AC);
    if (parantez) ilerle();
    while (!(parantez && kontrol(TokenTur::PARANTEZ_KAPA)) &&
           !kontrol(TokenTur::BLOK_AC) &&
           !kontrol(TokenTur::SATIR_SONU) &&
           !kontrol(TokenTur::DOSYA_SONU)) {
        Token& t = ilerle();
        if (t.deger == "ve") kosul += " && ";
        else if (t.deger == "veya") kosul += " || ";
        else kosul += t.deger;
    }
    if (parantez && kontrol(TokenTur::PARANTEZ_KAPA)) ilerle();
    while (kontrol(TokenTur::SATIR_SONU)) ilerle();
    return "while (" + kosul + ") " + blok_cevir();
}

std::string Transpiler::tekrarla_cevir() {
    ilerle(); // 'tekrarla' atla
    bool parantez = kontrol(TokenTur::PARANTEZ_AC);
    if (parantez) ilerle();

    // init: tamsayi i = 1
    std::string tip = "";
    auto it = TIP_MAP.find(simdiki().deger);
    if (it != TIP_MAP.end()) {
        tip = it->second + " ";
        ilerle();
    }
    std::string ad = ilerle().deger;
    ilerle(); // = atla
    std::string baslangic = ilerle().deger;
    std::string init = tip + ad + " = " + baslangic;

    ilerle(); // ; atla

    // kosul: i <= 10
    std::string kosul;
    while (!kontrol(TokenTur::NOKTALIVIGUL) && !kontrol(TokenTur::DOSYA_SONU)) {
        kosul += ilerle().deger;
    }
    ilerle(); // ; atla

    // artis: i = i + 1
    std::string artis;
    while (!kontrol(TokenTur::PARANTEZ_KAPA) &&
           !kontrol(TokenTur::BLOK_AC) &&
           !kontrol(TokenTur::DOSYA_SONU)) {
        artis += ilerle().deger;
    }
    if (parantez && kontrol(TokenTur::PARANTEZ_KAPA)) ilerle();
    while (kontrol(TokenTur::SATIR_SONU)) ilerle();

    return "for (" + init + "; " + kosul + "; " + artis + ") " + blok_cevir();
}

std::string Transpiler::fonksiyon_cevir() {
    ilerle(); // 'fonksiyon' atla
    std::string ad = ilerle().deger;
    std::string parametreler;
    if (kontrol(TokenTur::PARANTEZ_AC)) {
        ilerle();
        bool ilk = true;
        while (!kontrol(TokenTur::PARANTEZ_KAPA) && !kontrol(TokenTur::DOSYA_SONU)) {
            if (!ilk) parametreler += ", ";
            auto it = TIP_MAP.find(simdiki().deger);
            if (it != TIP_MAP.end()) {
                parametreler += it->second + " ";
                ilerle();
            }
            if (!kontrol(TokenTur::PARANTEZ_KAPA)) {
                parametreler += ilerle().deger;
                ilk = false;
            }
        }
        if (kontrol(TokenTur::PARANTEZ_KAPA)) ilerle();
    }
    while (kontrol(TokenTur::SATIR_SONU)) ilerle();
    return "int " + ad + "(" + parametreler + ") " + blok_cevir();
}

std::string Transpiler::dondur_cevir() {
    ilerle(); // 'dondur' atla
    std::string deger = ifade_cumlesi();
    return "return " + deger + ";\n";
}

std::string Transpiler::ifade_cevir() {
    while (kontrol(TokenTur::SATIR_SONU)) ilerle();
    if (kontrol(TokenTur::DOSYA_SONU)) return "";

    std::string deger = simdiki().deger;

    if (deger == "tamsayi" || deger == "ondalik" || deger == "metin" || deger == "mantiksal")
        return degisken_cevir();
    if (deger == "yaz") return yaz_cevir();
    if (deger == "oku") return oku_cevir();
    if (deger == "eger") return eger_cevir();
    if (deger == "iken") return iken_cevir();
    if (deger == "tekrarla") return tekrarla_cevir();
    if (deger == "fonksiyon") return fonksiyon_cevir();
    if (deger == "dondur") return dondur_cevir();

    std::string satir_icerik;
    while (!kontrol(TokenTur::NOKTALIVIGUL) &&
           !kontrol(TokenTur::SATIR_SONU) &&
           !kontrol(TokenTur::DOSYA_SONU) &&
           !kontrol(TokenTur::BLOK_KAPA)) {
        Token& t = ilerle();
        satir_icerik += t.deger;
    }
    if (kontrol(TokenTur::NOKTALIVIGUL)) ilerle();
    if (satir_icerik.empty()) return "";
    return satir_icerik + ";\n";
}

std::string Transpiler::program_cevir() {
    std::string fonksiyonlar;
    std::string ana_kod;

    while (!kontrol(TokenTur::DOSYA_SONU)) {
        while (kontrol(TokenTur::SATIR_SONU)) ilerle();
        if (kontrol(TokenTur::DOSYA_SONU)) break;

        if (simdiki().deger == "fonksiyon") {
            fonksiyonlar += fonksiyon_cevir() + "\n";
        } else {
            ana_kod += "    " + ifade_cevir();
        }
    }

    return "#include <iostream>\n#include <string>\n\n" +
           fonksiyonlar +
           "int main() {\n" +
           ana_kod +
           "    return 0;\n}\n";
}

std::string Transpiler::cevir() {
    return program_cevir();
}