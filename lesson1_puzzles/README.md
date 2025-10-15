# CSLearn Lesson 1: Puzzles - Comprehensive Investigation to C/C++

## Question Requirements:
Please write a puzzle game. The specific requirements are as follows:
In the directory where the program is running, there is a file called puzzles.txt. This file contains n newline-delimited words. You must first read this file and store each word.
In terms of logic, you must first randomly select a word, then randomly select two letters from this word (in puzzles.txt, ensure that each word is at least two characters long), replace them with underscores, and output them to the console. The player will enter the full form of the word. If the word is misspelled, the console will output "wrong" in red and the correct word will be output on the next line. If the word is correct, the console will output "right" in green.

## Advanced Requirements
This question only requires you to run the puzzle once. Advanced requirements require you to repeat the puzzle logic continuously; each time the player guesses a word correctly, you will receive a point. If the score reaches ten, output `You win!`, then output the player's total number of guesses on the next line and exit. If the player still hasn't reached ten after thirty guesses, output `You loss.`, then output the player's score on the next line and exit.
You need to modify your program so that if the first argument is `advanced`, it uses advanced logic; otherwise, it uses basic logic.

# CSLearn 课程一： 猜谜游戏 - 对于C/C++语言的综合考察

## 题目要求：
请编写一个猜谜小游戏，该游戏的具体要求如下：  
在程序运行的目录中存在一个puzzles.txt文件，这个文件内存在n条以换行分割的单词，你需要首先读取这个文件，然后存储每个单词。
在逻辑设计上，你需要首先随机选取一个单词，然后随机地选择这个单词中的两个字母（puzzles.txt中保证每个单词的长度大于两位），换成下划线并输出到控制台。玩家会输入这个单词的完整形式，如果单词拼写错误，则在控制台中以红色字体输出`wrong`并在下一行输出正确的单词。若正确，则以绿色输出`right`。


## 进阶要求
题目只要求这个程序运行一次单词猜谜，而进阶要求需要你连续地重复猜谜逻辑；每当玩家猜出来一个单词，就加一分。当分数等于十分时，输出`You win!`，在下一行输出玩家总共猜谜次数并退出；如果累计三十次猜谜仍然没有达到十分，那么输出`You loss.`，在下一行输出玩家分数并退出。  
你需要改造你的程序，如果第一个参数是advanced，那么就使用进阶逻辑；否则使用普通逻辑。