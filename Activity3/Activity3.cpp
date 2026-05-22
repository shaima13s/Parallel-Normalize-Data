#include <mpi.h>
#include <iostream>
#include <iomanip>
using namespace std;

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size != 4) {
        if (rank == 0)
            cout << "Run with 4 processes!" << endl;

        MPI_Finalize();
        return 0;
    }

    int data[16];

    if (rank == 0) {
        cout << "Original Data: ";
        for (int i = 0; i < 16; i++) {
            data[i] = i + 1;  
            cout << data[i] << " ";
        }
        cout << endl;
    }

    int local_data[4];
    MPI_Scatter(data, 4, MPI_INT, local_data, 4, MPI_INT, 0, MPI_COMM_WORLD);

    int local_min = local_data[0];
    int local_max = local_data[0];

    for (int i = 1; i < 4; i++) {
        if (local_data[i] < local_min)
            local_min = local_data[i];

        if (local_data[i] > local_max)
            local_max = local_data[i];
    }

    int global_min, global_max;

    MPI_Allreduce(&local_min, &global_min, 1, MPI_INT, MPI_MIN, MPI_COMM_WORLD);
    MPI_Allreduce(&local_max, &global_max, 1, MPI_INT, MPI_MAX, MPI_COMM_WORLD);

    double local_normalized[4];

    for (int i = 0; i < 4; i++) {
        local_normalized[i] =
            (double)(local_data[i] - global_min) / (global_max - global_min);
    }

    cout << fixed << setprecision(2);
    cout << "Process " << rank << " normalized values: ";

    for (int i = 0; i < 4; i++) {
        cout << local_normalized[i] << " ";
    }

    cout << endl;

    MPI_Finalize();
    return 0;
}