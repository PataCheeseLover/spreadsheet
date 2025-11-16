#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <cmath>
#include <limits>
#include <string>
#include <sys/stat.h>

using namespace std;

class Spreadsheet{
    int width, height;
    public:
        Spreadsheet(int w, int h) : width(w), height(h) {}

        vector<vector<int>> create_table() {
            return vector<vector<int>>(height, vector<int>(width, 0));
        }

        void insert(vector<vector<int>>& table, int x, int y, int value);

        void get_table(vector<vector<int>>& table);

        vector<vector<int>> increment(vector<vector<int>>& grid, int cols, int rows);

        vector<vector<int>> decrease(vector<vector<int>>& grid, int cols, int rows);

        void save(string name, char* path, vector<vector<int>> grid);

        vector<vector<int>> load(char* path);

};

void Spreadsheet::insert(vector<vector<int>>& table, int x, int y, int value){
    table[y][x] = value;
}

void Spreadsheet::get_table(vector<vector<int>>& grid){

    if (grid.size() == 0) return;
    int cols = grid[0].size();
    vector<int> col_width(cols, 0);

    for (auto& row: grid) {
        for(int j = 0; j < cols; j++){
            int len = (row[j] == 0) ? 1 : int(log10(abs(row[j]))) + 1;
            if (row[j] < 0) len++;
            if (len > col_width[j]) col_width[j] = len;
        }
    }
    for (auto& row : grid) {
        for(int j = 0; j < cols; j++){
            cout << right << setw(col_width[j]) << row[j] << " | ";
        }
    cout << '\n';
    }
}

vector<vector<int>> Spreadsheet::increment(vector<vector<int>>& grid, int cols, int rows){

    if(cols <= 0 || rows <= 0){
        return grid;
    }

    int new_rows = grid.size() + rows;
    int new_cols = grid[0].size() + cols;

    grid.resize(new_rows);

    for(auto& row : grid){
        row.resize(new_cols);
    }

    return grid;
}

vector<vector<int>> Spreadsheet::decrease(vector<vector<int>>& grid, int cols, int rows){
    if(cols >= grid[0].size() || rows >= grid.size()){
        return grid;
    }
    int new_rows = grid.size() - rows;
    int new_cols = grid[0].size() - cols;

    grid.resize(new_rows);

    for(auto& row : grid){
        row.resize(new_cols);
    }

    return grid;

}

void Spreadsheet::save(string name, char *path, vector<vector<int>> grid){

    struct stat sb;

    if (stat(path, &sb) == 0 && S_ISDIR(sb.st_mode)){
        string fullpath = string(path) + "/" + name + ".txt";
        ofstream File(fullpath, ios::out | ios::trunc);


        string text, head;
        int cells, rows = 0;

        for(auto& row : grid){
            rows++;
            for(auto& cell : row){
                text += to_string(cell)+',';
                cells++;
            }
            text+='\n';}
        head = to_string(cells/rows)+','+to_string(rows) + "/\n";

        File <<  head+text;
    }
     else cout << "The Path is invalid!\n";
    
}

vector<vector<int>> Spreadsheet::load(char* path){
    vector<vector<int>> out;
    string line;
    ifstream File(path);
    if(!File) return out;

    if(!getline(File, line)) return out;

    while(getline(File, line)){
        vector<int> row;
        string num;

        for(char c : line){
            if(isdigit(c) || c=='-'){
                num.push_back(c);
            } else {
                if(!num.empty()){
                    row.push_back(stoi(num));
                    num.clear();
                }
            }
        }
        if(!num.empty()) row.push_back(stoi(num));

        out.push_back(row);
    }

    return out;
}

int main(int argc, char *argv[]){

    Spreadsheet sheet(atoi(argv[1]), atoi(argv[2]));
    auto grid = sheet.create_table();
    sheet.get_table(grid);

    int t = 1;
    while (t == 1){
        char c;
        char path[1024];
        string name;
        int i, x , y, col, row;
        cout << "---------------------\nI for input\nP to print the table\n+ to add cols/rows\n- to remove cols/rows\nS to save\nL to load\nQ to quit\n---------------------\n";
        cin >> c;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch(c){
            case 'Q':
                t = 0;
                break;
            case 'I':
                cout << "Insert number: ";
                cin >> i;
                cout << "Insert column: ";
                cin >> x;
                cout << "Insert row: ";
                cin >> y;
                
                if(y-1 >= 0 && y - 1 < grid.size() && x-1 >= 0 && x - 1 < grid[0].size()){
                    sheet.insert(grid, x-1, y-1, i);
                }
                else{
                    cout << "Invalid row or column\n";
                }

                break;

            case 'P':
                sheet.get_table(grid);
                break;
            
            case '+':
                cout << "Insert columns number: ";
                cin >> col;
                cout << "Insert rows number: ";
                cin >> row;
                sheet.increment(grid, col, row);
                break;

            case '-':
                cout << "Insert number of columns to delete: ";
                cin >> col;
                cout << "Insert number of rows to delete: ";
                cin >> row;
                sheet.decrease(grid, col, row);
                break;
            
            case 'S':
                cout << "Insert path: ";
                cin >> path;
                cout << "Insert file name: ";
                cin >> name;
                sheet.save(name, path, grid);
                break;
            case 'L':
                cout << "Insert path: ";
                cin >> path;
                grid = sheet.load(path);
                break;

            default:
            cout << "Input not possible";

            }
        }

    return 0;
}