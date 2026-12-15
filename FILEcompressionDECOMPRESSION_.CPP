
#include <iostream>
#include <fstream>
using namespace std;

class FileCompressor
{
private:
    char inputFile[100];
    char outputFile[100];

public:

    // Constructor
    FileCompressor()
    {
        inputFile[0] = '\0';
        outputFile[0] = '\0';
    }

    // Destructor
    ~FileCompressor()
    {
        cout << "\nProgram finished!\n";
    }

    // Get file names
    void getFileNames()
    {
        cout << "Enter input file name: ";
        cin >> inputFile;

        cout << "Enter output file name: ";
        cin >> outputFile;
    }

    // Compression
    void compressFile()
    {
        ifstream in(inputFile);
        ofstream out(outputFile);
        if (!in || !out)
        {
            cout << "File opening error!\n";
            return;
        }
        char current, next;
        int count;
        while (in.get(current))
        {
            count = 1;
            while (in.get(next))
            {
                if (next == current && count < 2147483647)
                {
                    count++;
                }
                else
                {
                    in.putback(next);
                    break;
                }
            }
            out << static_cast<int>(
                static_cast<unsigned char>(current))
                << " " << count << endl;
        }
        in.close();
        out.close();
        cout << "Compression successful!\n";
    }

    // Decompression
    void decompressFile()
    {
        ifstream in(inputFile);
        ofstream out(outputFile);

        if (!in || !out)
        {
            cout << "File opening error!\n";
            return;
        }

        int code, count;


        while (in >> code >> count)
        {
            if (code < 0 || code > 255 || count <= 0)
            {
                cout << "Invalid compressed file!\n";
                in.close();
                out.close();
                return;
            }

            for (int i = 0; i < count; i++)
            {
                out.put(static_cast<char>(code));
            }
        }

        in.close();
        out.close();
        cout << "Decompression successful!\n";
    }
};

// Friend function
void displayTitle();
class Project
{
    friend void displayTitle();
};
void displayTitle()
{
    cout << "\n================================\n";
    cout << " SMART FILE COMPRESSION SYSTEM\n";
    cout << "================================\n";
}
int main()
{
    FileCompressor obj;
    int choice;
    displayTitle();
    do
    {
        cout << "\n1. Compress File";
        cout << "\n2. Decompress File";
        cout << "\n3. Exit";
        cout << "\nEnter your choice: ";

        cin >> choice;

        switch (choice)
        {
            case 1:
                obj.getFileNames();
                obj.compressFile();
                break;
            case 2:
                obj.getFileNames();
                obj.decompressFile();
                break;
            case 3:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 3);

    return 0;
}