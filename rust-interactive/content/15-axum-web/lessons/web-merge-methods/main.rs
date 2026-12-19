use axum::{Router,body::{Body,to_bytes},http::{Request,StatusCode},routing::{get,post}};
use tower::ServiceExt;
#[tokio::main(flavor="current_thread")]
async fn main(){
 let query=Router::new().route("/reports",get(||async{"list"}));
 let create=Router::new().route("/reports",post(||async{(StatusCode::CREATED,"created")}));
 let app:Router=query.merge(create);
 for method in ["GET","POST"]{let r=app.clone().oneshot(Request::builder().method(method).uri("/reports").body(Body::empty()).unwrap()).await.unwrap();let status=r.status().as_u16();let body=to_bytes(r.into_body(),64).await.unwrap();println!("{method} {status} {}",std::str::from_utf8(&body).unwrap());}
}
