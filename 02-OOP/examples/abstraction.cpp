#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Drawable {
public:
    virtual ~Drawable() = default;
    virtual void draw() const = 0;
    virtual std::string label() const = 0;
};

class TextBox : public Drawable {
private:
    std::string text;

public:
    explicit TextBox(std::string t) : text(t) {}

    void draw() const override {
        std::cout << "[ " << text << " ]\n";
    }

    std::string label() const override {
        return "TextBox";
    }
};

class Button : public Drawable {
private:
    std::string caption;

public:
    explicit Button(std::string c) : caption(c) {}

    void draw() const override {
        std::cout << "< " << caption << " >\n";
    }

    std::string label() const override {
        return "Button";
    }
};

int main() {
    std::vector<std::unique_ptr<Drawable>> screen;
    screen.push_back(std::make_unique<TextBox>("Hello"));
    screen.push_back(std::make_unique<Button>("Save"));
    screen.push_back(std::make_unique<Button>("Cancel"));

    for (const auto& item : screen) {
        std::cout << item->label() << ": ";
        item->draw();
    }

    // Drawable d;  // This line would not compile. Drawable is abstract.
}
