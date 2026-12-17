#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct Resumen {
    std::size_t lineas = 0;
    std::size_t palabras = 0;
    std::size_t bytes = 0;
    std::size_t bytesSinEspacios = 0;
    std::size_t vocales = 0;
    std::size_t digitos = 0;
};

static void procesarLinea(const std::string& linea,
                          Resumen& resumen,
                          std::map<std::string, std::size_t>& frecuencia) {
    resumen.lineas++;
    resumen.bytes += linea.size();
    std::string palabra;

    for (unsigned char caracter : linea) {
        if (!std::isspace(caracter)) {
            resumen.bytesSinEspacios++;
        }
        if (std::isdigit(caracter)) {
            resumen.digitos++;
        }

        const unsigned char minuscula = static_cast<unsigned char>(std::tolower(caracter));
        if (minuscula == 'a' || minuscula == 'e' || minuscula == 'i' ||
            minuscula == 'o' || minuscula == 'u') {
            resumen.vocales++;
        }

        if (std::isalnum(caracter)) {
            palabra.push_back(static_cast<char>(minuscula));
        } else if (!palabra.empty()) {
            frecuencia[palabra]++;
            resumen.palabras++;
            palabra.clear();
        }
    }

    if (!palabra.empty()) {
        frecuencia[palabra]++;
        resumen.palabras++;
    }
}

int main() {
    std::cout << "ANALIZADOR DE TEXTO - C++17\n";
    std::cout << "Escribe o pega el texto que deseas analizar.\n";
    std::cout << "Cuando termines, escribe :fin en una línea aparte.\n\n";

    Resumen resumen;
    std::map<std::string, std::size_t> frecuencia;
    std::string linea;

    while (std::getline(std::cin, linea)) {
        if (linea == ":fin") {
            break;
        }
        procesarLinea(linea, resumen, frecuencia);
    }

    std::cout << "\n========== RESULTADOS ==========\n";
    std::cout << "Líneas ingresadas:       " << resumen.lineas << '\n';
    std::cout << "Palabras (tokens):       " << resumen.palabras << '\n';
    std::cout << "Bytes totales:           " << resumen.bytes << '\n';
    std::cout << "Bytes sin espacios:      " << resumen.bytesSinEspacios << '\n';
    std::cout << "Vocales ASCII:           " << resumen.vocales << '\n';
    std::cout << "Dígitos:                 " << resumen.digitos << '\n';

    std::vector<std::pair<std::string, std::size_t>> ranking(
        frecuencia.begin(), frecuencia.end());
    std::sort(ranking.begin(), ranking.end(),
              [](const auto& izquierda, const auto& derecha) {
                  if (izquierda.second != derecha.second) {
                      return izquierda.second > derecha.second;
                  }
                  return izquierda.first < derecha.first;
              });

    std::cout << "\nPalabras más repetidas:\n";
    if (ranking.empty()) {
        std::cout << "(No se ingresaron palabras)\n";
    } else {
        const std::size_t limite = std::min<std::size_t>(5, ranking.size());
        for (std::size_t i = 0; i < limite; i++) {
            std::cout << std::setw(2) << (i + 1) << ". "
                      << ranking[i].first << " - "
                      << ranking[i].second << " vez/veces\n";
        }
    }
    return 0;
}
