#include "Stable.h"

#include "bestshaft_sparse_solver.h"

void Element::calculate_stiffness_matrix( const Eigen::Matrix<double, 6, 6> &D,
                                          std::vector< Eigen::Triplet<double> > &triplets )
{
    Eigen::Vector4d x, y, z;
    x << nodes_x[nodes_ids[0]], nodes_x[nodes_ids[1]], nodes_x[nodes_ids[2]], nodes_x[nodes_ids[3]];
    y << nodes_y[nodes_ids[0]], nodes_y[nodes_ids[1]], nodes_y[nodes_ids[2]], nodes_y[nodes_ids[3]];
    z << nodes_z[nodes_ids[0]], nodes_z[nodes_ids[1]], nodes_z[nodes_ids[2]], nodes_z[nodes_ids[3]];

    //std::cout << "\n\nnodes_x:\n" << x;
    //std::cout << "\n\nnodes_y:\n" << y;
    //std::cout << "\n\nnodes_z:\n" << z;

    Eigen::Matrix4d C;
    C << Eigen::Vector4d( 1.0, 1.0, 1.0, 1.0 ), x, y, z;
    //std::cout << "\n\nC before inverse:\n" << C;

    Eigen::Matrix4d IC = C.inverse();
    //std::cout << "\n\nC after inverse:\n" << IC;

    //std::cout << "\n\nB:\n" << B;

    // заполнение градиентной матрицы
    for ( int i = 0; i < 4; i++ )
    {
        // 1-я строка
        B( 0, 3 * i + 0 ) = IC( 1, i );
        B( 0, 3 * i + 1 ) = 0.0;
        B( 0, 3 * i + 2 ) = 0.0;

        // 2-я строка
        B( 1, 3 * i + 0 ) = 0.0;
        B( 1, 3 * i + 1 ) = IC( 2, i );
        B( 1, 3 * i + 2 ) = 0.0;

        // 3-я строка
        B( 2, 3 * i + 0 ) = 0.0;
        B( 2, 3 * i + 1 ) = 0.0;
        B( 2, 3 * i + 2 ) = IC( 3, i );

        // 4-я строка
        B( 3, 3 * i + 0 ) = IC( 2, i );
        B( 3, 3 * i + 1 ) = IC( 1, i );
        B( 3, 3 * i + 2 ) = 0.0;

        // 5-я строка
        B( 4, 3 * i + 0 ) = 0.0;
        B( 4, 3 * i + 1 ) = IC( 3, i );
        B( 4, 3 * i + 2 ) = IC( 2, i );

        // 6-я строка
        B( 5, 3 * i + 0 ) = IC( 3, i );
        B( 5, 3 * i + 1 ) = 0.0;
        B( 5, 3 * i + 2 ) = IC( 1, i );
    }

    //std::cout << "\n\nB:\n" << B;
    //std::cout << "\n\n";

    double element_volume = std::abs( C.determinant() ) / 6.0;
    Eigen::Matrix<double, 12, 12> K = B.transpose() * D * B * element_volume;

    //std::cout << "\n\nelement volume:\n" << element_volume;
    //std::cout << "\n\n";

    //std::cout << "\n\nK:\n" << K;
    //std::cout << "\n\n";

    for ( int i = 0; i < 4; i++ )
    {
        for ( int j = 0; j < 4; j++ )
        {
            // x
            Eigen::Triplet<double> triplet_11( 3 * nodes_ids[i] + 0, 3 * nodes_ids[j] + 0, K( 3 * i + 0, 3 * j + 0 ) );
            Eigen::Triplet<double> triplet_12( 3 * nodes_ids[i] + 0, 3 * nodes_ids[j] + 1, K( 3 * i + 0, 3 * j + 1 ) );
            Eigen::Triplet<double> triplet_13( 3 * nodes_ids[i] + 0, 3 * nodes_ids[j] + 2, K( 3 * i + 0, 3 * j + 2 ) );

            // y
            Eigen::Triplet<double> triplet_21( 3 * nodes_ids[i] + 1, 3 * nodes_ids[j] + 0, K( 3 * i + 1, 3 * j + 0 ) );
            Eigen::Triplet<double> triplet_22( 3 * nodes_ids[i] + 1, 3 * nodes_ids[j] + 1, K( 3 * i + 1, 3 * j + 1 ) );
            Eigen::Triplet<double> triplet_23( 3 * nodes_ids[i] + 1, 3 * nodes_ids[j] + 2, K( 3 * i + 1, 3 * j + 2 ) );

            // z
            Eigen::Triplet<double> triplet_31( 3 * nodes_ids[i] + 2, 3 * nodes_ids[j] + 0, K( 3 * i + 2, 3 * j + 0 ) );
            Eigen::Triplet<double> triplet_32( 3 * nodes_ids[i] + 2, 3 * nodes_ids[j] + 1, K( 3 * i + 2, 3 * j + 1 ) );
            Eigen::Triplet<double> triplet_33( 3 * nodes_ids[i] + 2, 3 * nodes_ids[j] + 2, K( 3 * i + 2, 3 * j + 2 ) );

            triplets.push_back( triplet_11 );
            triplets.push_back( triplet_12 );
            triplets.push_back( triplet_13 );

            triplets.push_back( triplet_21 );
            triplets.push_back( triplet_22 );
            triplets.push_back( triplet_23 );

            triplets.push_back( triplet_31 );
            triplets.push_back( triplet_32 );
            triplets.push_back( triplet_33 );
        }
    }
}

void SetConstraints( Eigen::SparseMatrix<double>::InnerIterator &it, int index )
{
    if ( it.row() == index || it.col() == index )
        it.valueRef() = it.row() == it.col() ? 1.0 : 0.0;
}

void ApplyConstraints( Eigen::SparseMatrix<double> &K, const std::vector<Constraint> &constraints )
{
    std::vector<unsigned long long> indices_to_constraint;

    //    std::vector<Constraint>::const_iterator it = constraints.begin(), end = constraints.end();
    //    #pragma omp parallel for

    for ( std::vector<Constraint>::const_iterator it = constraints.begin(), end = constraints.end(); it != end; it++ )
    {
        if ( it->type & Constraint::UX )
            indices_to_constraint.push_back( 3 * it->node + 0 );

        if ( it->type & Constraint::UY )
            indices_to_constraint.push_back( 3 * it->node + 1 );

        if ( it->type & Constraint::UZ )
            indices_to_constraint.push_back( 3 * it->node + 2 );
    }

    for ( int k = 0; k < K.outerSize(); k++ )
    {
        for ( Eigen::SparseMatrix<double>::InnerIterator it( K, k ); it; ++it )
        {
            #pragma omp parallel for

            for ( long long i = 0; i < indices_to_constraint.size(); i++ )
                SetConstraints( it, indices_to_constraint[i] );

            //            for ( std::vector<unsigned long long>::iterator id_it = indices_to_constraint.begin(),
            //                    id_end = indices_to_constraint.end(); id_it != id_end; id_it++ )
            //                SetConstraints( it, *id_it );
        }
    }
}

int test( int a, int b )
{
    return a + b;
}
