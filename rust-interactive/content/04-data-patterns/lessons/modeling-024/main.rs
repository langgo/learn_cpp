enum Ticket {
    Seats(u32),
    Closed,
}

fn show(ticket: Ticket) {
    match ticket {
        Ticket::Seats(count) if count >= 3 => println!("group {}", count),
        Ticket::Seats(count) => println!("small {}", count),
        Ticket::Closed => println!("closed"),
    }
}

fn main() {
    show(Ticket::Seats(2));
    show(Ticket::Closed);
}
