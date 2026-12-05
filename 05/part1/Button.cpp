#include "Button.h"

/* Default constructor */
Button::Button() : type(NONE), a(-1), b(-1), press_fptr(nullptr) {}

/* Full constuctor for [A->B] */
Button::Button(btn_type type,
		ll a, ll b, void (*press_fptr)(ll &, ll, ll)) : type(type),
	a(a), b(b), press_fptr(press_fptr) {}

/* Semi-constructor for [A], [*A] and [/A] */
Button::Button(btn_type type,
		ll a, void (*press_fptr)(ll &, ll, ll)) : type(type),
	a(a), b(-1), press_fptr(press_fptr) {}

/* Small constructor for [oct] and [bksp] */
Button::Button(btn_type type, void (*press_fptr)(ll &, ll, ll)) : type(type), a(-1), b(-1), 
	press_fptr(press_fptr) {}

/* Copy constructor */
Button::Button(const Button &copy) : type(copy.type),
	a(copy.a), b(copy.b), press_fptr(copy.press_fptr) {}

/* Default destructor */
Button::~Button() {}

/* Assignment operator overload */
Button &Button::operator = (const Button &copy)
{
	if (this == &copy)
		return *this;

	this->type = copy.type;
	this->a = copy.a;
	this->b = copy.b;
	this->press_fptr = copy.press_fptr;

	return *this;
}

/* Getters and setters */
btn_type Button::get_type() const
{
	return type;
}

ll Button::get_a() const
{
	return a;
}

ll Button::get_b() const
{
	return b;
}

void *Button::get_fptr() const
{
	return (void *)press_fptr;
}

void Button::press(ll &value)
{
	press_fptr(value, a, b);
}

std::ostream &operator << (std::ostream &os, const Button &btn)
{
	os << "Type: "	<< translate_btn_type(btn.get_type()) << '\n'
	   << "A: "		<< btn.get_a() << '\n'
	   << "B: "		<< btn.get_b() << '\n'
	   << "fptr: "	<< btn.get_fptr() << '\n';
	return os;
}

const std::string translate_btn_type(btn_type type)
{
	switch (type)
	{
		case APPEND:
			return std::string("APPEND");
		case MULTIPLY:
			return std::string("MULTIPLY");
		case DIVIDE:
			return std::string("DIVIDE");
		case REPLACE:
			return std::string("REPLACE");
		case OCT:
			return std::string("OCT");
		case BKSP:
			return std::string("BKSP");
		case NONE:
			return std::string("NONE");
	}
	return std::string("");
}
