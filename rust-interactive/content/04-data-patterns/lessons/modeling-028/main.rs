struct Frame(i32, i32, i32, i32);

fn main() {
    let frame = Frame(1, 2, 3, 4);
    println!("middle {} {}", frame.1, frame.2);
    let Frame(first, .., last) = frame;
    println!("{} {}", first, last);
    let values = (10, 20, 30, 40);
    let (head, ..) = values;
    println!("{}", head);
}
