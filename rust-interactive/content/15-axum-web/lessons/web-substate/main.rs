use std::sync::{Arc,Mutex};
use axum::{Router,body::{Body,to_bytes},extract::{State,FromRef},http::Request,routing::get};
use tower::ServiceExt;
#[derive(Clone)]struct App{count:Arc<Mutex<u32>>,site:SiteInfo}
#[derive(Clone)]struct SiteInfo{label:&'static str}
impl FromRef<App> for SiteInfo{fn from_ref(app:&App)->Self{app.site.clone()}}
async fn site(State(info):State<SiteInfo>)->&'static str{info.label}
fn stateful()->Router<App>{Router::new().route("/site",get(site))}
fn health()->Router<App>{Router::new().route("/health",get(||async{"ok"}))}
#[tokio::main(flavor="current_thread")]
async fn main(){let state=App{count:Arc::new(Mutex::new(0)),site:SiteInfo{label:"archive"}};let count=*state.count.lock().unwrap();let app:Router=stateful().merge(health()).with_state(state);for path in ["/health","/site"]{let r=app.clone().oneshot(Request::get(path).body(Body::empty()).unwrap()).await.unwrap();let status=r.status().as_u16();let bytes=to_bytes(r.into_body(),64).await.unwrap();println!("{path} {status} {}",std::str::from_utf8(&bytes).unwrap());}println!("count={count}");}
