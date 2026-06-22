# C++ Template 延伸自主學習報告

GitHub Repository: https://github.com/poalaala/project2

## 1. 自主學習主題與目標

本次自主學習主題是 C++ Template 與 STL 的基礎應用。課堂中的 Chapter 16 Templates 介紹了 function template 與 class template 的概念，而 STL 正是 template 在實際程式設計中的重要應用。因此，本專題以「學生成績管理系統」為目標，練習如何把 template、struct、vector、sort、查詢與統計整合在一個完整的小型程式中。

我的學習目標有四點。第一，理解 template 可以讓函式支援不同資料型別，減少重複程式碼。第二，熟悉 STL 容器的基本使用方式，特別是 `vector`。第三，練習使用 STL algorithm，例如 `sort()`。第四，完成一個可以在 `g++ -std=c++17` 環境下編譯與執行的 C++ 程式。

## 2. Template 與 STL 的關係

Template 是 C++ 的泛型程式設計工具。一般函式通常只能處理固定型別，例如只處理 `int` 或只處理 `double`。使用 function template 後，可以讓同一份函式邏輯套用在不同但可比較的型別上。

STL 代表 Standard Template Library，也就是標準模板函式庫。STL 中的許多容器與演算法都是用 template 設計的。例如 `vector<int>` 可以存整數，`vector<string>` 可以存字串，`vector<Student>` 也可以存自訂的學生結構。這表示 STL 不是只支援內建型別，也能支援使用者自己定義的型別。

本專題中，我使用 `vector<Student>` 儲存學生資料，也使用 `sort()` 搭配 lambda function 依分數排序。這些都是 template 與 STL 的實際應用。

## 3. 常見 STL 容器用途整理

`vector` 是動態陣列，適合用在資料數量會增加但仍需要用順序存取的情況。本專題使用 `vector<Student>` 儲存所有學生資料，因為新增學生、列出所有學生、排序學生資料都很方便。

`stack` 是後進先出資料結構，適合處理括號配對、瀏覽器上一頁、遞迴模擬等問題。它的重點是最後加入的資料會最先被取出。

`queue` 是先進先出資料結構，常用在排隊問題，例如服務櫃台、印表機工作佇列、廣度優先搜尋等。它的重點是最早加入的資料會最先被處理。

`priority_queue` 會依照優先順序取出資料，常用於需要快速取得最大值或最小值的問題，例如工作排程或演算法中的 Dijkstra。

`set` 可以儲存不重複的資料，並通常維持排序狀態，適合判斷某個元素是否出現過。

`map` 可以用 key 對應 value，適合用來建立查詢表。例如用學號查學生資料、用單字查出現次數，都可以使用 `map`。

## 4. 第 2 週小專題設計說明

本專題名稱為「學生成績管理系統」。每位學生包含三個欄位：學號、姓名、成績。程式使用 `struct Student` 表示學生資料：

```cpp
struct Student {
    string id;
    string name;
    int score;
};
```

學生資料儲存在 `vector<Student>` 中。選擇 `vector` 的原因是本專題需要列出所有學生、排序學生、逐筆計算統計資料，這些操作都很適合用動態陣列完成。

程式提供選單介面，使用者可以透過輸入數字選擇功能：

```text
1. Add student
2. List all students
3. Sort by score
4. Search by id
5. Show statistics
0. Exit
```

這樣的設計讓使用者可以重複操作，不需要每次執行程式只能做一件事。

## 5. 主要程式架構與重要程式片段

新增學生功能會讀入學號、姓名與成績。為了避免資料混亂，程式會檢查學號是否重複，也會檢查成績是否在 0 到 100 之間。如果資料不合理，程式會提示錯誤並取消新增。

查詢功能透過 `findStudentIndex()` 尋找指定學號。雖然也可以用 `map` 讓查詢更快，但本專題資料量較小，使用 `vector` 搭配線性搜尋比較容易閱讀，也能清楚展示容器遍歷。

排序功能使用 `sort()`：

```cpp
sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
    if (a.score == b.score) {
        return a.id < b.id;
    }
    return a.score > b.score;
});
```

這段程式會讓成績高的學生排在前面。如果兩位學生成績相同，則依照學號排序，使輸出結果更穩定。

## 6. Template Function 固定挑戰題

依照作業要求，我在程式中定義了兩個 template function：

```cpp
template <class T>
T getMax(T a, T b) {
    return (a > b) ? a : b;
}

template <class T>
T getMin(T a, T b) {
    return (a < b) ? a : b;
}
```

這兩個函式可以比較相同型別的兩個值，並回傳最大值或最小值。在本專題中，我把它們用在成績統計功能：

```cpp
highest = getMax(highest, student.score);
lowest = getMin(lowest, student.score);
```

這表示最高分與最低分不是只用一般 `if` 判斷完成，而是實際呼叫 template function。這也符合固定挑戰題要求。

## 7. 執行畫面或輸出結果

以下是一段範例操作流程。使用者先新增兩位學生，再列出學生資料，最後顯示統計結果。

```text
Student Score Management System
1. Add student
2. List all students
3. Sort by score
4. Search by id
5. Show statistics
0. Exit
Choose: 1
Student ID: S001
Student name: Alice
Score (0-100): 95
Student added successfully.

Choose: 1
Student ID: S002
Student name: Bob
Score (0-100): 58
Student added successfully.

Choose: 2
ID            Name                 Score
----------------------------------------
S001          Alice                   95
S002          Bob                     58

Choose: 5
Average score: 76.50
Highest score: 95
Lowest score: 58
Passed: 1
Failed: 1
```

這個結果可以看出，程式能正確新增資料、列出資料、計算平均、最高分、最低分、及格人數與不及格人數。

## 8. GitHub Repo Link 與檔案結構說明

本專題的 GitHub repository 連結如下：

https://github.com/poalaala/project2

專案根目錄包含三個主要檔案：

```text
main.cpp
README.md
report.md
```

`main.cpp` 是主要程式碼。`README.md` 說明如何編譯與執行程式。`report.md` 是本自主學習報告，說明學習目標、STL 應用、template function 使用位置、執行結果與心得。

編譯指令如下：

```bash
g++ -std=c++17 main.cpp -o main
```

執行方式如下：

```bash
./main
```

在 Windows PowerShell 中也可以使用：

```powershell
g++ -std=c++17 main.cpp -o main.exe
.\main.exe
```

## 9. 遇到的問題與解決方式

第一個問題是如何選擇主要資料結構。`map` 可以用學號快速查詢學生，但排序與列出全部資料時仍需要轉換或遍歷。因為本專題更重視 STL 入門與排序練習，所以我選擇 `vector<Student>` 作為主要儲存方式。

第二個問題是輸入資料可能不合理。例如使用者輸入重複學號、空白姓名，或輸入超出範圍的成績。為了解決這個問題，程式加入了基本檢查，避免錯誤資料進入學生清單。

第三個問題是整數輸入可能失敗。如果使用者在選單或成績欄位輸入文字，`cin` 會進入錯誤狀態。程式使用 `clearInput()` 清除錯誤狀態與多餘輸入，讓選單能繼續正常運作。

第四個問題是如何把 template function 自然整合進小專題。如果只是定義 `getMax` 和 `getMin` 但沒有使用，並不符合題目要求。因此我把它們放在統計功能中，用來計算最高分與最低分。

## 10. 學習心得與未來可延伸方向

完成這個專題後，我更理解 template 與 STL 的關係。以前可能只覺得 `vector<int>` 是一種陣列工具，但現在知道它其實是 class template 的實例化結果。只要指定不同型別，就能得到不同用途的容器。

我也學到 `sort()` 的彈性。透過 lambda function，可以自行決定排序規則，而不是只能使用預設由小到大的排序。這對處理自訂資料型別很重要，因為 `Student` 不是單純數字，程式必須明確告訴 `sort()` 要根據哪個欄位排序。

這次專題也讓我練習把功能拆成多個函式，例如新增、列表、排序、查詢與統計。這樣比把所有程式都寫在 `main()` 中更容易閱讀，也比較容易修改。

未來如果要延伸這個系統，可以加入檔案讀寫功能，讓學生資料可以儲存成文字檔或 CSV。也可以改用 `map<string, Student>` 提升學號查詢效率。若要做成更完整的系統，還可以增加刪除學生、修改成績、依姓名搜尋、輸出排名等功能。

整體來說，本次自主學習讓我從 template 的基本語法，延伸到 STL 容器與演算法的實際應用，也為之後學習資料結構打下基礎。
