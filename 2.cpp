#include <iostream>
using namespace std;
struct Matrix {
    int** data_ = nullptr;
    size_t n_ = 0u;
    size_t m_ = 0u;
};
//создание матрицы
void Construct(Matrix& out, size_t n, size_t m){
    out.n_ = n;
    out.m_ = m;
    out.data_ = new int *[m];
    for (int i=0; i<m; i++){
        out.data_[i] = new int [n];
        for (int j=0; j<n; j++){
            out.data_[i][j] = 0;
        }
    }
}
//освобождение выделенной памяти
void Destruct(Matrix& in){
    if (in.data_ == nullptr) return;
    for (int i=0; i<in.m_; i++)
        delete[] in.data_[i];
    delete[] in.data_;
    in.data_ = nullptr;
    in.n_ = 0;
    in.m_ = 0;
}
//копирование матрицы
Matrix Copy(const Matrix& matrix){
    Matrix result;
    Construct(result, matrix.n_, matrix.m_);
    for (size_t i=0; i<matrix.m_; i++)
        for (size_t j=0; j<matrix.n_; j++)
            result.data_[i][j] = matrix.data_[i][j];
    return result;
}
//сложение
Matrix Add(const Matrix& a, const Matrix& b){
    if (a.m_ != b.m_ || a.n_ != b.n_)
        return Matrix();
    Matrix r;
    Construct(r, a.n_, a.m_);
    for (size_t i=0; i<a.m_; i++)
        for (size_t j=0; j<a.n_; j++)
            r.data_[i][j] = a.data_[i][j] + b.data_[i][j];
    return r;
}
//разность
Matrix Sub(const Matrix& a, const Matrix& b){
    if (a.m_ != b.m_ || a.n_ != b.n_)
        return Matrix();
    Matrix r;
    Construct(r, a.n_, a.m_);
    for (size_t i=0; i<a.m_; i++)
        for (size_t j=0; j<a.n_; j++)
            r.data_[i][j] = a.data_[i][j] - b.data_[i][j];
    return r;
}
//умножение
Matrix Mult(const Matrix& a, const Matrix& b){
    if (a.n_ != b.m_)
        return Matrix();
    Matrix r;
    Construct(r, b.n_, a.m_);
    for (size_t i=0; i<a.m_; i++)
        for (size_t j=0; j<b.n_; j++)
        {
            r.data_[i][j] = 0;
            for (size_t k=0; k<a.n_; k++)
                r.data_[i][j] += a.data_[i][k] * b.data_[k][j];
        }
    return r;
}
//транспонирование
void Transposition(Matrix& matrix){
    Matrix t;
    Construct(t, matrix.m_, matrix.n_);
    for (size_t i=0; i<matrix.m_; i++)
        for (size_t j=0; j<matrix.n_; j++)
            t.data_[j][i] = matrix.data_[i][j];
    Destruct(matrix);
    matrix = t;
}
//сравнение
bool operator==(const Matrix& a, const Matrix& b){
    if (a.n_ != b.n_ || a.m_ != b.m_)
        return false;
    for (size_t i=0; i<a.m_; i++)
        for (size_t j=0; j<a.n_; j++)
            if (a.data_[i][j] != b.data_[i][j])
                return false;
    return true;
}
int main(){
    Matrix A;
    Construct(A, 3, 2);
    for (size_t i=0; i<A.m_; i++)
    {
        for (size_t j=0; j<A.n_; j++)
            cout<<A.data_[i][j]<<" ";
        cout<<"\n";
    }
    A.data_[0][0] = 1; A.data_[0][1] = 2; A.data_[0][2] = 3;
    A.data_[1][0] = 4; A.data_[1][1] = 5; A.data_[1][2] = 6;
    Matrix B = Copy(A);
    Matrix C = Add(A, B);
    cout<<"\nA + B =\n";
    for (size_t i=0; i<C.m_; i++)
    {
        for (size_t j=0; j<C.n_; j++)
            cout<<C.data_[i][j]<<" ";
        cout<<"\n";
    }
    cout<<"\nTranspose A:\n";
    Transposition(A);
    for (size_t i=0; i<A.m_; i++)
    {
        for (size_t j=0; j<A.n_; j++)
            cout<<A.data_[i][j]<<" ";
        cout<<"\n";
    }
    Destruct(A);
    Destruct(B);
    Destruct(C);
    return 0;
}
