#include "FormTemplates.hpp"

namespace FormTemplates
{

// ВНИМАНИЕ:
// Здесь для краткости стоят заглушки. Тебе нужно просто заменить содержимое
// R"( ... )" на твой реальный исходник, полностью, с плейсхолдерами Name1/Name2/Name3.

const char Name1Form_ui_hpp[] = R"(///@{ Name1Form_ui.hpp
#pragma once
#include "CommonPtrs.hpp"
#include "GeneralObjects.hpp"
#include "GeneralStyles.hpp"
#include "UIButtonStyle.hpp"
#include "UIButtons.hpp"
#include "UIFont.hpp"
#include "UIForm.hpp"

class Name1Form_Elements
{
	  public:
        using This = Name1Form_Elements;
		using ClickHandler = UIButton::ClickHandler;
		/// \brief Конструктор заполняет элементы формы.
        Name1Form_Elements() //
		    : form("Name2", 0, 0, 480, 320),
		      // ----- НИЖНИЙ РЯД КНОПОК (4 шт.) -----
		      btn{
		              UIButton("Name3Btn1", 2, 270, 112, 45, ClickHandler::template method<This, &This::buttonF1_Click>(this)),   //
		              UIButton("Name3Btn2", 121, 270, 112, 45, ClickHandler::template method<This, &This::buttonF2_Click>(this)), //
		              UIButton("Name3Btn3", 242, 270, 112, 45, ClickHandler::template method<This, &This::buttonF3_Click>(this)), //
		              UIButton("Name3Btn4", 363, 270, 112, 45, ClickHandler::template method<This, &This::buttonF4_Click>(this)), //
		      },
		      textBoxes{
		              _UITextStaticBox(15, 20, 230, 25, Fabricat_20pt, texts[0], Colors565::Gray), //
              }
		{
				// --- Стиль формы ---
				form.SetFormStyle(&formStyle);
				// --- Нижние кнопки: общие + специфичные стили, и добавление на форму ---

				IconOnButtonStyle* tmp[]{&, &, &, &};

				for (uint8_t i = 0; i < 4; i++)
				{
						btn[i].AddStyle(&bgStyle);
						btn[i].AddStyle(&borderStyle);
						btn[i].AddStyle(tmp[i]);
						form.AddElement(&btn[i]); ///< добавляем кнопки на форму
				}

                for (auto& tb : textBoxes)
                        form.AddElement(&tb); ///< добавляем текст на форму
		}

		/// \brief Вернуть форму с добавленными элементами.
		UIForm* GetForm()
		{
				return &form;
		}

	  private:
		UIForm form;
		UIButton btn[4];
		_UITextStaticBox textBoxes[1];
		inline static const char* texts[1]{
		        "\xCF\xF3\xF1\xF2\xEE", // Пусто
		};

		void buttonF1_Click() {}
		void buttonF2_Click() {}
		void buttonF3_Click() {}
		void buttonF4_Click() {}
};
///@}

)";

const char Name1FormMenu_cpp[] = R"(///@{ Name1FormMenu.cpp
#include "MainMenu.hpp"
#include "Name1FormMenu.hpp"

void Name1Form_Menu::OnButtonEvent(uint8_t buttonIndex, Button::Advanced::Event eventType)
{
		// Получаем активную форму
		UIForm* activeForm = uiManager.GetActiveForm();

		switch (buttonIndex)
		{
		case 0: // Button 1
		{
				UIButton* btn = static_cast<UIButton*>(activeForm->FindElementByName("Name3Btn1"));
				if (eventType == Button::Advanced::Event::PRESS)
				{
						if (btn)
						{
								// btn->PressRelease();
								// menuManager.SetActiveMenu(&_mainMenu);
						}
				}
				else if (eventType == Button::Advanced::Event::ACTIVE_HOLD)
				{
				}
		}
		break;

		case 1: // Button 2
		{
				UIButton* btn = static_cast<UIButton*>(activeForm->FindElementByName("Name3Btn2"));
				if (eventType == Button::Advanced::Event::PRESS)
				{
						if (btn)
						{
								// btn->PressRelease();
								// menuManager.SetActiveMenu(&_mainMenu);
						}
				}
				else if (eventType == Button::Advanced::Event::ACTIVE_HOLD)
				{
				}
		}
		break;
		case 2: // Button 3
		{
				UIButton* btn = static_cast<UIButton*>(activeForm->FindElementByName("Name3Btn3"));
				if (eventType == Button::Advanced::Event::PRESS)
				{
						if (btn)
						{
								// btn->PressRelease();
								// menuManager.SetActiveMenu(&_mainMenu);
						}
				}
				else if (eventType == Button::Advanced::Event::ACTIVE_HOLD)
				{
				}
		}
		break;
		case 3: // Button 4
		{
				UIButton* btn = static_cast<UIButton*>(activeForm->FindElementByName("Name3Btn4"));
				if (eventType == Button::Advanced::Event::PRESS)
				{
						if (btn)
						{
								// btn->PressRelease();
								// menuManager.SetActiveMenu(&_mainMenu);
						}
				}
				else if (eventType == Button::Advanced::Event::ACTIVE_HOLD)
				{
				}
		}
		break;
		default:
				break;
		}
}

void Name1Form_Menu::OnEnter()
{
		uiManager.SetActiveForm("Name2");
}

Name1Form_Menu name1Form_Menu;
///@}

)";

const char Name1FormMenu_hpp[] = R"(///@{ Name1FormMenu.hpp
#pragma once
#include "MenuManager.hpp"
#include "UIManager.hpp"
#include "UIMenu.hpp"


extern UIManager uiManager;
extern MenuManager menuManager;

class Name1Form_Menu : public BaseMenu
{
	  public:
		void OnButtonEvent(uint8_t buttonIndex, Button::Advanced::Event eventType) override;
		void OnEnter() override;
};

extern Name1Form_Menu name1Form_Menu;

)";

const char CMakeSnippet[] = R"(target_sources(${PROJECT_NAME} PRIVATE
    GUI/Menu/Name1Form/Name1Form_ui.hpp
    GUI/Menu/Name1Form/Name1FormMenu.cpp
    GUI/Menu/Name1Form/Name1FormMenu.hpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/GUI/Menu/Name1Form
)
)";

} // namespace FormTemplates
