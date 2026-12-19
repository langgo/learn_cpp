enum Alert {
    Message(String),
    Quiet,
}

fn show(alert: Alert) {
    if let Alert::Message(text) = alert {
        println!("{}", text);
    } else {
        println!("quiet");
    }
}

fn main() {
    show(Alert::Message(String::from("low battery")));
    show(Alert::Quiet);

}
