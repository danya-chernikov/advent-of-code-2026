#ifndef BUTTON_H
#define BUTTON_H

#include <sstream>

using ll = long long;

enum btn_type
{
	APPEND,
	MULTIPLY,
	DIVIDE,
	REPLACE,
	OCT,
	BKSP,
	NONE
};

const std::string translate_btn_type(btn_type type);

class Button
{
public:
	Button(); // Default constructor
	Button(btn_type type, ll a, ll b, void (*press_fptr)(ll &, ll, ll)); // Full constructor
	Button(btn_type type, ll a, void (*press_fptr)(ll &, ll, ll)); // Semi-constructor
	Button(btn_type type, void (*press_fptr)(ll &, ll, ll)); // Small constructor
	Button(const Button &copy); // Copy constructor
	~Button();
	void press(ll &displayed_value);

	Button &operator = (const Button &obj);

	/* Getters and setters */
	btn_type get_type() const;
	ll get_a() const;
	ll get_b() const;
	void *get_fptr() const;
private:
	btn_type	type;
	ll			a;
	ll			b;
	void		(*press_fptr)(ll &, ll, ll);
};

std::ostream &operator << (std::ostream &, const Button &);

#endif
