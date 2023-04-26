#pragma once

#include <limits>
#include <iostream>
#include <fstream>
#include <vector>
#include <locale>
#include <cmath>
#include <omp.h>

// Boost
#include <boost/program_options.hpp>
#include <boost/program_options/errors.hpp>
#include <boost/filesystem.hpp>

// Eigen
#include <Eigen/Dense>
#include <Eigen/Sparse>

// VTK
#include <vtk-9.2/vtkSmartPointer.h>
#include <vtk-9.2/vtkNew.h>

#include <vtk-9.2/vtkPoints.h>
#include <vtk-9.2/vtkTetra.h>

#include <vtk-9.2/vtkCellArray.h>
#include <vtk-9.2/vtkCellData.h>

//#include <vtk-9.2/vtkFloatArray.h>
#include <vtk-9.2/vtkDoubleArray.h>

#include <vtk-9.2/vtkUnstructuredGrid.h>

//#include <vtk-9.2/vtkUnstructuredGridWriter.h>

#include <vtk-9.2/vtkXMLUnstructuredGridWriter.h>

//#include <vtk-9.2/vtkNamedColors.h>
//#include <vtk-9.2/vtkXMLUnstructuredGridReader.h>
//#include <vtk-9.2/vtkDataSetMapper.h>
//#include <vtk-9.2/vtkActor.h>
//#include <vtk-9.2/vtkRenderer.h>
//#include <vtk-9.2/vtkRenderWindow.h>
//#include <vtk-9.2/vtkRenderWindowInteractor.h>
//#include <vtk-9.2/vtkProperty.h>
