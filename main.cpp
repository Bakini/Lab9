#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <queue>

std::vector<std::vector<int>> create_matrix(size_t n,int prob){
    std::vector<std::vector<int>> matrix(n,std::vector<int>(n,0));

    for(size_t i=0;i<n;i++){
        for(size_t j=i+1;j<n;j++){
            int value=rand()%100<prob;
            matrix[i][j]=value;
            matrix[j][i]=value;
        }
    }
    return matrix;
}

void print_matrix(const std::vector<std::vector<int>>& matrix){
    for(size_t i=0;i<matrix.size();i++){
        for(size_t j=0;j<matrix[i].size();j++){
            std::cout<<matrix[i][j]<<" ";
        }
        std::cout<<"\n";
    }
}

std::vector<std::vector<int>> create_spisok(const std::vector<std::vector<int>>& matrix){
    std::vector<std::vector<int>> neighbors(matrix.size());

    for(size_t i=0;i<matrix.size();i++){
        for(size_t j=0;j<matrix[i].size();j++){
            if(matrix[i][j]==1)neighbors[i].push_back(j+1);
        }
    }
    return neighbors;
}

void print_spisok(const std::vector<std::vector<int>>& neighbors){
    for(size_t i=0;i<neighbors.size();i++){
        std::cout<<i+1<<": ";

        for(int schet:neighbors[i]){
            std::cout<<schet<<" ";
        }
        std::cout<<"\n";
    }
}

void BFSD(const std::vector<std::vector<int>>& matrix,std::vector<int>& DIST,size_t start){
    std::queue<size_t> Q;
    Q.push(start);
    DIST[start]=0;

    while(!Q.empty()){
        size_t v=Q.front();
        Q.pop();

        for(size_t i=0;i<matrix.size();i++){
            if(matrix[v][i]==1&&DIST[i]==-1){
                DIST[i]=DIST[v]+1;
                Q.push(i);
            }
        }
    }
}

void BFSD_spisok(const std::vector<std::vector<int>>& spisok,std::vector<int>& DIST,size_t start){
    std::queue<size_t> Q;
    Q.push(start);
    DIST[start]=0;

    while(!Q.empty()){
        size_t v=Q.front();
        Q.pop();

        for(int neighbor:spisok[v]){
            size_t i=neighbor-1;

            if(DIST[i]==-1){
                DIST[i]=DIST[v]+1;
                Q.push(i);
            }
        }
    }
}

void DFSD(const std::vector<std::vector<int>>& matrix,std::vector<int>& DIST,size_t v){
    for(size_t i=0;i<matrix.size();i++){
        if(matrix[v][i]==1){
            if(DIST[i]==-1||DIST[i]>DIST[v]+1){
                DIST[i]=DIST[v]+1;
                DFSD(matrix,DIST,i);
            }
        }
    }
}

void DFSD_spisok(const std::vector<std::vector<int>>& spisok,std::vector<int>& DIST,size_t v){
    for(int neighbor:spisok[v]){
        size_t i=neighbor-1;

        if(DIST[i]==-1||DIST[i]>DIST[v]+1){
            DIST[i]=DIST[v]+1;
            DFSD_spisok(spisok,DIST,i);
        }
    }
}

void print_distance(const std::vector<int>& DIST){
    std::cout<<"Вершина Расстояние\n";

    for(size_t i=0;i<DIST.size();i++){
        std::cout<<i+1<<"       "<<DIST[i]<<"\n";
    }
}

double measure_time(const std::vector<std::vector<int>>& graph,size_t start,int method){
    std::vector<int> DIST(graph.size(),-1);
    DIST[start]=0;
    clock_t begin=clock();

    if(method==1)BFSD(graph,DIST,start);
    else if(method==2)DFSD(graph,DIST,start);
    else if(method==3)BFSD_spisok(graph,DIST,start);
    else DFSD_spisok(graph,DIST,start);

    clock_t end=clock();
    return static_cast<double>(end-begin)/CLOCKS_PER_SEC;
}

int main(){
    srand(static_cast<unsigned>(time(nullptr)));

    int n;
    std::cout<<"Введите количество вершин: ";

    if(!(std::cin>>n)||n<=0){
        std::cout<<"НЕВЕРНЫЙ РАЗМЕР\n";
        return 1;
    }

    int prob;
    std::cout<<"Введите вероятность ребра от 0 до 100: ";

    if(!(std::cin>>prob)||prob<0||prob>100){
        std::cout<<"НЕВЕРНАЯ ВЕРОЯТНОСТЬ\n";
        return 1;
    }

    std::vector<std::vector<int>> matrix=create_matrix(n,prob);

    std::cout<<"\nМАТРИЦА СМЕЖНОСТИ:\n";
    print_matrix(matrix);

    std::vector<std::vector<int>> spisok=create_spisok(matrix);

    std::cout<<"\nСПИСОК СМЕЖНОСТИ:\n";
    print_spisok(spisok);

    int start;
    std::cout<<"\nВведите вершину для поиска расстояний от 1 до "<<n<<": ";

    if(!(std::cin>>start)||start<1||start>n){
        std::cout<<"НЕВЕРНЫЙ НОМЕР ВЕРШИНЫ\n";
        return 1;
    }

    std::cout<<"\n-1 означает, что вершина недостижима\n";

    std::vector<int> DIST(n,-1);

    std::cout<<"\nРАССТОЯНИЯ BFS ПО МАТРИЦЕ:\n";
    BFSD(matrix,DIST,start-1);
    print_distance(DIST);

    DIST.assign(n,-1);

    std::cout<<"\nРАССТОЯНИЯ BFS ПО СПИСКУ:\n";
    BFSD_spisok(spisok,DIST,start-1);
    print_distance(DIST);

    DIST.assign(n,-1);
    DIST[start-1]=0;

    std::cout<<"\nРАССТОЯНИЯ DFS ПО МАТРИЦЕ:\n";
    DFSD(matrix,DIST,start-1);
    print_distance(DIST);

    DIST.assign(n,-1);
    DIST[start-1]=0;

    std::cout<<"\nРАССТОЯНИЯ DFS ПО СПИСКУ:\n";
    DFSD_spisok(spisok,DIST,start-1);
    print_distance(DIST);

    std::cout<<"\nСРАВНЕНИЕ ПРОЦЕССОРНОГО ВРЕМЕНИ В СЕКУНДАХ:\n";
    std::cout<<"Вершины\t\tBFS матрица\tDFS матрица\tBFS список\tDFS список\n";

    for(size_t k=1;k<=3;k++){
        size_t count=static_cast<size_t>(n)*k;

        std::vector<std::vector<int>> test_matrix=create_matrix(count,prob);
        std::vector<std::vector<int>> test_spisok=create_spisok(test_matrix);

        double bfs_matrix_time=measure_time(test_matrix,start-1,1);
        double dfs_matrix_time=measure_time(test_matrix,start-1,2);
        double bfs_list_time=measure_time(test_spisok,start-1,3);
        double dfs_list_time=measure_time(test_spisok,start-1,4);

        std::cout<<count<<"\t\t"<<bfs_matrix_time<<"\t\t"<<dfs_matrix_time<<"\t\t"<<bfs_list_time<<"\t\t"<<dfs_list_time<<"\n";
    }

    return 0;
}