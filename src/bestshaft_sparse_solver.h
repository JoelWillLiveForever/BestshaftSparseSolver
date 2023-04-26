#pragma once

// структура описывающая конечный элемент
struct Element
{
    // TODO: аргументы подогнать под 3D вариант
    void calculate_stiffness_matrix( const Eigen::Matrix<double, 6, 6> &D,
                                     std::vector< Eigen::Triplet<double> >
                                     &triplets );   //  рассчёт локальной матрицы жёсткости

    Eigen::Matrix<double, 6, 12>
    B;      // градиентная матрица, 4 элемента и 3 степени свободы у каждого (x, y, z)
    unsigned long long nodes_ids[4];    // индексы узлов конечного элемента (тетраэдр)
};

// структура для закреплений
struct Constraint
{
    enum Type
    {
        UFREE   = 0b000,
        UX      = 0b001,
        UY      = 0b010,
        UZ      = 0b100,
        UXYZ    = UX | UY | UZ,     // 0b111
        UXY     = UX | UY,          // 0b011
        UXZ     = UX | UZ,          // 0b101
        UYZ     = UY | UZ           // 0b110
    };

    unsigned long long node;        // индекс узла
    Type type;                      // ограничение узла
};

extern unsigned long long  nodes_count;

extern Eigen::VectorXd nodes_x;
extern Eigen::VectorXd nodes_y;
extern Eigen::VectorXd nodes_z;

extern Eigen::VectorXd loads;

extern std::vector< Element >      elements;
extern std::vector< Constraint >   constraints;

void SetConstraints( Eigen::SparseMatrix<double>::InnerIterator &it, int index );
void ApplyConstraints( Eigen::SparseMatrix<double> &K, const std::vector<Constraint> &constraints );

int test( int a, int b );
