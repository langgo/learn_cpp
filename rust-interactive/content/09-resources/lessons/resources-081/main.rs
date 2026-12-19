struct Ticket(&'static str);
impl Drop for Ticket { fn drop(&mut self) { println!("drop {}", self.0); } }
struct Bundle { first: Ticket, second: Ticket, third: Ticket }
impl Drop for Bundle {
    fn drop(&mut self) {
        let _fields = (&self.first, &self.second, &self.third);
        println!("drop Bundle");
    }
}
fn acquire(label: &'static str) -> Ticket {
    println!("acquire {label}");
    Ticket(label)
}
fn last(succeed: bool) -> Result<Ticket, &'static str> {
    if succeed { Ok(acquire("first")) } else { println!("acquire failed"); Err("unavailable") }
}
fn build(succeed: bool) -> Result<Bundle, &'static str> {
    Ok(Bundle { second: acquire("second"), third: acquire("third"), first: last(succeed)? })
}
fn main() {
    let succeed = false;
    match build(succeed) {
        Ok(bundle) => { println!("complete"); drop(bundle); }
        Err(error) => println!("error={error}"),
    }
}
