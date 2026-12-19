enum Request {
    Code(u32),
}

fn main() {
    let request = Request::Code(4);
    match request {
        Request::Code(code @ 3..=7) => println!("selected {}", code),
        Request::Code(code) => println!("other {}", code),
    }
}
