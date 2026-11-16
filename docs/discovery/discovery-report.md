# Discovery report

## Problem statement

A renowned film studio in LA needs a ray tracer it can trust, maintain and extend over the long term because its previous experience with rapidly generated rendering tools has shown that software which works for a demonstration can become difficult to understand, diagnose and maintain in production.

## Client interview summary

### [Current workflow and hardware]

**Need:** The studio needs a rendering solution that can support different hardware tiers and operate on its current CPU-based infrastructure.

> **Q (Pierre):** "What kind of hardware specs do you have in your company?"
>
> **A:** "So, if there are three levels, one is the designer, the graphic artist, who will have a desktop machine. That is pretty powerful. For them, the most important thing is being able to work and, specifically, visualise what they're working on. In this case, you can expect to produce a smaller image so they can have a preview of what they're rendering. On the other side is the actual production renderer, which is a larger machine. That has a reasonable amount of specifications. We don't have graphics cards, so everything must be rendered by the CPU."

> **Q (Stan):** "How big is your render farm?"
>
> **A:** "We have up to 100 machines."

**My conclusion:** The current environment is CPU-based, with artist workstations used for previews and a render farm of up to 100 machines used for production. This makes CPU performance and multithreading important considerations. GPU acceleration is not required by the currently described infrastructure; whether it should be supported in the longer term remains an open question.

### [Pain points and motivation]

**Need:** The client wants a rendering system that can be diagnosed and maintained internally, reduces licensing costs and gives the studio more control over its features.


> **Q (Pierre):** "Can you walk me through the last time your rendering tool broke?"
>
> **A:** "Okay, so the last time our rendering broke, and this is why we've opened up this project, was about six months ago. We had a big project to bring to publication, and we kept finding black artifacts in the images that were produced, and the rendering time doubled. So, what happened was that we asked our team, 'What's going on? Why are we finding these black dots in the images?' Nobody could tell us why. Our engineering team couldn't figure out why we were having these anomalies, and it was also getting slower. In the end, we had to buy a commercial licence for a professional rendering system, which cost us a lot of money, and we delivered three weeks late."

> **Q (Gauthier):** "So, you said that you are using a ray tracer on the market. Does it not meet your expectations, or is it just the price?"
>
> **A:** "It is very expensive. Our last project made a loss because the licences were so expensive that we couldn't afford them. It also doesn't satisfy all the needs we have for our future projects. So, in the last project, we had to sacrifice some features."


> **Q (my colleague):** "You say you use Maya for rendering. Is there a feature you need in the new software that you don't have in Maya?
>
> **A:** "I would say the main thing is the possibility of adding our own features. With Maya, the problem is that the licence is very expensive, and if we want to add something specific, we have to go through Maya's official channels. They either say no, or it takes six months or a year to add a feature, which means we're limited in our creativity to what Maya can produce."

> **Q (Stan):** "Is there any information that we need but we didn't ask?"
>
> **A:** "Let me just consult my brief. There's one question that maybe we all forgot about: what happens when the person who wrote the software leaves the team? This is something that really affected us last time. The person who wrote the software had already left our team, and we found these artifacts, but no one could tell me why we had them."

> **Q (Pierre):** "What did you spend on rendering licences last year?"
>
> **A:** "On licences, that's where we made a loss. We must have spent over $2 million on all the licences. Remember, the licence is seat-based, so normally we pay per machine, per artist, plus every single node in our render farm requires an individual licence. That's why this is such a huge budget. We'd like to bring it in-house, which would make it much more affordable."

**My conclusion:** 
The client's main frustrations are unexplained rendering failures, performance regressions, expensive per-seat or per-machine licensing, limited ability to add custom features, and dependence on knowledge held by individuals.

### [Performance and output requirements]

**Need:** Artists need quick feedback while working, while final production images must meet a higher quality standard. The client also expects consistent output and timely diagnosis of anomalies.


> **Q (William):** "What is a reasonable render time for me?"
>
> **A:** "I'm not too sure. All I know is that, for my team to work correctly, they need to be able to get images really quickly. In other words, what I hate seeing is that they start a render, go outside to smoke a cigarette, and then come back inside and carry on their work. That is a big no-no."

> **Q (Estelle):** "What will demonstrate that the new renderer fits your needs?"
>
> **A:** "I think there are two elements. First, it produces a reliable image. If I give it some inputs, I can always expect the same output. Second, if there is an image problem or an anomaly, we can figure out within the same day why it happened and what steps we can take to correct it. Going back to the problem we had six months ago, we had these black spots everywhere and nobody could tell us why. That was our biggest frustration."

> **Q (William):** "What is more important: a realistic image or fast visualisation?"
>
> **A:** "I'd say it depends. For the designer, a fast image that is pretty accurate is very important. We don't want the designer to wait too long to see the result of their work. But for the final scene, a high-quality image is very important."

> **Q (my colleague):** "Did you give us a number of frames per second for the rendering?"
>
> **A:** "We render 24 frames per second, so 24 frames per second at HD."

> **Q (Stan):** "Okay, and what is your deadline?"
>
> **A:** "Typically, once the creative side is done, we don't want to spend more than two months rendering the final result."

**My conclusion:** The client suggests two different operating needs:
- Preview rendering: Fast feedback for artists, potentially using smaller images and lower-quality settings.
- Final rendering: Higher-quality images rendered across the production infrastructure.

### [Project scope and input data]

**Need:** The initial tool should render a scene described in a file, without requiring a graphical user interface. The first stated geometry requirements are spheres and planes.

> **Q (my colleague):** "Do you want software to render frames or to create frames? In other words, 3D software?"
>
> **A:** "No, we just want to render. It's a black box that takes a description of the scene and outputs an image."

> **Q (William):** "Do you need the ray tracer to connect directly to that source file, or can you read a file instead?"
>
> **A:** "You can definitely read a file. Yes."


> **Q (Stan):** "So, do you need an interface?"
>
> **A:** "No. Typically, what happens is that a standard file will be created and saved by the designer. This file will be put onto the render farm, and a process is launched to render the image. No interface is required."

> **Q (my colleague):** "Do you have requirements about the rendering features? Which rendering features do you need?"
>
> **A:** "For the moment, let's just say we need to be able to render spheres and planes, and that's it for now. If you take the tools for making a movie, what will be the deadline for delivering the software? The software must be delivered by January 5."

> **Q (Stan):** "So, for the first version, do you only need primitive objects?"
>
> **A:** "Yes. I'll let you decide that, but it must be a standardised format that we can use and our partners can use."

**My conclusion:** The client describes a headless, file-driven workflow: a designer creates and saves a scene description, the file is submitted to the render farm, and a rendering process produces an image. A command-line interface or batch executable would be a reasonable way to support this workflow


### [Collaboration and maintainability]

**Need:** The studio wants to maintain the software internally over the long term, while allowing partner studios to use it and contribute to its development.

> **Q (my colleague):** "I'd like to know, after conceiving the solution, who will maintain it?"
>
> **A:** "We would like to maintain the solution in-house, and we would like to be able to maintain it in the long term. It must therefore be maintainable."

> **Q (William):** "Do other studios use the same programming language?"
>
> **A:** "Yes. We rely on partners to do rendering for us, and these partners have skill sets to contribute to this project as well. This means they will be using the software and probably participating in its lifetime at the same time."

> **Q (Pierre):** "Regarding open sourcing, will all the code be open source, or do you need some parts to remain in-house so you can retain control over the software?"
>
> **A:** "Currently, all of it will be open source."

> **Q (William):** "And who will read the documentation?"
>
> **A:** "We have a development team that will take ownership of what you make for us, so technical people will read it. However, we also expect some kind of user guide for the graphic artists or the people setting up the render farms, explaining how to use it."

**My conclusion:** The software needs to support long-term internal ownership and external contributions. This suggests the need for clear code organisation, contribution guidelines, code review, automated tests, versioning and release processes. Documentation should address at least two audiences:
- Developers: architecture, implementation details, build instructions, testing, debugging and contribution procedures.
- Artists and render-farm operators: scene preparation, rendering commands, configuration, output handling and troubleshooting.

### [Budget and logistics]

**Need:** The client wants to limit project expenditure to €500,000 and expects the investment to reduce long-term rendering costs.

> **Q (Pierre):** "Do you have a budget for this project?"
>
> **A:** "We would like to spend no more than €500,000 on the project. The last budget was €2 million, so €500,000 represents about one quarter. There will be an extra budget for the development team that we'll be hiring, but we expect this investment to be cheaper in the long term."

**My conclusion:** The client has stated a €500,000 project budget and a delivery date of January 5. The year and the precise scope of the budget are not specified. The client also mentions an additional budget for hiring the development team, so it is important to clarify whether staff costs are included in or excluded from the €500,000 figure.

### Open questions

- Does the client expect the renderer to import existing scene files directly, or is a conversion step acceptable?
- What quality level is expected from a preview?
- What information should be recorded when a render fails or produces an anomaly?
- 

## State of the art

The following solutions were selected because they represent established commercial production renderers, open-source production renderers and educational or research-oriented renderers.

| Solution | Maker | Licence | Pricing (date checked) | Capabilities | Sources |
|---|---|---|---|---|---|
| Arnold  | Autodesk  |Proprietary commercial licence | $400/yr | Monte Carlo ray tracing, CPU/GPU rendering, global illumination, hair and fur, motion blur, volumes, custom shaders and production integrations | https://www.autodesk.com/products/arnold/overview  |
| RenderMan  | Pixar  |Proprietary commercial licence | $595/license + $250/yr maintenance  | Production renderer with XPU CPU/GPU architecture, physically based rendering, production shading and integration with content-creation applications. Long history in feature-film production | https://prod.renderman.pixar.com/store |
| V-Ray | Chaos |Proprietary commercial licence | $540/yr for Solo tier (This is an individual subscription, not a confirmed studio-wide film-production quotation.)| Multiple rendering techniques, CPU/GPU workflows, photorealistic rendering, broad DCC integration and production-oriented features| https://www.chaos.com/pricing#vray |
| MoonRay | DreamWorks Animation / Academy Software Foundation | Apache License 2.0 | Free, open source. No software licence fee | Production path tracer used by DreamWorks. Includes production plugins, Hydra integration and Arras distributed rendering. Particularly relevant to large-scale animation production| https://openmoonray.org/ |
| Mitsuba 3 | Wenzel Jakob / EPFL | BSD 3-Clause-style licence | Free, open source. No software licence fee| Research-oriented, retargetable renderer supporting advanced light-transport simulation, spectral rendering and differentiable rendering| https://github.com/mitsuba-renderer/mitsuba3/blob/master/LICENSE / https://mitsuba.readthedocs.io/en/latest/# |

All major commercial rendering solutions offer robust, physically-based path tracing, but they come with significant recurring licensing costs per machine. While open-source solutions like MoonRay are free and production-capable, none of the existing solutions fundamentally solve my 2035 client's core problem: they specifically need a bespoke, well-documented C++ architecture that they fully own, which serves as a trusted, maintainable foundation for their partner studios to safely integrate infinite AI-generated code over the coming years.

## What is ray tracing?

Ray tracing is a computer graphics rendering technique that generates photorealistic images by physically simulating how light behaves in the real world. It works by shooting virtual "rays" of light backward from the camera's image pixels out into a digital 3D scene. When a ray intersects with a 3D object, the algorithm calculates how the light bounces, scatters, or refracts based on the mathematical properties of the object's surface materials and the light sources in the environment. Ultimately, millions of these calculated light paths are aggregated to create mathematically accurate shadows, reflections, and global illumination, transforming raw geometric data into a final cinematic frame.

**Sources:** 
*   *Starter:* [Ray Tracing in One Weekend by Peter Shirley](https://raytracing.github.io/books/RayTracingInOneWeekend.html) 
*   *Reference:* [Physically Based Rendering: From Theory to Implementation (PBRT) by Matt Pharr, Wenzel Jakob, and Greg Humphreys](https://pbr-book.org/4ed/contents)

## What is C++? 
C++ is a compiled, multi-paradigm and general-purpose programming language that provides both high-level programming abstractions and low-level control over memory and hardware resources. It is particularly relevant to rendering because it allows developers to manage memory, organize complex software and optimize computationally intensive operations. You can write high-level object-oriented class hierarchies to represent the abstract concepts of a film scene, while simultaneously using low-level, hardware-optimized procedural code for the intensive mathematical computations.

### Programming paradigms

C++ is a multi-paradigm language. It supports several programming styles:

- Procedural programming: organizing a program around functions and sequences of operations. This is useful for algorithms and straightforward computational tasks.
- Object-oriented programming: organizing code around classes and objects that encapsulate data and behaviour. In a renderer, concepts such as cameras, materials and geometric objects can be represented this way.
- Generic programming: using templates to write reusable algorithms and data structures that work with different types. This can be useful for mathematical operations and reusable rendering components.
- Functional programming: using functions, expressions and techniques such as lambdas to structure computations. C++ supports functional-style programming, although it is not a purely functional language.

### What to watch out for

C++ does not have a built-in garbage collector, meaning memory management is left entirely up to the developer. If you aren't meticulous with how you allocate and free memory, handle pointers, and manage object lifecycles, you will inevitably introduce memory leaks, race conditions, and "undefined behavior." These are notorious traps that cause silent failures or catastrophic crashes, making meticulous human review of AI-generated C++ absolutely critical.

### Shaping the domain model

For an initial ray tracer, the main concepts could be:
- Scene: contains the objects, materials, lights and environment to render.
- Camera: defines the viewpoint and generates rays through the image plane.
- Ray: represents a direction of travel from an origin through the scene.
- Geometry: represents objects that rays can intersect, such as spheres and triangles.
- Material: describes how a surface interacts with incoming light.
- Light: represents a source of illumination.
- Integrator: calculates the contribution of light to the final image.
- Sampler: generates samples used to estimate lighting.
- Film / Image: accumulates and stores the resulting pixel values.

**Sources:** 
*   *Starter:* [LearnCpp.com](https://www.learncpp.com/)
*   *Reference:* [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)