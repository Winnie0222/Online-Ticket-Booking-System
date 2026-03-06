# Project Overview
This project implements a Concert Ticket Booking System with the following main features:

1. Staff Login/Registration
- Staff members can login using a staff name and staff id from database.txt.
- New staff can register, which appends their credentials to database.txt.

2. Seat Booking System
- Seats are divided into 3 categories (Cat 1, Cat 2, Cat 3), each with a defined number of rows and columns.
- Display Seats: Shows current seat availability [ ] for available, [X] for booked.
- Book Seats:
  Users select a category.
  Can choose specific row and column to book.
  Checks for availability before booking.
  Multiple seats can be booked in the same or different categories.
- Stores Reservations in a reservationsByCategory structure.

3. Pricing & Discounts
- Each category has a fixed price (Cat 1 & 2: 1888 RM, Cat 3: 1388 RM).
- Supports membership discount (5%) if the user is a member.

4. Payment Processing
Supports 3 payment methods:
- Cash
- Credit/Debit Card – includes validation for card number, holder name, expiration date, CVV.
- Touch N Go
- Collects payment and handles amount paid vs total.

5. Receipt Generation
Displays order summary:
- Category, price, quantity, amount
- Subtotal, discount, total, total paid, change
Includes staff name, order number, and current timestamp.
Receipt is formatted professionally with a ticket style.

6. Ticket Generation
Generates a visual ticket with:
- Event details (Cool Play Live Performance)
- Booked seat categories, row numbers, seat numbers
- ASCII art used for concert design.

7. Daily Sales Report
- Tracks total sales per category, total quantity sold.
- Calculates total discount applied and profit.
- Displays a bar chart of sales by category using asterisks *.

8. Loop & Order Management
- Staff can book multiple orders.
- Option to book additional seats or categories.
- Updates daily sales cumulatively for multiple bookings.

Data Structures Used
seats array: Stores seat availability (available or booked) for each category.
reservationsByCategory: Stores individual seat reservations.
CategoryBooking struct: Stores booking summary per category (category, quantity, price, amount).
DailySalesReport struct: Stores daily sales per category.
vector<CategoryBooking>: Holds all bookings in the current session.
vector<DailySalesReport>: Holds cumulative sales data for the day.

Functions Implemented
Login/Registration
- login(), registerUser()
Seat Management
- initializeSeats(), displaySeats(), bookSeat(), selectCategory()
Pricing & Discounts
- getCategoryPrice(), calculateDiscount()
Payment
- paymentProcess(), validation functions for card info
Order & Receipt
- generateOrderDetails(), generateReceipt(), generateTicket()
Daily Sales Report
- processBookingForSalesReport(), generateDailySalesReport()

Language: C++
