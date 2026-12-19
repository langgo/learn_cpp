mod events {
    pub enum Event { Sent { id: u32 } }
}
fn main() {
    let event = events::Event::Sent { id: 3 };
    let events::Event::Sent { id } = event;
    println!("id={id}");
}
