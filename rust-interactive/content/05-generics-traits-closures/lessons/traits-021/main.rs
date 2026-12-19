trait Code {
    fn code(&self) -> u32;
}
struct Ticket(u32);
impl Ticket {
    fn secret(&self) -> u32 { self.0 + 100 }
}
impl Code for Ticket {
    fn code(&self) -> u32 { self.0 }
}
fn show<T: Code>(item: &T) -> u32 {
    item.code()
}
fn main() {
    let ticket = Ticket(8);
    println!("{} {}", show(&ticket), ticket.secret());
}
