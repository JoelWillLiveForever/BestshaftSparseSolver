#if 1
#include "bestshaft_sparse_solver.h"

unsigned long long  nodes_count;

Eigen::VectorXd nodes_x;
Eigen::VectorXd nodes_y;
Eigen::VectorXd nodes_z;

Eigen::VectorXd loads;

std::vector< Element >      elements;
std::vector< Constraint >   constraints;

int verbose_on = 0;
int main( int argc, char **argv )
{
    int num_threads = ::omp_get_max_threads();  // OpenMP
    Eigen::setNbThreads( num_threads );

    std::string input_file_path,
        output_file_path,
        verbose_str;

    if ( argc == 3 )
    {
        input_file_path = argv[1],
        output_file_path = argv[2],
        verbose_str = "";
    }
    else if ( argc == 4 )
    {
        input_file_path = argv[1],
        output_file_path = argv[2],
        verbose_str = argv[3];
    }
    else
    {
        std::cout << "Usage: " << argv[0] << " <input file (*.inp)> <output file (*.vtu)> <Enable verbose (-V) | optional>\n";
        return 1;
    }

    if ( verbose_str == "-V" )
        verbose_on = 1;

    std::ifstream infile( input_file_path );
    //std::ofstream outfile(output_file_path);

    // Чтение коэффициента Пуассона и модуля Юнга
    if ( verbose_on )
        std::cout << "Reading Poisson's Ratio and Young's Modulus...\n";

    double poisson_ratio, young_modulus;
    infile >> poisson_ratio >> young_modulus;

    // Рассчитать матрицу упругости для заданного изотропного трехмерного материала
    // https://en.wikipedia.org/wiki/Hooke%27s_law

    if ( verbose_on )
        std::cout << "Calculate the elasticity matrix for a given isotropic three-dimensional material...\n";

    Eigen::MatrixXd D( 6, 6 );
    D <<
      ( 1.0 - poisson_ratio ), poisson_ratio, poisson_ratio, 0.0, 0.0, 0.0,
      poisson_ratio, ( 1.0 - poisson_ratio ), poisson_ratio, 0.0, 0.0, 0.0,
      poisson_ratio, poisson_ratio, ( 1.0 - poisson_ratio ), 0.0, 0.0, 0.0,
      0.0, 0.0, 0.0, ( ( 1.0 - 2.0 * poisson_ratio ) / 2.0 ), 0.0, 0.0,
      0.0, 0.0, 0.0, 0.0, ( ( 1.0 - 2.0 * poisson_ratio ) / 2.0 ), 0.0,
      0.0, 0.0, 0.0, 0.0, 0.0, ( ( 1.0 - 2.0 * poisson_ratio ) / 2.0 );
    D *= young_modulus / ( ( 1.0 + poisson_ratio ) * ( 1.0 - 2.0 * poisson_ratio ) );
    ////std::cout << "D: \n" << D << std::endl;

    // read nodes
    if ( verbose_on )
        std::cout << "Reading nodes...\n";

    infile >> nodes_count;
    nodes_x.resize( nodes_count );
    nodes_y.resize( nodes_count );
    nodes_z.resize( nodes_count );

    for ( unsigned int i = 0; i < nodes_count; i++ )
        infile >> nodes_x[i] >> nodes_y[i] >> nodes_z[i];

    // read elements
    if ( verbose_on )
        std::cout << "Reading elements...\n";

    unsigned int element_count;
    infile >> element_count;

    for ( unsigned int i = 0; i < element_count; i++ )
    {
        Element element;
        element.B.setZero();

        infile >> element.nodes_ids[0] >> element.nodes_ids[1] >> element.nodes_ids[2] >> element.nodes_ids[3];

        elements.push_back( element );
    }

    // read constraints
    if ( verbose_on )
        std::cout << "Reading constraints...\n";

    unsigned int constraint_count;
    infile >> constraint_count;

    for ( unsigned int i = 0; i < constraint_count; i++ )
    {
        Constraint constraint;

        int type;
        infile >> constraint.node >> type;
        constraint.type = static_cast<Constraint::Type>( type );

        constraints.push_back( constraint );
    }

    // read loads
    if ( verbose_on )
        std::cout << "Reading loads...\n";

    unsigned int loads_count;

    loads.resize( 3 * nodes_count );
    loads.setZero();

    infile >> loads_count;

    for ( unsigned int i = 0; i < loads_count; i++ )
    {
        unsigned int node;
        double x, y, z;

        infile >> node >> x >> y >> z;

        loads[3 * node + 0] = x;
        loads[3 * node + 1] = y;
        loads[3 * node + 2] = z;
    }

    ////std::cout << "Loads: \n" << loads << std::endl;

    // Рассчитать матрицы жесткости для каждого отдельного элемента
    if ( verbose_on )
        std::cout << "Calculate stiffness matrices for each individual element...\n";

    std::vector< Eigen::Triplet<double> > triplets;

    for ( std::vector<Element>::iterator it = elements.begin(), end = elements.end(); it != end; it++ )
        it->calculate_stiffness_matrix( D, triplets );

    if ( verbose_on )
        std::cout << "Setting the global stiffness matrix...\n";

    Eigen::SparseMatrix<double> globalK( 3 * nodes_count, 3 * nodes_count );
    globalK.setFromTriplets( triplets.begin(), triplets.end() );

    //std::cout << "\n\nglobalK:\n" << globalK;
    //std::cout << "\n\n";

    // Задание ограничений
    if ( verbose_on )
        std::cout << "Setting Constraints...\n";

    ApplyConstraints( globalK, constraints );

    // Запуск решателя
    //std::cout << "\n\nGlobal stiffness matrix:\n";
    //std::cout << static_cast<const Eigen::SparseMatrixBase<Eigen::SparseMatrix<double>>&>(globalK) << std::endl;

    //std::cout << "\n\nLoads vector:\n" << loads << std::endl;

    if ( verbose_on )
        std::cout << "Start solver...\n";

    //Eigen::SimplicialLDLT<Eigen::SparseMatrix<double>> solver(globalK);
    Eigen::BiCGSTAB<Eigen::SparseMatrix<double>> solver( globalK );

    Eigen::VectorXd displacements = solver.solve( loads );

    //std::cout << "\n\nDisplacements vector:\n" << displacements << std::endl;

    //if (verbose_on)
    //std::cout << "Output to outfile...\n";
    //outfile << displacements << std::endl;

    // Расчет напряжений фон Мизеса для каждого конечного элемента
    //std::cout << "\n\nStresses:\n";
    if ( verbose_on )
        std::cout << "Calculation of von Mises stresses for each finite element...\n";

    vtkSmartPointer<vtkDoubleArray> von_mises_array = vtkSmartPointer<vtkDoubleArray>::New();
    von_mises_array->SetName( "von Mises Stress" );

    double G11, G22, G33, G12, G13, G23;

    double max_von_mises = std::numeric_limits<double>::min(),
           sigma_mises;

    for ( std::vector<Element>::iterator it = elements.begin(), end = elements.end(); it != end; it++ )
    {
        Eigen::Matrix<double, 12, 1> delta;
        delta << displacements.segment<3>( 3 * it->nodes_ids[0] ),
              displacements.segment<3>( 3 * it->nodes_ids[1] ),
              displacements.segment<3>( 3 * it->nodes_ids[2] ),
              displacements.segment<3>( 3 * it->nodes_ids[3] );
        Eigen::Vector<double, 6> sigma = D * it->B * delta;

        G11 = sigma[0],   // Gx
        G22 = sigma[1],   // Gy
        G33 = sigma[2],   // Gz
        G23 = sigma[3],   // Gyz
        G13 = sigma[4],   // Gxz
        G12 = sigma[5];   // Gxy

        sigma_mises = 0.5 * ( ::pow( G11 - G22, 2.0 ) + ::pow( G22 - G33, 2.0 ) + ::pow( G33 - G11, 2.0 ) );
        sigma_mises += 3.0 * ( G12 * G12 + G23 * G23 + G13 * G13 );
        sigma_mises = ::sqrt( sigma_mises );

        //std::cout << sigma_mises << std::endl;
        //outfile << sigma_mises << std::endl;

        von_mises_array->InsertNextValue( sigma_mises );

        if ( sigma_mises > max_von_mises )
            max_von_mises = sigma_mises;
    }

    // Записать результат в файл .vtk
    if ( verbose_on )
        std::cout << "Write result to .vtk (.vtu) file...\n";

    std::string filename = output_file_path;

    // points array
    vtkNew<vtkPoints> points;

    for ( unsigned long long i = 0; i < nodes_count; i++ )
        points->InsertNextPoint( nodes_x( i ), nodes_y( i ), nodes_z( i ) );

    // cell array
    vtkNew<vtkCellArray> cellArray;

    for ( std::vector<Element>::iterator it = elements.begin(), end = elements.end(); it != end; it++ )
    {
        vtkNew<vtkTetra> tetra;
        tetra->GetPointIds()->SetId( 0, it->nodes_ids[0] );
        tetra->GetPointIds()->SetId( 1, it->nodes_ids[1] );
        tetra->GetPointIds()->SetId( 2, it->nodes_ids[2] );
        tetra->GetPointIds()->SetId( 3, it->nodes_ids[3] );

        cellArray->InsertNextCell( tetra );
    }

    // unstructured grid
    vtkNew<vtkUnstructuredGrid> unstructuredGrid;
    unstructuredGrid->SetPoints( points );
    unstructuredGrid->SetCells( VTK_TETRA, cellArray );
    unstructuredGrid->GetCellData()->SetScalars( von_mises_array );

    // write file
    vtkNew<vtkXMLUnstructuredGridWriter> writer;
    writer->SetFileName( filename.c_str() );
    writer->SetInputData( unstructuredGrid );
    writer->Write();

    //// Read and display file for verification that it was written correclty
    //vtkNew<vtkNamedColors> colors;

    //vtkNew<vtkXMLUnstructuredGridReader> reader;
    //reader->SetFileName(filename.c_str());
    //reader->Update();

    //vtkNew<vtkDataSetMapper> mapper;
    //mapper->SetInputConnection(reader->GetOutputPort());

    //vtkNew<vtkActor> actor;
    //actor->SetMapper(mapper);
    //actor->GetProperty()->SetColor(colors->GetColor3d("MistyRose").GetData());

    //vtkNew<vtkRenderer> renderer;
    //vtkNew<vtkRenderWindow> renderWindow;
    //renderWindow->AddRenderer(renderer);
    //renderWindow->SetWindowName("WriteVTU");

    //vtkNew<vtkRenderWindowInteractor> renderWindowInteractor;
    //renderWindowInteractor->SetRenderWindow(renderWindow);

    //renderer->AddActor(actor);
    //renderer->SetBackground(colors->GetColor3d("cobalt_green").GetData());

    //renderWindow->Render();
    //renderWindowInteractor->Start();

    // Print max von Mises
    std::cout << max_von_mises;

    return 0;
}
#else
#include <iostream>
#include <cmath>
#include <omp.h>

int main( int argc, char **argv )
{
    int num_threads = ::omp_get_max_threads();
    unsigned long long total_sum = 0;
    #pragma omp parallel num_threads(num_threads)
    {
        int thread_id = omp_get_thread_num();
        unsigned long long local_sum = 0;
        #pragma omp for

        for ( signed long long i = 0; i < 10000000000LL; i++ )
            local_sum += i * i + i - i * ::sqrt( i + i ) + i * ::sqrt( i + i ) * i * ::sqrt( i + i ) / 25;

        #pragma omp critical
        {
            total_sum += local_sum;
            //std::cout << "Thread " << thread_id << " computed sum = " << local_sum << std::endl;
        }
    }
    //std::cout << "Total sum = " << total_sum << std::endl;
    return 0;
}
#endif
