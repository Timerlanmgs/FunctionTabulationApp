#pragma once
#include <math.h>
#include <float.h>

namespace FunctionTabulationApp {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class Form1 : public System::Windows::Forms::Form
    {
    public:
        Form1(void)
        {
            InitializeComponent();
        }

    protected:
        ~Form1()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        System::Windows::Forms::TextBox^ textBoxK;
        System::Windows::Forms::Button^ buttonCalculate;
        System::Windows::Forms::Button^ buttonClear;
        System::Windows::Forms::Label^ labelResult;
        System::Windows::Forms::Label^ labelTitle;
        System::Windows::Forms::Label^ labelTask;
        System::Windows::Forms::Label^ labelAuthor;
        System::Windows::Forms::Label^ labelInput;
        System::Windows::Forms::RichTextBox^ richTextBoxResults;
        System::ComponentModel::Container^ components;

        // Функція для обчислення y = sqrt(|x² - 1|) / 3^(x² - 1)
        double CalculateFunction(double x)
        {
            // Обчислюємо x² - 1
            double x2_minus_1 = x * x - 1.0;

            // Обчислюємо чисельник: sqrt(|x² - 1|)
            double numerator = sqrt(fabs(x2_minus_1));

            // Обчислюємо знаменник: 3^(x² - 1)
            double denominator = pow(3.0, x2_minus_1);

            // Обчислюємо результат
            return numerator / denominator;
        }

        void CalculateFunctionValues()
        {
            // Отримуємо значення k з текстового поля
            int k;
            if (!Int32::TryParse(textBoxK->Text, k) || k <= 0)
            {
                labelResult->Text = "Помилка! Введіть коректне натуральне число k > 0";
                labelResult->ForeColor = Color::Red;
                return;
            }

            // Межі відрізка
            double a = -2.0;
            double b = 4.0;

            // Крок
            double h = (b - a) / k;

            // Очищаємо поле результатів
            richTextBoxResults->Clear();

            // Додаємо заголовок таблиці (без спеціальних символів)
            richTextBoxResults->AppendText("Табулювання функції: y = sqrt(|x^2 - 1|) / 3^(x^2 - 1)\n");
            richTextBoxResults->AppendText("Відрізок: [-2; 4]\n");
            richTextBoxResults->AppendText("==================================================\n");
            richTextBoxResults->AppendText(String::Format("Кількість інтервалів: {0}\n", k));
            richTextBoxResults->AppendText(String::Format("Кількість точок: {0}\n", k + 1));
            richTextBoxResults->AppendText(String::Format("Крок h = {0:F4}\n\n", h));
            richTextBoxResults->AppendText("   i        x           y\n");
            richTextBoxResults->AppendText("--------------------------------\n");

            // Цикл для обчислення значень функції
            double sumY = 0.0;
            double minY = DBL_MAX;
            double maxY = -DBL_MAX;
            int validPoints = 0;

            for (int i = 0; i <= k; i++)
            {
                // Обчислюємо x_i
                double x = a + i * h;

                // Обчислюємо y_i
                double y = CalculateFunction(x);

                // Перевіряємо на особливі випадки
                bool isValid = true;
                String^ comment = "";

                // Перевірка на визначеність функції
                if (_isnan(y) || !_finite(y))
                {
                    isValid = false;
                    comment = " (не визначено)";
                }

                // Оновлюємо статистику для коректних значень
                if (isValid)
                {
                    sumY += y;
                    if (y < minY) minY = y;
                    if (y > maxY) maxY = y;
                    validPoints++;
                }

                // Додаємо результат до таблиці
                if (isValid)
                {
                    richTextBoxResults->AppendText(String::Format("  {0,3}    {1,7:F3}    {2,10:F6}\n", i, x, y));
                }
                else
                {
                    richTextBoxResults->AppendText(String::Format("  {0,3}    {1,7:F3}    {2,10} {3}\n", i, x, "---", comment));
                }
            }

            // Додаємо статистику
            richTextBoxResults->AppendText("\nСТАТИСТИКА:\n");
            richTextBoxResults->AppendText(String::Format("Кількість коректних точок: {0} з {1}\n", validPoints, k + 1));

            if (validPoints > 0)
            {
                richTextBoxResults->AppendText(String::Format("Мінімальне значення y: {0:F6}\n", minY));
                richTextBoxResults->AppendText(String::Format("Максимальне значення y: {0:F6}\n", maxY));
                richTextBoxResults->AppendText(String::Format("Середнє значення y: {0:F6}\n", sumY / validPoints));
            }
            else
            {
                richTextBoxResults->AppendText("Немає коректних значень для статистики\n");
            }

            // Додаємо інформацію про особливі точки
            richTextBoxResults->AppendText("\nОСОБЛИВІ ТОЧКИ:\n");
            richTextBoxResults->AppendText("x = -1: |(-1)^2 - 1| = 0, y = 0\n");
            richTextBoxResults->AppendText("x = 1: |1^2 - 1| = 0, y = 0\n");
            richTextBoxResults->AppendText("Функція визначена на всій дійсній осі\n");

            labelResult->Text = String::Format("Табулювання завершено! Оброблено {0} точок.", k + 1);
            labelResult->ForeColor = Color::Green;
        }

        void ClearInputs()
        {
            textBoxK->Text = "20";
            richTextBoxResults->Clear();
            labelResult->Text = "Введіть k (кількість інтервалів) та натисніть 'Табулювати'";
            labelResult->ForeColor = Color::Black;
        }

        void InitializeComponent(void)
        {
            this->textBoxK = (gcnew System::Windows::Forms::TextBox());
            this->buttonCalculate = (gcnew System::Windows::Forms::Button());
            this->buttonClear = (gcnew System::Windows::Forms::Button());
            this->labelResult = (gcnew System::Windows::Forms::Label());
            this->labelTitle = (gcnew System::Windows::Forms::Label());
            this->labelTask = (gcnew System::Windows::Forms::Label());
            this->labelAuthor = (gcnew System::Windows::Forms::Label());
            this->labelInput = (gcnew System::Windows::Forms::Label());
            this->richTextBoxResults = (gcnew System::Windows::Forms::RichTextBox());
            this->SuspendLayout();
            // 
            // textBoxK
            // 
            this->textBoxK->Location = System::Drawing::Point(185, 114);
            this->textBoxK->Name = L"textBoxK";
            this->textBoxK->Size = System::Drawing::Size(69, 20);
            this->textBoxK->TabIndex = 0;
            this->textBoxK->Text = L"20";
            // 
            // buttonCalculate
            // 
            this->buttonCalculate->Location = System::Drawing::Point(260, 114);
            this->buttonCalculate->Name = L"buttonCalculate";
            this->buttonCalculate->Size = System::Drawing::Size(86, 22);
            this->buttonCalculate->TabIndex = 1;
            this->buttonCalculate->Text = L"Табулювати";
            this->buttonCalculate->UseVisualStyleBackColor = true;
            this->buttonCalculate->Click += gcnew System::EventHandler(this, &Form1::buttonCalculate_Click);
            // 
            // buttonClear
            // 
            this->buttonClear->Location = System::Drawing::Point(352, 114);
            this->buttonClear->Name = L"buttonClear";
            this->buttonClear->Size = System::Drawing::Size(86, 22);
            this->buttonClear->TabIndex = 2;
            this->buttonClear->Text = L"Очистити";
            this->buttonClear->UseVisualStyleBackColor = true;
            this->buttonClear->Click += gcnew System::EventHandler(this, &Form1::buttonClear_Click);
            // 
            // labelResult
            // 
            this->labelResult->AutoSize = true;
            this->labelResult->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold));
            this->labelResult->Location = System::Drawing::Point(26, 139);
            this->labelResult->Name = L"labelResult";
            this->labelResult->Size = System::Drawing::Size(405, 15);
            this->labelResult->TabIndex = 3;
            this->labelResult->Text = L"Введіть k (кількість інтервалів) та натисніть \'Табулювати\'";
            // 
            // labelTitle
            // 
            this->labelTitle->AutoSize = true;
            this->labelTitle->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14, System::Drawing::FontStyle::Bold));
            this->labelTitle->Location = System::Drawing::Point(95, 9);
            this->labelTitle->Name = L"labelTitle";
            this->labelTitle->Size = System::Drawing::Size(215, 24);
            this->labelTitle->TabIndex = 4;
            this->labelTitle->Text = L"Табулювання функції";
            // 
            // labelTask
            // 
            this->labelTask->AutoSize = true;
            this->labelTask->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
            this->labelTask->Location = System::Drawing::Point(38, 33);
            this->labelTask->Name = L"labelTask";
            this->labelTask->Size = System::Drawing::Size(344, 51);
            this->labelTask->TabIndex = 5;
            this->labelTask->Text = L"Функція: y = sqrt(|x^2 - 1|) / 3^(x^2 - 1)\nВідрізок: [-2; 4], x_i = -2 + i*h, де "
                L"h = (4 - (-2))/k = 6/k\nk - кількість інтервалів, кількість точок = k + 1";
            // 
            // labelAuthor
            // 
            this->labelAuthor->AutoSize = true;
            this->labelAuthor->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Italic));
            this->labelAuthor->Location = System::Drawing::Point(26, 433);
            this->labelAuthor->Name = L"labelAuthor";
            this->labelAuthor->Size = System::Drawing::Size(203, 15);
            this->labelAuthor->TabIndex = 6;
            this->labelAuthor->Text = L"Автор: [Граждан Тімур 2М]";
            // 
            // labelInput
            // 
            this->labelInput->AutoSize = true;
            this->labelInput->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
            this->labelInput->Location = System::Drawing::Point(26, 114);
            this->labelInput->Name = L"labelInput";
            this->labelInput->Size = System::Drawing::Size(153, 17);
            this->labelInput->TabIndex = 7;
            this->labelInput->Text = L"Введіть k (інтервалів):";
            // 
            // richTextBoxResults
            // 
            this->richTextBoxResults->Font = (gcnew System::Drawing::Font(L"Consolas", 9));
            this->richTextBoxResults->Location = System::Drawing::Point(26, 156);
            this->richTextBoxResults->Name = L"richTextBoxResults";
            this->richTextBoxResults->Size = System::Drawing::Size(412, 269);
            this->richTextBoxResults->TabIndex = 8;
            this->richTextBoxResults->Text = L"";
            // 
            // Form1
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(461, 459);
            this->Controls->Add(this->richTextBoxResults);
            this->Controls->Add(this->labelInput);
            this->Controls->Add(this->labelAuthor);
            this->Controls->Add(this->labelTask);
            this->Controls->Add(this->labelTitle);
            this->Controls->Add(this->labelResult);
            this->Controls->Add(this->buttonClear);
            this->Controls->Add(this->buttonCalculate);
            this->Controls->Add(this->textBoxK);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->Name = L"Form1";
            this->Text = L"Табулювання функції";
            this->ResumeLayout(false);
            this->PerformLayout();

        }

    private:
        System::Void buttonCalculate_Click(System::Object^ sender, System::EventArgs^ e) {
            CalculateFunctionValues();
        }

        System::Void buttonClear_Click(System::Object^ sender, System::EventArgs^ e) {
            ClearInputs();
        }
    };
}