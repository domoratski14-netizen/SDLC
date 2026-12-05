// ui-model.sysml — модель пользовательского интерфейса приложения «Военкомат»
// на языке SysML v2 (текстовая нотация). Используется для прототипирования GUI.
package VoenkomatUI {
    private import ScalarValues::*;

    // ----- Базовые элементы интерфейса -----
    part def Window    { attribute title : String; attribute width : Integer; attribute height : Integer; }
    part def Button    { attribute caption : String; attribute enabled : Boolean; }
    part def TextField { attribute caption : String; attribute mandatory : Boolean; }
    part def ComboBox  { attribute caption : String; attribute items : String[*]; }
    part def Table     { attribute columns : String[*]; }
    part def Label     { attribute text : String; }

    // ----- Главное окно -----
    part def MainWindow :> Window {
        attribute :>> title = "Военкомат — учёт личного состава и прохождения ВВК";
        part header : Label { attribute :>> text = "ВОЕНКОМАТ"; }
        part addButton : Button { attribute :>> caption = "Добавить"; }
        part editButton : Button { attribute :>> caption = "Изменить"; }
        part deleteButton : Button { attribute :>> caption = "Удалить"; }
        part sendButton : Button { attribute :>> caption = "Направить на ВВК"; }
        part vvkButton : Button { attribute :>> caption = "Провести ВВК"; }
        part assignButton : Button { attribute :>> caption = "Распределить"; }
        part removeButton : Button { attribute :>> caption = "Снять с учёта"; }
        part statsButton : Button { attribute :>> caption = "Статистика"; }
        part searchField : TextField { attribute :>> caption = "Поиск по ФИО"; }
        part categoryFilter : ComboBox { attribute :>> items = ("Все", "А", "Б", "В", "Г", "Д"); }
        part statusFilter : ComboBox { attribute :>> caption = "Статус"; }
        part personnelTable : Table {
            attribute :>> columns = ("№", "ФИО", "Дата рождения", "Возраст", "Статус",
                                     "Категория", "Дата ВВК", "Направление службы");
        }
        part details : Label;
    }

    // ----- Карточка военнообязанного -----
    part def PersonCard :> Window {
        attribute :>> title = "Учётная карточка";
        part lastName : TextField { attribute :>> mandatory = true; }
        part firstName : TextField { attribute :>> mandatory = true; }
        part middleName : TextField;
        part birthDate : TextField { attribute :>> mandatory = true; }
        part address : TextField;
        part phone : TextField;
        part notes : TextField;
        part save : Button { attribute :>> caption = "Сохранить"; }
        part cancel : Button { attribute :>> caption = "Отмена"; }
    }

    // ----- Прохождение ВВК -----
    part def VvkForm :> Window {
        attribute :>> title = "Прохождение ВВК";
        part conclusions : ComboBox[7];   // по одному на врача-специалиста
        part summary : Label;             // итоговая категория и решение
        part save : Button;
        part cancel : Button;
    }

    // ----- Распределение по направлениям службы -----
    part def ServiceForm :> Window {
        attribute :>> title = "Распределение";
        part category : Label;
        part services : Table;            // предлагаемые направления службы
        part reason : Label;              // основание выбора
        part assign : Button { attribute :>> caption = "Назначить"; }
        part cancel : Button;
    }

    // ----- Навигация между окнами -----
    part application {
        part main : MainWindow;
        part card : PersonCard;
        part vvk : VvkForm;
        part service : ServiceForm;
        connect main.addButton to card;
        connect main.editButton to card;
        connect main.vvkButton to vvk;
        connect main.assignButton to service;
    }
}
