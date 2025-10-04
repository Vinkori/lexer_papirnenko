#define DEBUG
using System;

namespace TestLexer
{
    class Program
    {
        static void Main(string[] args)
        {
            int a = 10;
            double b = 1.02а;
            int hex = 0xFF;
            string s = "Hello\nWorld";
            char c = 'x';
            bool flag = true;
            // Це коментар однорядковий
            /* А це
               коментар
               багаторядковий */
            if (a > 0 && flag)
            {
                Console.WriteLine(s + "!");
            }
        }
    }
}