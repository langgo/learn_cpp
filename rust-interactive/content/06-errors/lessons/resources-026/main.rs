struct Ticket;

fn main() {
    let value: Result<i32, &str> = Ok(6);
    let number = value.expect("calculation must succeed");
    println!("number={number}");

    let rejected: Result<Ticket, &str> = Err("bad input");
    println!("matched error={}", matches!(rejected, Err("bad input")));
}
