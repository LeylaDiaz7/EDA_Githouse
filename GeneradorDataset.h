#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Repositorio.h"
#include "Usuario.h"
#include "Commit.h"
#include "Issue.h"
#include "PullRequest.h"
#include "Rama.h"

using namespace std;

class GeneradorDataset {
private:
    
    static string generarFecha() {
        int dia = rand() % 28 + 1;
        int mes = rand() % 12 + 1;
        int anio = 2024 + rand() % 3; 

        string strDia = dia < 10 ? "0" + to_string(dia) : to_string(dia);
        string strMes = mes < 10 ? "0" + to_string(mes) : to_string(mes);

        return strDia + "/" + strMes + "/" + to_string(anio);
    }

public:
    static void poblarRepositorio(Repositorio* repo, int cantCommits, int cantIssues, int cantPRs) {
        srand((unsigned)time(0));

        string usuariosNombres[] = { "michael", "leyla", "valeria", "juan", "carlos", "ana", "luis", "maria", "pedro", "sofia" };
        string archivos[] = { "main.cpp", "Utils.h", "Gestor.cpp", "Login.h", "index.html", "style.css", "App.java", "Database.sql" };
        string etiquetas[] = { "Bug", "Mejora", "Documentacion", "Urgente", "Testing", "Diseno" };
        string mensajesCommit[] = { "Correccion de bug en modulo", "Optimizacion de codigo", "Refactorizacion de", "Actualizacion de dependencias", "Se agrega nueva vista" };
        string titulosPR[] = { "Feature: Login module", "Bugfix: Null pointer exception", "Hotfix: DB Crash", "Docs: Update readme", "Refactor: Cleanup UI" };
        string ramasNombres[] = { "main", "develop", "feature/auth", "bugfix/ui", "hotfix/v1.1", "feature/dataset" };

        cout << "\n>>> [GeneradorDataset] Iniciando inyeccion masiva de datos...\n";

        // 1. Poblar ramas
        for (int i = 0; i < 6; i++) {
            Rama* r = new Rama(i + 1, generarFecha(), ramasNombres[i]);
            repo->getRamas()->insertar(r);
        }

        // 2. Poblar commits
        for (int i = 0; i < cantCommits; i++) {
            string userStr = usuariosNombres[rand() % 10];
            Usuario* autor = new Usuario(i + 1000, generarFecha(), userStr, userStr + "@mail.com", "Developer " + userStr, generarFecha());

            string msj = mensajesCommit[rand() % 5] + " " + archivos[rand() % 8];
            string arch = archivos[rand() % 8];

            Commit* c = new Commit(i + 100, generarFecha(), "", msj, autor, nullptr, arch);
            repo->agregarCommit(c);
        }

        // 3. Poblar issues
        for (int i = 0; i < cantIssues; i++) {
            string titulo = "Issue autogenerado #" + to_string(rand() % 9999);
            string desc = "Se detecto un comportamiento inesperado en produccion.";
            string etiqueta = etiquetas[rand() % 6];
            int prioridad = rand() % 3 + 1;

            Issue* issue = new Issue(i + 200, generarFecha(), titulo, desc, etiqueta, prioridad);
            repo->agregarIssue(issue);
        }

        // 4. Poblar Pull Requests
        for (int i = 0; i < cantPRs; i++) {
            string titulo = titulosPR[rand() % 5] + " #" + to_string(rand() % 1000);
            string rO = ramasNombres[rand() % 6];
            string rD = "develop";
            int prio = rand() % 3 + 1;

            string usrA = usuariosNombres[rand() % 10];
            string usrR = usuariosNombres[rand() % 10];

            Usuario autor(i + 300, generarFecha(), usrA, usrA + "@mail.com", "Dev " + usrA, generarFecha());
            Usuario revisor(i + 400, generarFecha(), usrR, usrR + "@mail.com", "Rev " + usrR, generarFecha());

            PullRequest* pr = new PullRequest(i + 500, generarFecha(), titulo, rO, rD, "abierto", prio, autor, revisor);
            repo->agregarPullRequest(pr);
        }

        // 5. POBLAR EL ARBOL AVL CON ARCHIVOS
        string archivosDataset[] = {
            "api_v1.py", "server.js", "styles.css", "index.html",
        "database.sql", "script.sh", "main.java", "utils.py",
        "config.yml", "auth.cpp", "router.go", "models.py",
        "views.js", "test_main.cpp", "README.md"
        };

        int totalArchivos = sizeof(archivosDataset) / sizeof(archivosDataset[0]);

        for (int i = 0; i < 15; i++) {
            string nombreArch = archivosDataset[i];
            string contenido = "// Codigo generado para " + nombreArch;

            Archivo* a = new Archivo(nombreArch, contenido);
            repo->agregarArchivo(a);
        }

        // Resumen
        cout << ">>> [OK] Dataset generado exitosamente.\n";
        cout << "    - Commits inyectados: " << cantCommits << "\n";
        cout << "    - Issues inyectados: " << cantIssues << "\n";
        cout << "    - Pull Requests inyectados: " << cantPRs << "\n";
        cout << "    - Archivos insertados en AVL: " << totalArchivos << "\n";
        system("pause");
    }
};