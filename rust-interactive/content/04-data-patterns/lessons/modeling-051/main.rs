struct Message {
    title: String,
}

fn classify(message: Message) -> (&'static str, Message) {
    match message {
        Message { title } if !title.is_empty() => ("named", Message { title }),
        other => ("empty", other),
    }
}

fn main() {
    for title in ["ready", ""] {
        let (kind, message) = classify(Message { title: String::from(title) });
        println!("{kind}:{:?}", message.title);
    }
}
