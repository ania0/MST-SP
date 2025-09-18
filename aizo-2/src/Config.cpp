#include "Config.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static void trim(char *s) {
    // usuwa białe znaki z początku i końca
    char *end;
    while (*s==' '||*s=='\t'||*s=='\r'||*s=='\n') s++;
    if (*s==0) return;
    end = s + strlen(s) - 1;
    while (end > s && (*end==' '||*end=='\t'||*end=='\r'||*end=='\n')) end--;
    *(end+1) = 0;
}

bool parseConfig(const char *path, Config *cfg) {
    printf("Szukam pliku konfiguracyjnego w: %s\n", path);
    FILE *f = fopen(path, "r");
    if (!f) return false;
    //wartości domyślne
    memset(cfg, 0, sizeof(Config));
    cfg->fromFile = false;
    cfg->problem  = MST;
    cfg->showGraph = cfg->showProgress = cfg->useSeed = cfg->validate = cfg->simulationMode = false;
    cfg->startVertex = -1;             // domyślny wierzchołek startowy
    strncpy(cfg->csvPrefix, "out", sizeof(cfg->csvPrefix)-1);

    char line[512];
    while (fgets(line, sizeof(line), f)) {
        char *p = strchr(line, '#');
        if (p) *p = 0;
        char *eq = strchr(line, '=');
        if (!eq) continue;
        *eq = 0;
        char *key = line, *val = eq+1;
        trim(key); trim(val);
        if (strcmp(key,"FROMFILE")==0)
            cfg->fromFile = (strcmp(val,"true")==0 || strcmp(val,"1")==0);
        else if (strcmp(key,"FILENAME")==0)
            strncpy(cfg->filename, val, sizeof(cfg->filename)-1);
        else if (strcmp(key,"SIMULATION_MODE")==0)
            cfg->simulationMode = (strcmp(val,"true")==0||strcmp(val,"1")==0);
        else if (strcmp(key,"VALIDATE")==0)
            cfg->validate = (strcmp(val,"true")==0||strcmp(val,"1")==0);
        else if (strcmp(key,"PROBLEM")==0)
            cfg->problem = (strcmp(val,"SP")==0 ? SP : MST);
        else if (strcmp(key,"VERTICES")==0) {
            cfg->vertCount = 0;
            char *tok = strtok(val, ",");
            while (tok && cfg->vertCount<7) {
                cfg->vertices[cfg->vertCount++] = atoi(tok);
                tok = strtok(NULL, ",");
            }
        }
        else if (strcmp(key,"DENSITIES")==0) {
            cfg->densCount = 0;
            char *tok = strtok(val, ",");
            while (tok && cfg->densCount<3) {
                cfg->densities[cfg->densCount++] = atoi(tok);
                tok = strtok(NULL, ",");
            }
        }
        else if (strcmp(key,"INSTANCES_PER_RUN")==0)
            cfg->instancesPerRun = atoi(val);
        else if (strcmp(key,"ALGORITHMS")==0) {
            cfg->algCount=0;
            char *tok=strtok(val,",");
            while(tok && cfg->algCount<4){
                if(strcmp(tok,"PRIM")==0) cfg->algorithms[cfg->algCount++]=PRIM;
                else if(strcmp(tok,"KRUSKAL")==0) cfg->algorithms[cfg->algCount++]=KRUSKAL;
                else if(strcmp(tok,"DIJKSTRA")==0) cfg->algorithms[cfg->algCount++]=DIJKSTRA;
                else if(strcmp(tok,"BELLMANFORD")==0) cfg->algorithms[cfg->algCount++]=BELLMANFORD;
                tok=strtok(NULL,",");
            }
        }
        else if (strcmp(key,"REPRESENTATIONS")==0) {
            cfg->repCount=0;
            char *tok=strtok(val,",");
            while(tok && cfg->repCount<2){
                if(strcmp(tok,"MATRIX")==0) cfg->reps[cfg->repCount++]=MATRIX;
                else if(strcmp(tok,"LIST")==0)  cfg->reps[cfg->repCount++]=LIST;
                tok=strtok(NULL,",");
            }
        }
        else if (strcmp(key,"SHOW_GRAPH")==0)
            cfg->showGraph = (strcmp(val,"true")==0||strcmp(val,"1")==0);
        else if (strcmp(key,"SHOW_PROGRESS")==0)
            cfg->showProgress = (strcmp(val,"true")==0||strcmp(val,"1")==0);
        else if (strcmp(key,"FULL_OUTPUT_LIMIT")==0)
            cfg->fullOutputLimit = atoi(val);
        else if (strcmp(key,"CSV_PREFIX")==0)
            strncpy(cfg->csvPrefix, val, sizeof(cfg->csvPrefix)-1);
        else if (strcmp(key,"START_VERTEX")==0)
            cfg->startVertex = atoi(val);
        else if (strcmp(key,"RANDOM_SEED")==0) {
            cfg->useSeed = true;
            cfg->seed = (unsigned)strtoul(val, NULL, 10);
        }
    }
    fclose(f);
    return true;
}
