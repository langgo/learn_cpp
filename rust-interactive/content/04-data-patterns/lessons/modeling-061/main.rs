#[repr(u8)]
enum Event { Idle = 1, Note { id: u8 } = 9 }
impl Event {
    fn code(&self) -> u8 { match self { Self::Idle => 1, Self::Note { .. } => 9 } }
}
fn main() {
    for event in [Event::Idle, Event::Note { id: 7 }] {
        println!("code={}", event.code());
        match &event {
            Event::Idle => println!("no id"),
            Event::Note { id } => println!("id={id}"),
        }
    }
}
