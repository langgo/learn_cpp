enum Status {
    Done(String),
    Pending,
}

fn main() {
    let s = Status::Done(String::from("ok"));
    println!("wildcard={}", matches!(s, Status::Done(_)));
    println!("still_usable={}", matches!(s, Status::Done(_)));

    let s = Status::Done(String::from("ok"));
    println!("borrowed={}", matches!(&s, Status::Done(text) if !text.is_empty()));
    println!("after_borrow={}", matches!(s, Status::Done(_)));

    let pending = Status::Pending;
    println!("pending={}", matches!(pending, Status::Done(_)));
}
