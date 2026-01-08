#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>
#include <QTimer>
#include <QTextEdit>
#include <QTableWidget>
#include <QTextCursor>
#include <QTextCharFormat>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

// KMP算法执行状态
enum class KMPState {
    Idle,           // 空闲
    BuildingNext,   // 构建NEXT数组
    Searching       // 搜索中
};

// 代码行信息
struct CodeLine {
    int lineNumber;
    QString code;
    QString description;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onBuildNextButtonClicked();
    void onStartButtonClicked();
    void onNextStepButtonClicked();
    void onResetButtonClicked();
    void onNextStepTimer();

private:
    Ui::MainWindow *ui;
    
    // KMP算法相关
    QString text;           // 文本串
    QString pattern;        // 模式串
    QVector<int> nextArray; // NEXT数组
    int textIndex;          // 文本串当前索引
    int patternIndex;       // 模式串当前索引
    KMPState currentState;  // 当前状态
    int kmpSearchStepState; // KMP搜索的当前步骤（用于状态机）
    
    // NEXT数组构建相关
    int nextBuildI;         // 构建NEXT数组时的i
    int nextBuildJ;         // 构建NEXT数组时的j
    bool nextBuildComplete; // NEXT数组是否构建完成
    int nextBuildStep;      // 构建NEXT数组的当前步骤（用于状态机）
    
    // 代码追踪相关
    QVector<CodeLine> kmpCodeLines;      // KMP搜索代码
    QVector<CodeLine> nextCodeLines;    // NEXT数组构建代码
    int currentCodeLine;                 // 当前执行的代码行
    QTextCharFormat normalFormat;        // 普通代码格式
    QTextCharFormat highlightFormat;     // 高亮代码格式
    
    // 初始化函数
    void initializeCodeDisplay();
    void initializeFormats();
    
    // KMP算法函数
    void buildNextArray();               // 构建NEXT数组
    void buildNextArrayStep();           // 构建NEXT数组的每一步
    void kmpSearch();                    // KMP搜索
    void kmpSearchStep();                // KMP搜索的每一步
    
    // 可视化函数
    void updateTextDisplay();            // 更新文本串显示
    void updatePatternDisplay();         // 更新模式串显示
    void updateNextArrayTable();         // 更新NEXT数组表格
    void highlightCodeLine(int line);    // 高亮代码行
    void updateStatus(const QString& status); // 更新状态
    
    // 辅助函数
    QString generateTextDisplay();       // 生成文本串显示HTML
    QString generatePatternDisplay();    // 生成模式串显示HTML
    void resetVisualization();           // 重置可视化
};

#endif // MAINWINDOW_H
