enum Message {
    Count(i32),
    Text(String),
}

fn classify(message: Message) {
    match message {
        Message::Count(count) => println!("count {}", count),
        Message::Text(text) => println!("text {}", text),
    }
}

fn main() {
    classify(Message::Count(3));
    classify(Message::Text(String::from("hello")));
}
