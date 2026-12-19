use std::marker::PhantomData;
struct Producer<'a>(PhantomData<fn() -> &'a str>);
struct Consumer<'a>(PhantomData<fn(&'a str)>);
fn shorten<'a>(_: Producer<'static>) -> Producer<'a> {
    Producer(PhantomData)
}
fn need_short<'a>(_s: &'a str, _: Consumer<'a>) {}
fn main() {
    let producer: Producer<'static> = Producer(PhantomData);
    let _short = shorten(producer);
    println!("producer ok");
    let local = String::from("x");
    let short_consumer: Consumer<'_> = Consumer(PhantomData);
    need_short(&local, short_consumer);
    println!("consumer ok");
}
