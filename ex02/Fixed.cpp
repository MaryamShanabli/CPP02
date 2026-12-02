#include "Fixed.hpp"

#include <cmath>
#include <iostream>

const int Fixed::_fractionalBits;

Fixed::Fixed(void) : _rawBits(0)
{
	std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(int const value)
	: _rawBits(value * (1 << _fractionalBits))
{
	std::cout << "Int constructor called" << std::endl;
}

Fixed::Fixed(float const value)
	: _rawBits(static_cast<int>(roundf(value * (1 << _fractionalBits))))
{
	std::cout << "Float constructor called" << std::endl;
}

Fixed::Fixed(Fixed const &src) : _rawBits(src._rawBits)
{
	std::cout << "Copy constructor called" << std::endl;
}

Fixed::Fixed(int rawBits, RawTag tag) : _rawBits(rawBits)
{
	(void)tag;
}

Fixed::~Fixed(void)
{
	std::cout << "Destructor called" << std::endl;
}

Fixed	&Fixed::operator=(Fixed const &rhs)
{
	std::cout << "Copy assignment operator called" << std::endl;
	if (this != &rhs)
		_rawBits = rhs._rawBits;
	return (*this);
}

bool	Fixed::operator>(Fixed const &rhs) const
{
	return (_rawBits > rhs._rawBits);
}

bool	Fixed::operator<(Fixed const &rhs) const
{
	return (_rawBits < rhs._rawBits);
}

bool	Fixed::operator>=(Fixed const &rhs) const
{
	return (_rawBits >= rhs._rawBits);
}

bool	Fixed::operator<=(Fixed const &rhs) const
{
	return (_rawBits <= rhs._rawBits);
}

bool	Fixed::operator==(Fixed const &rhs) const
{
	return (_rawBits == rhs._rawBits);
}

bool	Fixed::operator!=(Fixed const &rhs) const
{
	return (_rawBits != rhs._rawBits);
}

Fixed	Fixed::operator+(Fixed const &rhs) const
{
	return (Fixed(_rawBits + rhs._rawBits, Raw));
}

Fixed	Fixed::operator-(Fixed const &rhs) const
{
	return (Fixed(_rawBits - rhs._rawBits, Raw));
}

Fixed	Fixed::operator*(Fixed const &rhs) const
{
	long const	product = static_cast<long>(_rawBits)
		* static_cast<long>(rhs._rawBits);

	return (Fixed(static_cast<int>(product / (1 << _fractionalBits)), Raw));
}

Fixed	Fixed::operator/(Fixed const &rhs) const
{
	long const	scaled = static_cast<long>(_rawBits)
		* (1 << _fractionalBits);

	return (Fixed(static_cast<int>(scaled / rhs._rawBits), Raw));
}

Fixed	&Fixed::operator++(void)
{
	++_rawBits;
	return (*this);
}

Fixed	Fixed::operator++(int)
{
	Fixed	tmp(*this);

	++(*this);
	return (tmp);
}

Fixed	&Fixed::operator--(void)
{
	--_rawBits;
	return (*this);
}

Fixed	Fixed::operator--(int)
{
	Fixed	tmp(*this);

	--(*this);
	return (tmp);
}

Fixed	&Fixed::min(Fixed &a, Fixed &b)
{
	return ((a < b) ? a : b);
}

Fixed const	&Fixed::min(Fixed const &a, Fixed const &b)
{
	return ((a < b) ? a : b);
}

Fixed	&Fixed::max(Fixed &a, Fixed &b)
{
	return ((a > b) ? a : b);
}

Fixed const	&Fixed::max(Fixed const &a, Fixed const &b)
{
	return ((a > b) ? a : b);
}

int	Fixed::getRawBits(void) const
{
	std::cout << "getRawBits member function called" << std::endl;
	return (_rawBits);
}

void	Fixed::setRawBits(int const raw)
{
	_rawBits = raw;
}

float	Fixed::toFloat(void) const
{
	return (static_cast<float>(_rawBits) / (1 << _fractionalBits));
}

int	Fixed::toInt(void) const
{
	return (_rawBits / (1 << _fractionalBits));
}

std::ostream	&operator<<(std::ostream &out, Fixed const &value)
{
	out << value.toFloat();
	return (out);
}
